//******************************************************************************
// SRC-MODULE  : FrameworkDMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : CDR Generic Database Finalizer
//
// CREATED ON  : 03/09/2007 17:04:10
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:    
    ../Source_DMP/BD/SP_ImporterFinalizer.h
    ../Source_DMP/cdr/CDR_GenericDB.h
*/
#pragma once

//#include "PoolFinalizerInitStruct.h"

#include "../Source_DMP/cdr/CDR_GenericDB.h"

#define     FILE_STREAM_NAME                        _T(":status")
#define     FSTREAM_MSG_EXECUTION_STATUS_OK         _T("File was processed at %s with sucess\n")
#define     FSTREAM_MSG_EXECUTION_STATUS_FAIL       _T("File was processed at %s with errors\n")
#define     FSTREAM_MSG_EXECUTION_STATUS_PROCESS    _T("Total Number of CDRs Processed: %d\n")
#define     FSTREAM_MSG_EXECUTION_STATUS_COMMIT     _T("Total Number of CDRs Commited: %d\n")



#define     MAX_SIZE_OF_TABLE_STRING                    (128)

#include "CDRFastRowsetFinalizer.hpp.tmh"

namespace FrameworkDMP { namespace Finalizer {


template<   typename    _TFinalizer,
            typename    _TRequestType,   
            typename    _TFinalizerTraits
>
class CDRFastRowsetFinalizer   //CDRFinalizer CDRBCPRowsetFinalizer
{
private:
    typedef typename _TFinalizer                        finalizer_class;
    typedef typename _TFinalizerTraits::Config          config_data;
    typedef typename _TFinalizerTraits::InitConfig      init_data;
    
public:
    typedef     _TRequestType       RequestType;

public:
    CDRFastRowsetFinalizer(void) throw():
        m_unCount(0),
        m_unTotalCount(0),
        m_unTotalCommited(0)
    {
        CONCEPT_MUST_IMPLEMENT(finalizer_class::Initialize);
        CONCEPT_MUST_IMPLEMENT(finalizer_class::BuildDBMapping);
        CONCEPT_MUST_IMPLEMENT(finalizer_class::GetTableName);
        CONCEPT_MUST_IMPLEMENT(finalizer_class::FinalizerSP);
        CONCEPT_MUST_IMPLEMENT(finalizer_class::finalizer_stored_procedure);
    }
    
    ~CDRFastRowsetFinalizer(void) throw()
    {

    }


    BOOL Initialize(void *pvParam) throw()
    {
        try
        {
            m_cFinalizerInit=*static_cast<init_data*> (pvParam);

            m_sConfigData=m_cFinalizerInit.first->ReadData(); 

            m_cFinalizer.Initialize( (const config_data&) m_sConfigData);

            return BuildDatabaseConnection() == false ? FALSE:TRUE;

        }
        catch (std::exception e)
        {
            DoTraceMessage(FrameworkError,"Exception occurred during initialization...");
        	return FALSE;
        }
    }

    void Terminate(void* ) throw()
    {
        m_cTable.Close();
    }
    
    void ExecuteTimeout(void * /*pvParam*/)
    {
        RUNTIME_ASSERT(FALSE);
        return;
    }
    
    void Execute(RequestType pRequestInfo,DWORD /*dwData*/, void * /*pvParam*/, OVERLAPPED * /*pOverlapped*/) throw()
    {
        stringW strTableName(MAX_SIZE_OF_TABLE_STRING,L' ');

        m_unTotalCount++;

        HRESULT hr = S_OK;


        if ( NULL != get_buffer(pRequestInfo).get() ) {

            CDR::GenericDB::PCDBHeader pHeader=reinterpret_cast<CDR::GenericDB::PCDBHeader> ( get_buffer(pRequestInfo).get() );
            
            pHeader->FileID = get_workgroupid(pRequestInfo);
            pHeader->CDRID  = get_workitemid(pRequestInfo);
            pHeader->LinkedID  = 0;
            //pHeader->LinkedID  = get_worksubitemid(pRequestInfo);
            

            if (m_cFinalizer.GetTableName( get_workitemtype(pRequestInfo), get_workitemsubtype(pRequestInfo), strTableName)==false) {
                
                RUNTIME_ASSERT(FALSE);
                DoTraceMessage(FrameworkError,"Could not find table name");

            } else {

                shared_buffer<BYTE> buffer = get_buffer(pRequestInfo);

                if (true == m_cFinalizer.Execute(get_workitemtype(pRequestInfo), get_workitemsubtype(pRequestInfo), buffer) ) {

                    hr = m_cTable.InsertRow(strTableName, buffer.get() );
                
                    if (FAILED(hr)) {
                        
                        OLEDB::TraceErrorRecords(hr);

                        if (HandleDBFailure(hr)==false) {
                            hr = m_cTable.InsertRow(strTableName, buffer.get() );

                            if (FAILED(hr)) {
                                DoTraceMessage(FrameworkError, "Could not insert CDR %d into DB [%!HRESULT!]",m_unCount,hr);                    
                            }
                        }

                    } 
                    
                    if (SUCCEEDED(hr))      m_unCount++;
                }
                
            } //else

            //delete [] get_bufferptr(pRequestInfo);
            reset_buffer(pRequestInfo);
        }
        
        
        if ( true ==  is_finalworkgroupitem(pRequestInfo) ) {

            using namespace FrameworkRunningConfig::DMP::Files;
           
            FinalizeWorkGroupItem (pRequestInfo);
            
            DoTraceMessage(FrameworkInfo,"Processamento do ficheiro %!WSTR! foi finalizado", get_filename(pRequestInfo).c_str() );                    

        }
        
        m_cFinalizerInit.second->CompletedFinalizerWorkItem(pRequestInfo);
        
    }

private:
    bool HandleDBFailure(HRESULT hr)
    {
        DoTraceMessage(FrameworkError,"Error interfacing with database [%!HRESULT!]",hr); 
        
        OLEDB::TraceErrorRecords(hr);        

        hr=m_cTable.CommitAll(TRUE);

        if (FAILED(hr)) {
            DoTraceMessage(LogError,"Final commit to database failed, data was lost [%!HRESULT!]",hr);                    
        }
        
        return BuildDatabaseConnection();
    }

