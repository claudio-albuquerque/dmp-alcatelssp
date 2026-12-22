#pragma once


#include "RegistryInterface.h"

//Standard Framework DMP Configs
#include "Source_DMP/Workers/CDRDecoderConfigData.h"
#include "Source_DMP/Workers/CDRFinalizerConfigData.h"

#include "Source_DMP/IDManager/IDManager.h"



template <  typename        _BaseInterface,
            typename        _DataContainer
> class DBINService: public _BaseInterface
{
    
    typedef typename    _DataContainer                     vecData;
    typedef typename    _BaseInterface                     base_class;
   
public:
    DBINService::DBINService(void);

    virtual ~DBINService(void);
    
    bool Initialize(DWORD dw_ID,const stringT& str_ID,const stringT& str_instance_type,const stringT& str_reg_key);  
    
    bool Finalize();

    bool BeginOperation();

    bool EndOperation();
   
    void GetWorkersConfigData( FrameworkDMP::Decoder::CDRDecoderConfigData& ref_stage1_cnfg, FrameworkDMP::Finalizer::CDRFinalizerConfigData& ref_stage2_cnfg);
    
    bool OpInitialize();

    bool GetWorkItems(vecData& _ref);

    bool OpFinalize();


private:
    bool InitializeInterpreter(const stringT& str_instance_type);
    void FinalizeInterpreter();

    bool ReadConfigData(void);


private:
    //State
    bool							m_bInitialized;
    stringT							m_strInstanceID;
    stringT                         m_strInstanceType;

    // Thread Config
    LONG                            m_nInterpreterThreadNum;
    LONG                            m_nBDThreadNum;
    
    //File Config            
    vecStringT                      m_vecSourceDirsAndPrefix;
    stringT                         m_strFileMask;


    //Global FileID Manager
    bool                            m_bUseGlobalIDManager;    
    FrameworkDMP::IDManager::IIDManager     *m_pFileIDManager;


    //Registry Readers
    CRegistryBDConfig               m_cRegBDConfig;
    CRegistryInstanceGeneral        m_cRegInstanceGeneral;
    CRegistryFilesConfig		    m_cRegFilesConfig;
    CRegistryBDDetailedBillingConfig m_cRegBDDBConfig;

    //Shared Thread Configs
    FrameworkDMP::Decoder::CDRDecoderConfigData            m_cConfigDecoderThread;
    FrameworkDMP::Finalizer::CDRFinalizerConfigData        m_cConfigFinalizerThread;

    //DB Configs
    stringT                         m_strSPDBConnectionString;
    stringT                         m_strGetMaxIDSP;
    DWORD                           m_unBatchLimit;
    DWORD                           m_unNumberOfRetries;
    DWORD                           m_unSleepTime;

    //Process Flags
    DWORD                           m_unNumberOfFilesToProcess;
    DWORD                           m_unProcessCDRsFlags;
    
    DBINInterpreter                 m_CDRInterpreter;
   
};


#define ImplHPP_Class   DBINService
#define ImplHPP_Param1  _BaseInterface
#define ImplHPP_Param2  _DataContainer

#define ImplHPP(_RetVal,_Method)    template <class ImplHPP_Param1,typename ImplHPP_Param2> _RetVal ImplHPP_Class<ImplHPP_Param1,ImplHPP_Param2>::_Method

#include "DBINService.hpp"


#undef ImplHPP_Class
#undef ImplHPP_Param1
#undef ImplHPP_Param2
