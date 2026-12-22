// DMPAlcatelSSPS12.cpp : Implementation of WinMain
#define  PRINT_FILE_DETAILS_ON_COMPILATION

#include "stdafx.h"
#include "resource.h"

#include "FrameworkWPPImpl.h"

#include "TTKInterpreter.h"         // CDR Interpreter for TTK
#include "DBINInterpreter.h"        // CDR Interpreter for DBIN
#include "TTKService.h"		        // Service
#include "DBINService.h"		    // Service
#include "TTKCDRDecoder.h"
#include "TTKCDRFinalizer.h"
#include "DBCDRDecoder.h"
#include "DBCDRFinalizer.h"

#include "MyServiceControl.h"

#include "TraceLogger/TraceLogger.h"
#include "CrashLib/CrashLib.h"

#include "Source/ServiceManager.hpp"


#include "DMPAlcatelSSPS12.cpp.tmh"



class WppInitTracing
{
private:
    GUID                        m_TraceGUID;
    stringT                     m_strTraceName;

public:
    WppInitTracing(TCHAR* str_tracing_name):
      m_strTraceName(str_tracing_name)
      {
          m_TraceGUID = WPP_GET_CONTROL_GUID(0);
          WPP_INIT_TRACING(str_tracing_name);
      }

      ~WppInitTracing()
      {
          WPP_CLEANUP();
      }

      GUID get_trace_guid() const
      {
          return m_TraceGUID;
      }

      stringT get_trace_name() const
      {
          return m_strTraceName;
      }
};




// The module attribute causes WinMain to be automatically implemented for you
[ module(SERVICE, uuid = "{F256F189-D609-468A-ACB3-F93E631F1445}", 
		 name = "DMPAlcatelSSPS12", 
		 helpstring = "DMPAlcatelSSPS12 1.0 Type Library", 
		 resource_name="IDS_SERVICENAME") ]
class CDMPAlcatelSSPS12Module
{
public:
	HRESULT InitializeSecurity() throw()
	{
		return CoInitializeSecurity(NULL, 0, NULL, NULL, RPC_C_AUTHN_LEVEL_NONE,RPC_C_IMP_LEVEL_IDENTIFY, NULL, EOAC_NONE, NULL);
	}



    void RunMessageLoop() throw()
    {              
        WppInitTracing       cTraceProvider(L"TIMM-DMP.Alcatel.SSPS12");
        TraceLogger::ETLFile cETWLog;


        if ( false == cETWLog.Initialize(cTraceProvider.get_trace_guid(),L"DMPASSP",REGISTRY_LOCAL_LOGSERVICE,TraceLogger::ETLFile::eDailly) ) {

            LogEventEx(0, L"System has failed to Initialize Log System. Service will stop.",EVENTLOG_ERROR_TYPE);
            LogEventEx(0, L"Check if the account the service is running on a account with writing permissions on HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Tracing",EVENTLOG_INFORMATION_TYPE);

            return;
        }

        if ( ERROR_SUCCESS != cETWLog.StartSession(cTraceProvider.get_trace_name().c_str(), NULL, EVENT_TRACE_FILE_MODE_SEQUENTIAL | EVENT_TRACE_USE_LOCAL_SEQUENCE | EVENT_TRACE_REAL_TIME_MODE ) ) {

            LogEventEx(0, L"System has failed to Start the Log System. Service will stop.",EVENTLOG_ERROR_TYPE);
            LogEventEx(0, L"Check if the account the service is running on a account with writing permissions on HKEY_LOCAL_MACHINE\\SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Tracing",EVENTLOG_INFORMATION_TYPE);

            return;
        }



        RunTimeGlobals::GetInstance()->SetSystemThread(GetCurrentThreadId());


        // Escrever versao da Framework
        DoTraceMessage(LogInfo,"%!WSTR!",TraceLogger::BuildStartBanner(L"DMPAlcatelSSPS12.exe").c_str());
        DoTraceMessage(LogInfo,"%!WSTR!",FrameworkService::szFrameworkVersion);

        // CrashLib
        LoadCrashSystemProtection(_T("DMPAlcatelSSPS12") );


        Exceptions::SEHExceptionsHandler    SEHTransform;



        try {

            while (Main()==false);

        } catch (...) 
        {
        }



    }



    bool Main()
    {
        framework_initialization  frameworkinit;


        using namespace FrameworkService::WMI;
        using namespace FrameworkDMP::ServiceDefinitions;        

        CMonitoringHelpers::vecRegistrationInfo vecRegistration;
        CMonitoringHelpers::SRegistrationInfo sRegister;


        sRegister.guidClsid=__uuidof(CMyServiceControl);
        sRegister.guidIID=__uuidof(WMI::IServiceControl);
        sRegister.strDescription=szServiceDescription;
        sRegister.strModule=szModuleName;
        vecRegistration.push_back(sRegister);

        CMonitoringHelpers::ServiceManagmentRegistration(vecRegistration);

        
   
        ServiceType <
            szInstanceType_T1,
            TwoStageDMPService <DBINService,CDBCDRDecoder,CDBCDRFinalizer>,
            szServiceName,				//Nome do servico
            szRegScheduleKey
        > cService1;

        ServiceType <
            szInstanceType_T2,
            TwoStageDMPService <TTKService,CTTKCDRDecoder,CTTKCDRFinalizer>,
            szServiceName,				//Nome do servico
            szRegScheduleKey
        > cService2;

        typedef InstanceManager::ServiceManager<IServiceBase,IServiceType,TRegistryConfigurator<szRegKey> > ServiceHandler; 

        ServiceHandler::service_type_container vecSrvType;
        vecSrvType.push_back(&cService1);
        vecSrvType.push_back(&cService2);
        
        ServiceHandler cSrvManager;
        cSrvManager.Initialize(vecSrvType);

        cSrvManager.CreateServices();
        


        if (cSrvManager.StartMessageLoop()==true) {
            return true;
        }


        return true;
    }
};

