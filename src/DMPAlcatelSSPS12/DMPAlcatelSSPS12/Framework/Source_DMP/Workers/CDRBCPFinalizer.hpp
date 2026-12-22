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


#include "Source_Utils/OLEDB/sqlbcp.hpp"

#define     FILE_STREAM_NAME                        _T(":status")
#define     FSTREAM_MSG_EXECUTION_STATUS_OK         _T("File was processed at %s with sucess\n")
#define     FSTREAM_MSG_EXECUTION_STATUS_FAIL       _T("File was processed at %s with errors\n")
#define     FSTREAM_MSG_EXECUTION_STATUS_PROCESS    _T("Total Number of CDRs Processed: %d\n")
#define     FSTREAM_MSG_EXECUTION_STATUS_COMMIT     _T("Total Number of CDRs Commited: %d\n")



#define     MAX_SIZE_OF_TABLE_STRING                    (128)

#include "CDRBCPFinalizer.hpp.tmh"

namespace FrameworkDMP { namespace Finalizer {


template<   typename    _TFinalizer,
            typename    _TRequestType,   
            typename    _TFinalizerTraits
>
class CDRBCPFinalizer   
{
private:
    typedef typename _TFinalizer                        finalizer_class;
    typedef typename _TFinalizerTraits::Config          config_data;
    typedef typename _TFinalizerTraits::InitConfig      init_data;
    
public:
    typedef     _TRequestType       RequestType;

public:
    CDRBCPFinalizer(void) throw():
        m_unTotalCommited(0)
    {
        CONCEPT_MUST_IMPLEMENT(finalizer_class::Initialize);
        CONCEPT_MUST_IMPLEMENT(finalizer_class::BuildDBMapping);
        CONCEPT_MUST_IMPLEMENT(finalizer_class::GetTableName);
        CONCEPT_MUST_IMPLEMENT(finalizer_class::FinalizerSP);
        CONCEPT_MUST_IMPLEMENT(finalizer_class::finalizer_stored_procedure);
    }
    
    ~CDRBCPFinalizer(void) throw()
    {

    }


