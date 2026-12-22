#pragma once

#include "Source_Wrappers/WRPwinstl_findfile_sequence.h"

#include "Source_DMP/BD/SP_Get_LastFileID.h"
#include "Source_DMP/Config/FileListHelpers.hpp"

#include "Source_DMP/IDManager/IDManagerImpl.hpp"
#include "Source_DMP/IDManager/FileIDManagerRegConfigAdaptor.hpp"

#include "Source_Utils/Data/StringListParser.h"
#include "Source_Utils/Files/file_functors.hpp"
#include "Source_Utils/Files/filename_functors.hpp"




#define     MAX_THREADS_PER_INSTANCE                    FrameworkRunningConfig::DMP::Stages::unMAX_THREADS_PER_INSTANCE
#define     DEFAULT_NUMBER_OF_RETRIES                   3
#define     DEFAULT_RETRY_TIMEOUT                       3*60*1000

#define     DEFAULT_NUMBER_OF_THREADS_INTERPRETER       FrameworkRunningConfig::DMP::Stages::unDEFAULT_NUMBER_OF_THREADS_INTERPRETER
#define     DEFAULT_NUMBER_OF_THREADS_BD                FrameworkRunningConfig::DMP::Stages::unDEFAULT_NUMBER_OF_THREADS_BD


#define     DEFAULT_NUMBER_OF_FILESTOPROCESS            2

#define     DEFAULT_COMMIT_LIMIT                        5000

#define     DIRECTORIES_TOKENIZE_CHAR                   L";"


#include "DBINService.hpp.tmh"

template <class _BaseInterface,typename _DataContainer>
DBINService<_BaseInterface,_DataContainer>::DBINService(void):
      m_CDRInterpreter(),
      m_bInitialized(false),
      m_strInstanceID(_T("Unknown")),
      m_nBDThreadNum(DEFAULT_NUMBER_OF_THREADS_BD),
      m_nInterpreterThreadNum(DEFAULT_NUMBER_OF_THREADS_INTERPRETER),          
      m_unProcessCDRsFlags(INFINITE),
      m_unNumberOfFilesToProcess(DEFAULT_NUMBER_OF_FILESTOPROCESS),
      m_bUseGlobalIDManager(false),
      m_pFileIDManager(NULL)

{
}

template <class _BaseInterface,typename _DataContainer>
DBINService<_BaseInterface,_DataContainer>::~DBINService(void)
{
    FinalizeInterpreter();
}