    bool BuildDatabaseConnection()
    {
        
        m_cTable.Close();

        m_cTable.Initialize(m_cFinalizer);
        
        HRESULT hr=m_cTable.Open(m_sConfigData.UploadTablesDBConnectionString);

        if (FAILED(hr)) {
            OLEDB::TraceErrorRecords(hr);
            return false;
        }


        return true;
    }


    void StoreFile(HRESULT hrOpResult, const stringT& strFileName, const stringT& strFileOriginalName)
    {       
        using namespace FrameworkRunningConfig::DMP::Files;
        
        size_t  unLastSlash = strFileOriginalName.rfind(L'\\');

        stringT  strFileNameOnly = strFileOriginalName.substr( unLastSlash +1 ,strFileOriginalName.length() - unLastSlash + 1 );
        stringT  strSourceDirOnly = strFileOriginalName.substr(0, unLastSlash);

        CString strDestinationFile;    

        if (FAILED(hrOpResult)) {
            
            DoTraceMessage(FrameworkError,"Erro mesmo depois de retries"); 
            
            RUNTIME_ASSERT(FALSE);

            if (m_sConfigData.OnFailureMoveToError==true) {
                DoTraceMessage(FrameworkWarn,"Movendo ficheiro para directoria de erros"); 
                strDestinationFile.Format(_T("%s\\%s"),m_sConfigData.ErrorDir.c_str(),strFileNameOnly.c_str() );
            } else {
                DoTraceMessage(FrameworkWarn,"Colocando o ficheiro novamente para processamento"); 
                strDestinationFile.Format(_T("%s\\%s"),strSourceDirOnly.c_str(),strFileNameOnly.c_str() );
            }

        } else {
            DoTraceMessage(FrameworkInfo,"Sucesso a processar o ficheiro %!WSTR!",strFileName.c_str() ); 
            strDestinationFile.Format(_T("%s\\%s"),m_sConfigData.DestinationDir.c_str(), strFileNameOnly.c_str() );
        }

        if (MoveFileEx(strFileName.c_str(),strDestinationFile,MOVEFILE_COPY_ALLOWED)==FALSE) {

            DoTraceMessage(FrameworkError,"Erro a Mover o ficheiro para a directoria de destino %!WSTR! [%!WINERROR!]",strDestinationFile,GetLastError());

            strDestinationFile.Format(_T("%s\\%s%s"),strSourceDirOnly.c_str(),strFileNameOnly.c_str(),szPROCESSED_ADD_EXTENSION);

            DoTraceMessage(FrameworkInfo,"O ficheiro ficara na directoria source com o seu nome alterado: %!WSTR!",strDestinationFile);

            if (MoveFile(strFileName.c_str(),strDestinationFile)==FALSE) {
                DoTraceMessage(FrameworkInfo,"Rename do nome do ficheiro falhou, ficheiro ficara na directoria com o seguinte nome:  %!WSTR!",strDestinationFile); 
            }
        }
    }