    BOOL Initialize(void *pvParam) throw()
    {
        try {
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
        using namespace FrameworkRunningConfig::DMP::Files;

        stringW strTableName(MAX_SIZE_OF_TABLE_STRING,L' ');

        HRESULT hr = S_OK;

        if ( NULL != get_buffer(pRequestInfo).get() ) {


            if (m_cFinalizer.GetTableName( get_workitemtype(pRequestInfo), get_workitemsubtype(pRequestInfo), strTableName)==false) {
                
                RUNTIME_ASSERT(FALSE);
                DoTraceMessage(FrameworkError,"Could not find table name");

            } else {

                shared_buffer<BYTE> buffer = get_buffer(pRequestInfo);

                if (true == m_cFinalizer.Execute(get_workitemtype(pRequestInfo), get_workitemsubtype(pRequestInfo), buffer) ) {

                    stringT strFullFileName = get_filename(pRequestInfo);

                    if (true == strFullFileName.empty()) {
                        RUNTIME_ASSERT(FALSE);
                    }

                    m_cPerfCounter.start();

                    size_t  unLastSlash = strFullFileName.rfind(L'\\');

                    stringT  strFileNameOnly = strFullFileName.substr( unLastSlash +1 ,strFullFileName.length() - unLastSlash + 1 );

                    stringT strOutFileName = m_sConfigData.OutFileDir;
                    strOutFileName += L'\\';
                    strOutFileName += strFileNameOnly;
                    strOutFileName += szPROCESSED_ADD_EXTENSION;

                    WriteBufferToFile(strOutFileName, buffer);

 
                    while (true) 
                    {
                        hr = m_cTable.Init(strTableName.c_str(),strOutFileName.c_str(), NULL, BCP_DIRECTION_IN );

                        if (FAILED(hr)) {

                            DoTraceMessage(LogError, "Could not insert Data into DB [%!HRESULT!]",hr);                    

                            BOOL bError;
                            OLEDB::DumpErrorInfo(m_cTable.get_interface(), IID_IBCPSession, bError);                                               
                            break;
                        } 

                        hr = m_cTable.ReadFmt(m_sConfigData.BCPXMLFile.c_str());

                        if (FAILED(hr)) {

                            DoTraceMessage(LogError, "Could not insert Data into DB [%!HRESULT!]",hr);                    

                            BOOL bError;
                            OLEDB::DumpErrorInfo(m_cTable.get_interface(), IID_IBCPSession, bError);

                            break;
                        } 
                        

                        DBROWCOUNT RowCount;
                        hr = m_cTable.Exec(&RowCount);


                        if ( DB_S_ENDOFROWSET != hr && S_OK != hr ) {

                            DoTraceMessage(LogError, "Could not insert Data into DB [%!HRESULT!]",hr);                    

                            BOOL bError;
                            OLEDB::DumpErrorInfo(m_cTable.get_interface(), IID_IBCPSession, bError);                                               

                            hr = E_FAIL;

                            break;
                        } 


                        hr = m_cTable.Done();


                        if (FAILED(hr)) {

                            DoTraceMessage(LogError, "Could not insert Data into DB [%!HRESULT!]",hr);                    

                            BOOL bError;
                            OLEDB::DumpErrorInfo(m_cTable.get_interface(), IID_IBCPSession, bError);                                               
                                                       

                            break;
                        } 

                        m_unTotalCommited = RowCount;

                        m_cPerfCounter.stop();

                        DoTraceMessage(FrameworkInfo,"[Perf-Counter] Execute Upload of %d Rows for WorkGroup ID: %I64d in %I64d (ms)",m_unTotalCommited, get_workgroupid(pRequestInfo),m_cPerfCounter.get_milliseconds() ); 

                        break;
                    }

                    if ( true == m_sConfigData.DeleteOutFile && SUCCEEDED(hr) ) {
                        DeleteFile(strOutFileName.c_str() );
                    }
                }
                
            } //else


            reset_buffer(pRequestInfo);
        }
        
        
        
        if ( SUCCEEDED(hr) && true ==  is_finalworkgroupitem(pRequestInfo) ) {

            using namespace FrameworkRunningConfig::DMP::Files;
           
            FinalizeWorkGroupItem (pRequestInfo);
            
            DoTraceMessage(FrameworkInfo,"Processamento do ficheiro %!WSTR! foi finalizado", get_filename(pRequestInfo).c_str() );                    

        } else {
            stringT strFullFileName = get_filename(pRequestInfo);

            if (true == strFullFileName.empty()) {
                RUNTIME_ASSERT(FALSE);
            }

            stringT strFileOriginalName  =  strFullFileName.substr(0,strFullFileName.length() - (_countof(szPROCESSED_ADD_EXTENSION)+1) );

            StoreFile( hr , strFullFileName, strFileOriginalName);
        }
        
        m_cFinalizerInit.second->CompletedFinalizerWorkItem(pRequestInfo);
        
    }

private:

    bool WriteBufferToFile(const stringT& str_filename, const shared_buffer<BYTE>& buffer )
    {
        
        // Create a file.
        CAtlFile cFile;
        HRESULT hr = cFile.Create(str_filename.c_str(), 
            GENERIC_READ|GENERIC_WRITE|STANDARD_RIGHTS_ALL,
            FILE_SHARE_READ|FILE_SHARE_WRITE,
            OPEN_ALWAYS);

        // The file handle.
        HANDLE hFile = (HANDLE)cFile;

        // Test the file has opened successfully.
        ATLASSERT(hr == S_OK);        

        DWORD unBytesWritten;
        cFile.Write(buffer.get(), (DWORD) buffer.get_size(), &unBytesWritten);

        if ( buffer.get_size() != unBytesWritten) {
            RUNTIME_ASSERT(FALSE);
            return false;
        }

        cFile.SetSize(buffer.get_size());

        return true;
    }



    bool BuildDatabaseConnection()
    {
        
        m_cTable.Close();
        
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



        HRESULT hr = FinalizerSP(pRequestInfo,strFullFileName,strFileOriginalName);

        m_cPerfCounter.stop();

        DoTraceMessage(FrameworkInfo,"[Perf-Counter] Execute Finalize for WorkGroup ID: %I64d in %I64d (ms)",get_workgroupid(pRequestInfo),m_cPerfCounter.get_milliseconds() ); 

        if (FAILED(hr)) {            

            OLEDB::TraceErrorRecords(hr);

            DoTraceMessage(FrameworkError,"Error inserting Row [%!HRESULT!]" ,hr); 

        }

        StoreFile(hr,strFullFileName,strFileOriginalName);
        

        DoTraceMessage(FrameworkInfo,"Processamento do ficheiro %!WSTR! foi finalizado", strFullFileName.c_str() );                    


    }
    
    HRESULT FinalizerSP(const RequestType& pRequestInfo, const stringT& strFullFileName, const stringT& strFileOriginalName )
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

    OLEDB::CBCPRowset                       m_cTable;

    uint32_t                                m_unTotalCommited;

    stlsoft::winstl_project::performance_counter    m_cPerfCounter;

};

}}; //END NAMESPACE