ImplHPP(bool,InitializeInterpreter) (const stringT& str_instance_type)
{

    using namespace FrameworkDMP::IDManager;

    DWORD dwGlobalFileIDFlag;    

    if (m_cRegBDConfig.GetValue(REG_KEY_BD_USEGLOBALFILEIDMANAGER,dwGlobalFileIDFlag) == false) {
        DoTraceMessage(LogError,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito FALSE. Key base Files Instância: %!WSTR!",REG_KEY_BD_USEGLOBALFILEIDMANAGER,m_strInstanceID.c_str());
        dwGlobalFileIDFlag = 0;
    }

    stringT strInstanceType(str_instance_type);

    switch (dwGlobalFileIDFlag)
    {
    case 1:
        strInstanceType = str_instance_type;
        break;

    case 2:
        strInstanceType = IIDManager::GLOBAL_MANAGER;
        break;
    }

    m_bUseGlobalIDManager = dwGlobalFileIDFlag == 0? false : true;
   

    DoTraceMessage(LogInfo,"Inicializando a configuracao do Indexer de Ficheiros...");
    if ( true == m_bUseGlobalIDManager ) {

        if (false == FrameworkSingleton::FileIDManager::GlobalManager::GetInstance()->IsValid(strInstanceType) ) {
            DoTraceMessage(LogFatal,"File ID foi inicializado devido a configuração para Global, no entanto este não se encontra correctamente inicializado");
            return false;
        }

        m_pFileIDManager = FrameworkSingleton::FileIDManager::GlobalManager::GetInstance();

    } else {
        typedef IDManagerImpl<FrameworkDMP::DB::CSP_GetLastFileID, FileIDManagerRegConfigAdaptor<CRegistryBDConfig>>        LocalIDManagerImpl;

        LocalIDManagerImpl* LocalIDManager = new LocalIDManagerImpl ();

        if (false == LocalIDManager->Initialize(m_cRegBDConfig,m_strInstanceType)) {
            DoTraceMessage(LogFatal,"File ID foi inicializado devido a configuração para Local, no entanto a inicialização falhou");
            return false;
        }

        m_pFileIDManager = LocalIDManager;
    }


    m_CDRInterpreter.Initialize(m_pFileIDManager,strInstanceType);

    return true;

}

ImplHPP(void,FinalizeInterpreter) (void)
{

    if ( false == m_bUseGlobalIDManager && NULL == m_pFileIDManager ) {
        delete m_pFileIDManager;
        m_pFileIDManager = NULL;
    }

}

ImplHPP(bool,Initialize) (DWORD,const stringT& str_ID,const stringT& str_instance_type, const stringT& str_reg_key)
{
    using namespace FrameworkRunningConfig::DMP::Files;     //Allow for simpler use of szIN_PROCESSING_ADD_EXTENSION

    m_strInstanceType = str_instance_type;
    m_strInstanceID= str_ID;
    m_bInitialized = false;

    m_cConfigFinalizerThread.InstanceType = str_instance_type.c_str();

    if (m_cRegInstanceGeneral.Initialize(str_reg_key)==false) {

        DoTraceMessage(LogError,"Erro ao inicializar a configuracao referente ao Sistema Geral");
        return false;
    }

    if (m_cRegFilesConfig.Initialize(str_reg_key)==false) {
        DoTraceMessage(LogError,"Erro ao inicializar a configuracao referente aos Ficheiros");
        return false;
    }

    if (m_cRegBDConfig.Initialize(str_reg_key)==false) {
        DoTraceMessage(LogError,"Erro ao inicializar a configuracao referente à Base de Dados");
        return false;
    }

    if (m_cRegBDDBConfig.Initialize(str_reg_key)==false) {
        DoTraceMessage(LogError,"Erro ao inicializar a configuracao referente à Base de Dados [Detailed Billing]");
        return false;
    }

    if (!ReadConfigData())
    {
        return false;
    }

    DoTraceMessage(LogInfo,"Sistema de Configuracao Initializado");

    if (false == InitializeInterpreter(str_instance_type) ) {

        DoTraceMessage(LogError,"Inicialização do Interpretador falhou");
        return false;
    }

    DoTraceMessage(LogInfo,"Verificando a existência de ficheiros em processamento...");
    
    using namespace FrameworkUtils::Data;

    typedef     Parser::StringList<1>       DualStringList;

    DualStringList  cDecodeFileLst (DIRECTORIES_TOKENIZE_CHAR);

    DualStringList::result_type cFileLst = cDecodeFileLst(m_vecSourceDirsAndPrefix);

    CString strMask;
    strMask.Format(L"*%s",szIN_PROCESSING_ADD_EXTENSION);

    for (DualStringList::result_type::const_iterator itDir = cFileLst.begin(), itDirEnd = cFileLst.end(); itDir != itDirEnd; ++itDir)
    {
        winstl::findfile_sequence_w  seqInprocFiles( c_str_data((*itDir)[Parser::First]), strMask, winstl::findfile_sequence_w::files);

        DoTraceMessage(LogDebug,"Procura: *%!WSTR! Directoria: %!WSTR!", szIN_PROCESSING_ADD_EXTENSION, c_str_data((*itDir)[Parser::First]) );

        using FrameworkUtils::File::RemoveExtension;

        std::for_each (seqInprocFiles.begin(), seqInprocFiles.end(), RemoveExtension(szIN_PROCESSING_ADD_EXTENSION) );                
    }

    DoTraceMessage(LogDebug,"Servico DMP Inicializado com sucesso");

    m_bInitialized = true;

    return true;
}


ImplHPP(bool,ReadConfigData) (void)
{

    stringT	    strAux(_T(""));
    DWORD       dwAux;

    // --------------------------------------------------------------------
    // Ler dados do General	

    // --------------------------------------------------------------------
    // Ler dados do General	

    if (m_cRegInstanceGeneral.GetValue(REG_KEY_NUMTHREADS_INTERPRETER,dwAux)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito %d. Key base General Instância: %!WSTR!",REG_KEY_NUMTHREADS_INTERPRETER,DEFAULT_NUMBER_OF_THREADS_INTERPRETER,m_strInstanceID.c_str() );
        m_nInterpreterThreadNum=DEFAULT_NUMBER_OF_THREADS_INTERPRETER;
    } else {
        m_nInterpreterThreadNum=(LONG)dwAux;
        if (m_nInterpreterThreadNum>MAX_THREADS_PER_INSTANCE && m_nInterpreterThreadNum<0) {
            DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito %d. Key base General Instância: %!WSTR!",REG_KEY_NUMTHREADS_INTERPRETER,DEFAULT_NUMBER_OF_THREADS_INTERPRETER,m_strInstanceID.c_str() );
            m_nInterpreterThreadNum=DEFAULT_NUMBER_OF_THREADS_INTERPRETER;
        }
    }

    if (m_cRegInstanceGeneral.GetValue(REG_KEY_THREADSPERPROC_INTERPRETER,dwAux)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito true. Key base General Instância: %!WSTR!",REG_KEY_THREADSPERPROC_INTERPRETER,m_strInstanceID.c_str() );
        dwAux=1;
    }
    if (dwAux==1) {
        m_nInterpreterThreadNum*=-1;
    }

    if (m_cRegInstanceGeneral.GetValue(REG_KEY_NUMTHREADS_BD,dwAux)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito %d. Key base General Instância: %!WSTR!",REG_KEY_NUMTHREADS_BD,DEFAULT_NUMBER_OF_THREADS_BD,m_strInstanceID.c_str() );
        m_nBDThreadNum=DEFAULT_NUMBER_OF_THREADS_BD;
    } else {
        m_nBDThreadNum=(LONG)dwAux;
        if (m_nBDThreadNum > MAX_THREADS_PER_INSTANCE && m_nBDThreadNum < 0) {
            DoTraceMessage(LogWarn,"Erro ao ler do registry o valor de %!WSTR! é inválido, assumindo valor por defeito %d. Key base General Instância: %!WSTR!",REG_KEY_NUMTHREADS_BD,DEFAULT_NUMBER_OF_THREADS_BD,m_strInstanceID.c_str() );
            m_nBDThreadNum=DEFAULT_NUMBER_OF_THREADS_BD;
        }
    }

    if (m_cRegInstanceGeneral.GetValue(REG_KEY_THREADSPERPROC_BD,dwAux)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito true. Key base General Instância: %!WSTR!",REG_KEY_THREADSPERPROC_BD,m_strInstanceID.c_str() );
        dwAux=1;
    }
    if (dwAux==1) {
        m_nBDThreadNum*=-1;
    }


    if (m_cRegInstanceGeneral.GetValue(REG_KEY_BD_NUMBEROFFILESTOPROCESS,m_unNumberOfFilesToProcess)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito %d. Key base General Instância: %!WSTR!",REG_KEY_BD_NUMBEROFRETRIES,DEFAULT_NUMBER_OF_RETRIES,m_strInstanceID.c_str() );
        m_unNumberOfFilesToProcess=DEFAULT_NUMBER_OF_FILESTOPROCESS;		
    }    

    if (m_cRegInstanceGeneral.GetValue(REG_KEY_BD_PROCESSCDRSFLAG,m_unProcessCDRsFlags)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito de processar todos os CDRs. Key base General Instância: %!WSTR!",REG_KEY_BD_PROCESSCDRSFLAG,m_strInstanceID.c_str() );
        m_unProcessCDRsFlags=INFINITE;		
    }





    

    // --------------------------------------------------------------------
    // Ler dados do FILES
    stringT                         strDestinationDir;
    stringT                         strErrorDir;
    vecStringT                      vecSourceDirsAndPrefix;
    bool                            bOnFailureMoveToError;


    if (m_cRegFilesConfig.GetValue(REG_KEY_FILEMASK,m_strFileMask)==false) {
        DoTraceMessage(LogError,"Erro ao ler do registry o valor %!WSTR!. Key base Files Instância: %!WSTR!",REG_KEY_FILEMASK,m_strInstanceID.c_str() );
        return false;
    }


    if (m_cRegFilesConfig.GetValue(REG_KEY_DESTINATIONDIR,strDestinationDir)==false) {
        DoTraceMessage(LogError,"Erro ao ler do registry o valor %!WSTR!. Key base Files Instância: %!WSTR!",REG_KEY_DESTINATIONDIR,m_strInstanceID.c_str() );
        return false;
    }

    if (m_cRegFilesConfig.GetValue(REG_KEY_SOURCEDIR,m_vecSourceDirsAndPrefix)==false) {
        DoTraceMessage(LogError,"Erro ao ler do registry o valor %!WSTR!. Key base Files Instância: %!WSTR!",REG_KEY_SOURCEDIR,m_strInstanceID.c_str() );
        return false;
    }


    if (m_cRegFilesConfig.GetValue(REG_KEY_ERRORDIR,strErrorDir)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!. Key base Files Instância: %!WSTR!",REG_KEY_ERRORDIR,m_strInstanceID.c_str() );
        strErrorDir=_T("");
    }



    // --------------------------------------------------------------------
    // BD    
    stringT                         strUploadTablesConnectionString;
    bool                            bCallFinalizeSP;
    stringT                         strSPFinalCDR;


    if (m_cRegBDConfig.GetValue(REG_KEY_BD_ONFAILUREMOVETOERROR,dwAux)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo o valor por defeito false. Key base Files Instância: %!WSTR!",REG_KEY_BD_ONFAILUREMOVETOERROR,m_strInstanceID.c_str() );
        bOnFailureMoveToError=false;
    } else {
        bOnFailureMoveToError= dwAux==0?false:true;
    }


    if (m_cRegBDConfig.GetValue(REG_KEY_BD_SP_CONNECTION_STRING,m_strSPDBConnectionString)==false) {
        DoTraceMessage(LogError,"Erro ao ler do registry o valor %!WSTR!. Key base Files Instância: %!WSTR!",REG_KEY_BD_SP_CONNECTION_STRING,m_strInstanceID.c_str() );
        return false;
    }

    if (m_cRegBDConfig.GetValue(REG_KEY_BD_UPLOADTABLES_CONNECTION_STRING,strUploadTablesConnectionString)==false) {
        DoTraceMessage(LogError,"Erro ao ler do registry o valor %!WSTR!. Key base Files Instância: %!WSTR!",REG_KEY_BD_UPLOADTABLES_CONNECTION_STRING,m_strInstanceID.c_str() );
        return false;
    }


    if (m_cRegBDConfig.GetValue(REG_KEY_BD_SPFINALIZERCDR,strSPFinalCDR)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!. Key base Files Instância: %!WSTR!",REG_KEY_BD_SPFINALIZERCDR,m_strInstanceID.c_str() );
        strSPFinalCDR=_T("");
    }

    if (m_cRegBDConfig.GetValue(REG_KEY_BD_RETRYSLEEPTIME,m_unSleepTime)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito %d. Key base Files Instância: %!WSTR!",REG_KEY_BD_RETRYSLEEPTIME,DEFAULT_RETRY_TIMEOUT,m_strInstanceID.c_str() );
        m_unSleepTime=DEFAULT_RETRY_TIMEOUT;
    }

    if (m_cRegBDConfig.GetValue(REG_KEY_BD_NUMBEROFRETRIES,m_unNumberOfRetries)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito %d. Key base Files Instância: %!WSTR!",REG_KEY_BD_NUMBEROFRETRIES,DEFAULT_NUMBER_OF_RETRIES,m_strInstanceID.c_str() );
        m_unNumberOfRetries=DEFAULT_NUMBER_OF_RETRIES;
    }


    if (m_cRegBDConfig.GetValue(REG_KEY_BD_CALLSPFINALIZERCDR,dwAux)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito false. Key base Files Instância: %!WSTR!",REG_KEY_BD_CALLSPFINALIZERCDR,m_strInstanceID.c_str() );
        bCallFinalizeSP=false;
    } else {
        bCallFinalizeSP = dwAux == 0? false : true;
    }

    if (m_cRegBDConfig.GetValue(REG_KEY_BD_GETMAXIDSP,m_strGetMaxIDSP)==false) {
        DoTraceMessage(LogWarn,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito. Key base Files Instância: %!WSTR!",REG_KEY_BD_GETMAXIDSP,m_strInstanceID.c_str() );
    }


    // --------------------------------------------------------------------
    // BD - Detailed Billing
    stringT                         strTableName_DB;
    stringT                         strTableName_DBIN;

    if (m_cRegBDDBConfig.GetValue(REG_KEY_BD_UPLOADTABLENAME_DB,strTableName_DB) == false) {
        DoTraceMessage(LogError,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito dbo.DMP_Repository_Alcatel_SSP_DB. Key base Files Instância: %!WSTR!",REG_KEY_BD_UPLOADTABLENAME_DB,m_strInstanceID.c_str() );
        strTableName_DB = L"dbo.DMP_Repository_Alcatel_SSP_DB";        
    }
    
    if (m_cRegBDDBConfig.GetValue(REG_KEY_BD_UPLOADTABLENAME_DBIN,strTableName_DBIN) == false) {
        DoTraceMessage(LogError,"Erro ao ler do registry o valor %!WSTR!, assumindo valor por defeito dbo.DMP_Repository_Alcatel_SSP_DBIN. Key base Files Instância: %!WSTR!",REG_KEY_BD_UPLOADTABLENAME_DBIN,m_strInstanceID.c_str() );
        strTableName_DB = L"dbo.DMP_Repository_Alcatel_SSP_DBIN";        
    }


    DoTraceMessage(LogInfo,"Ler configuracao do registry finalizada com Sucesso");
    
    

    //Commit dos dados   

    // Done at Initialize
    // m_cConfigFinalizerThread = str_instance_type;

    m_cConfigFinalizerThread.OnFailureMoveToError=bOnFailureMoveToError;
    m_cConfigFinalizerThread.SPDBConnectionString=m_strSPDBConnectionString;
    m_cConfigFinalizerThread.UploadTablesDBConnectionString=strUploadTablesConnectionString;
    
    mapStringT2StringT mapTableNames;

    mapTableNames.insert( mapStringT2StringT::value_type(TABLE_ALCATEL_SSP_DB, strTableName_DB) );
    mapTableNames.insert( mapStringT2StringT::value_type(TABLE_ALCATEL_SSP_DBIN, strTableName_DBIN) );
    m_cConfigFinalizerThread.TableNames = mapTableNames;

    
    m_cConfigFinalizerThread.DestinationDir=strDestinationDir;
    m_cConfigFinalizerThread.ErrorDir=strErrorDir;
    m_cConfigFinalizerThread.SPFinalizeCDR=strSPFinalCDR;
    m_cConfigFinalizerThread.NumberOfRetries=m_unNumberOfRetries;
    m_cConfigFinalizerThread.SleepTime=m_unSleepTime;    
    m_cConfigFinalizerThread.CallFinalizeSP=bCallFinalizeSP;    


    return true;

}

ImplHPP(bool,Finalize) ()
{
    return true;
}

ImplHPP(void,GetWorkersConfigData) (FrameworkDMP::Decoder::CDRDecoderConfigData& ref_decoder_cnfg, 
                                    FrameworkDMP::Finalizer::CDRFinalizerConfigData& ref_finalizer_cnfg)
{
    ref_decoder_cnfg = m_cConfigDecoderThread;
    ref_finalizer_cnfg = m_cConfigFinalizerThread;
}

ImplHPP(bool,BeginOperation) (void)
{
    if (!ReadConfigData())
    {
        return false;
    }
    
    SetFirstWorkerPoolSize(m_nInterpreterThreadNum);
    SetSecondWorkerPoolSize(m_nBDThreadNum);
    

    //m_CDRInterpreter.SetProcessingFlags(m_unProcessCDRsFlags,m_bProcessStudyCDRs,m_bProcessInvalidCDRs);
    return true;

}

ImplHPP(bool,EndOperation)()
{
    return true;
}



ImplHPP(bool,GetWorkItems)(vecData& _ref)
{

    if (m_bInitialized==false) {
        RUNTIME_ASSERT(FALSE);
        return false;
    }

    DWORD unFilesInQueue=(DWORD) GetWorkGroupItemsInQueue();


    if ( unFilesInQueue >= m_unNumberOfFilesToProcess) {
        DoTraceMessage(LogInfo,"Files in Processing: %d",unFilesInQueue);
        return true;
    }

    DWORD unNumberOfFiles = m_unNumberOfFilesToProcess-unFilesInQueue;

    //! Get the available files
    using namespace   FrameworkUtils::Data;

    typedef FrameworkDMP::Config::FileListManager< Parser::StringList<3> >     FileListManager;

    FileListManager::decoder_result_type        FileList;
    FileListManager                             cFileListManager(DIRECTORIES_TOKENIZE_CHAR);

    FileList = cFileListManager.BuildFileList(m_vecSourceDirsAndPrefix,m_strFileMask, 1 );

    DoTraceMessage(LogInfo,"Renomeando ficheiros...");

    vecpairStringT  vecFileListWorkGroup;

    //! Rename Files to process
    for (FileListManager::decoder_result_type::iterator it=FileList.begin(), itEnd=FileList.end(); it != itEnd; ++it)
    {

        stringT    strOriginalFileName = (*it)[Parser::First];

        FrameworkUtils::Filename::AppendPrefix cAppendPrefix;
        cAppendPrefix((*it)[Parser::First], (*it)[Parser::Forth] );

        (*it)[Parser::First] += FrameworkRunningConfig::DMP::Files::szIN_PROCESSING_ADD_EXTENSION;
        FrameworkUtils::File::RenameFile cRenameFile;
        cRenameFile( strOriginalFileName, (*it)[Parser::First] );


        vecFileListWorkGroup.push_back( vecpairStringT::value_type( (*it)[Parser::First],(*it)[Parser::Third] ) );
    }

    //! Process each WorkGroup item (Files)
    using FrameworkDMP::WorkManager::FileWorkItemManager;
    using FrameworkDMP::WorkManager::vecFileWorkItems;

    for (vecpairStringT::const_iterator itFileList=vecFileListWorkGroup.begin(), itFileListEnd=vecFileListWorkGroup.end(); itFileList != itFileListEnd ; ++itFileList)
    {
        DoTraceMessage(LogDebug,"Processando ficheiro %!WSTR!...", (*itFileList).first.c_str() );

        FileWorkItemManager cFile;
        cFile.CreateWorkItems((*itFileList).first);

        const vecFileWorkItems& refSFileWItem = cFile.GetFileWorkItemList();

        for (vecFileWorkItems::const_iterator itWorkGroupList=refSFileWItem.begin(), itWorkGroupListEnd=refSFileWItem.end(); 
            itWorkGroupList != itWorkGroupListEnd;
            ++itWorkGroupList)
        {
            DoTraceMessage(LogDebug,"File Work Item %!WSTR!...", (*itWorkGroupList).strFileName.c_str() );

            _DataContainer::value_type sCDRWorkItem;

            m_CDRInterpreter.SetBulkCDRFile( (*itWorkGroupList) );

            while (m_CDRInterpreter.GetNextSingleCDR(sCDRWorkItem)==true) {
                _ref.push_back(sCDRWorkItem);
            }            

            set_moduleid(sCDRWorkItem,(*itFileList).second);

            _ref.push_back(sCDRWorkItem);

        }  

    }


    return true;
}


ImplHPP(bool,OpInitialize)()
{ 
    return true;
}


ImplHPP(bool,OpFinalize)()
{
    return true;
}