    void FinalizeWorkGroupItem( const RequestType& pRequestInfo)
    {
        using namespace FrameworkRunningConfig::DMP::Files;

        stringT strFullFileName = get_filename(pRequestInfo);

        if (true == strFullFileName.empty()) {
            RUNTIME_ASSERT(FALSE);
        }

        stringT strFileOriginalName  =  strFullFileName.substr(0,strFullFileName.length() - (_countof(szPROCESSED_ADD_EXTENSION)+1) );

        m_cPerfCounter.start();

        m_unTotalCommited += m_unCount;

        HRESULT hr = FinalizerSP(pRequestInfo,strFullFileName,strFileOriginalName);

        m_cPerfCounter.stop();

        DoTraceMessage(FrameworkInfo,"[Perf-Counter] Execute Finalize for WorkGroup ID: %I64d in %I64d (ms)",get_workgroupid(pRequestInfo),m_cPerfCounter.get_milliseconds() ); 

        if (FAILED(hr)) {            

            OLEDB::TraceErrorRecords(hr);

            DoTraceMessage(FrameworkError,"Error inserting Row [%!HRESULT!]" ,hr); 

            if (HandleDBFailure(hr)==false) {
                DoTraceMessage(FrameworkError,"Error committing data to DB [%!HRESULT!]",hr);
            }
        } else {

            m_unCount=0;

            m_cPerfCounter.start();

            hr = m_cTable.CommitAll(FALSE);

            m_cPerfCounter.stop();

            DoTraceMessage(FrameworkInfo,"[Perf-Counter] Execute Finalize Commit for WorkGroup ID: %I64d in %I64d (ms)",get_workgroupid(pRequestInfo),m_cPerfCounter.get_milliseconds() ); 

            StoreFile(hr,strFullFileName,strFileOriginalName);

        }          

        DoTraceMessage(FrameworkInfo,"Processamento do ficheiro %!WSTR! foi finalizado", strFullFileName.c_str() );                    


    }
    
    HRESULT FinalizerSP(const RequestType& pRequestInfo, const stringT& , const stringT& strFileOriginalName )
    {

        HRESULT hr = E_FAIL;

        if (m_sConfigData.CallFinalizeSP==true) {
                       
            typename finalizer_class::finalizer_stored_procedure spFinalizer(m_sConfigData.SPDBConnectionString,m_sConfigData.SPFinalizeCDR);

            if (m_cFinalizer.FinalizerSP( hr, spFinalizer) == true) {

                set_workgroupid(spFinalizer, get_workgroupid (pRequestInfo));
                set_filename(spFinalizer, strFileOriginalName.c_str() ); 
                set_commitsize(spFinalizer,m_unTotalCommited);           
                set_starttime(spFinalizer, get_start_decodetime(pRequestInfo));
                set_instancetype(spFinalizer, stringT(m_sConfigData.InstanceType) );
                set_moduleid(spFinalizer,get_moduleid(pRequestInfo) );
                
                hr=OLEDB::OLEDBExecute(spFinalizer,m_sConfigData.NumberOfRetries,m_sConfigData.SleepTime);

                if (FAILED(hr)) {
                    DoTraceMessage(FrameworkError,"Call to the SPFinalizer failed [%!HRESULT!]",hr);
                }
            }

            m_unTotalCommited=0;
                        
        }
        
        m_sConfigData = m_cFinalizerInit.first->ReadData(); 

        return hr;
    }


    void WriteExecutionToFileStream(HRESULT hrOpResult, const CString& strFileName)
    {
        CString strSourceFile;
        strSourceFile.Format(_T("%s\\%s")FILE_STREAM_NAME,m_sConfigData.SourceDir,strFileName);  

        CAtlFile cFile;

        if (FAILED (cFile.Create(strSourceFile,GENERIC_WRITE,FILE_SHARE_READ,CREATE_NEW)) ) {
            return;
        }

        CString strOutTxt;
        CString strTmp;
        
        strTmp.Format(_T("\n")FSTREAM_MSG_EXECUTION_STATUS_COMMIT,m_unTotalCommited);
        strOutTxt+=strTmp;

        strTmp.Format(_T("\n")FSTREAM_MSG_EXECUTION_STATUS_PROCESS,m_unTotalCount);
        strOutTxt+=strTmp;

        if (SUCCEEDED(hrOpResult)) {
            strTmp.Format(_T("\n")FSTREAM_MSG_EXECUTION_STATUS_OK,CTime::GetCurrentTime().Format(DataConvertion::CConverter::Standard_Date_Format) );
        } else {
            strTmp.Format(_T("\n")FSTREAM_MSG_EXECUTION_STATUS_FAIL,CTime::GetCurrentTime().Format(DataConvertion::CConverter::Standard_Date_Format) );
        }
        strOutTxt+=strTmp;

        cFile.Write(strOutTxt.GetData(),strOutTxt.GetLength()*sizeof(TCHAR));

    }

private:
    init_data                                m_cFinalizerInit;
    config_data                              m_sConfigData;
    finalizer_class                          m_cFinalizer;

    OLEDB::CRowsetFastLoadMultiTable<>      m_cTable;

    uint32_t                                m_unCount;
    uint32_t                                m_unTotalCount;
    uint32_t                                m_unTotalCommited;

    stlsoft::winstl_project::performance_counter    m_cPerfCounter;

};

}}; //END NAMESPACE