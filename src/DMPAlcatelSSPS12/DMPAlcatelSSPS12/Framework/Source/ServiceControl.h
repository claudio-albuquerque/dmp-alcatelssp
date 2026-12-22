#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

//Dependencies
#include "Source_Utils/COM/TUDTSafeArray.h"

//TraceLog Message Definition
//#include "ServiceControl.h.tmh" 






#define SERVICECONTROL_IMPLEMENTATION() 	\
    CServiceControl m_cServiceControl;      \
    STDMETHOD(GetAllServices)(SAFEARRAY** pps_service_table) {return m_cServiceControl.GetAllServices(pps_service_table);}   \
    STDMETHOD(PauseService)(DWORD dw_service_id) {return m_cServiceControl.PauseService(dw_service_id);}                     \
    STDMETHOD(ContinueService)(DWORD dw_service_id) {return m_cServiceControl.ContinueService(dw_service_id);}               \
    STDMETHOD(PauseAllServices)(void) {return m_cServiceControl.PauseAllServices();}                                         \
    STDMETHOD(ContinueAllServices)(void) {return m_cServiceControl.ContinueAllServices();}                                   \
    STDMETHOD(GetServiceStatus)(DWORD dw_service_id,eServiceStatus* e_status) {return GetServiceStatus (dw_service_id,e_status);} 


namespace FrameworkService { namespace WMI {




class  ATL_NO_VTABLE CServiceControl: public IServiceControl
    //public IDispatchImpl<IServiceControl,&__uuidof(IServiceControl), &__uuidof(__ServiceControl_TLB)>
	
{
public:
	CServiceControl()
	{
	}


public:
	
    
    STDMETHOD(GetAllServices)(SAFEARRAY** pps_service_table)
	{

		RunTimeGlobals::GetInstance()->WaitSystemInitialization();

		RunTimeGlobals::mapDWORD2ServiceDesc mapServices;

		if (RunTimeGlobals::GetInstance()->GetAllServices(mapServices)==false) {
			return E_FAIL;
		}

		TUDTSafeArray<sServiceTable> saSrvTable(CAtlModule::m_libid);

		if (saSrvTable.Create((DWORD)mapServices.size())!=S_OK) {
			return E_OUTOFMEMORY;
		}

		size_t nCount=0;
		for (RunTimeGlobals::mapDWORD2ServiceDesc::iterator it=mapServices.begin(), itEnd = mapServices.end();
			it != itEnd; ++it, ++nCount)
		{
			sServiceTable sSrv;

			sSrv.bstrServiceName=(*it).second.strServiceName.AllocSysString();
			sSrv.bstrModule=(*it).second.strServiceModule.AllocSysString();
			sSrv.bstrOsService=(*it).second.strService.AllocSysString();
			sSrv.dwIndex=(*it).first;

			saSrvTable.Set((long)nCount,sSrv);

		}

		*pps_service_table=saSrvTable.Detach();

		return S_OK;
	}
    
	
	
	STDMETHOD(PauseService)(DWORD dw_service_id)
	{

		RunTimeGlobals::GetInstance()->WaitSystemInitialization();

		RunTimeGlobals::mapDWORD2ServiceDesc mapServices;

		RunTimeGlobals::GetInstance()->GetAllServices(mapServices);

		RunTimeGlobals::mapDWORD2ServiceDesc::iterator it=mapServices.find(dw_service_id);

		if (it==mapServices.end()) {
			//LOG MESSAGE
			return E_FAIL;
		}

		PostThreadMessageEx(RunTimeGlobals::GetInstance()->GetSystemThreadID(),ThreadMessages::unWM_PAUSE_SERVICE,GetCurrentThreadId(),dw_service_id);

		DWORD dwRet=MsgWaitForMultipleObjects(0,NULL,FALSE,FrameworkRunningConfig::unSERVICE_THREAD_REPLY_TIMEOUT,QS_ALLPOSTMESSAGE);

		if (dwRet==WAIT_OBJECT_0) {
			MSG msg;
			GetMessage(&msg,NULL,0,0);

			return S_OK;
		}

		return E_FAIL;
	}


    STDMETHOD(ContinueService)(DWORD dw_service_id)
	{

		RunTimeGlobals::GetInstance()->WaitSystemInitialization();

		RunTimeGlobals::mapDWORD2ServiceDesc mapServices;

		RunTimeGlobals::GetInstance()->GetAllServices(mapServices);

		RunTimeGlobals::mapDWORD2ServiceDesc::iterator it=mapServices.find(dw_service_id);

		if (it==mapServices.end()) {
			//LOG MESSAGE
			return E_FAIL;
		}

		PostThreadMessageEx(RunTimeGlobals::GetInstance()->GetSystemThreadID(),ThreadMessages::unWM_CONTINUE_SERVICE,GetCurrentThreadId(),dw_service_id);

		DWORD dwRet=MsgWaitForMultipleObjects(0,NULL,FALSE,FrameworkRunningConfig::unSERVICE_THREAD_REPLY_TIMEOUT,QS_ALLPOSTMESSAGE);

		if (dwRet==WAIT_OBJECT_0) {
			MSG msg;
			GetMessage(&msg,NULL,0,0);

			return S_OK;
		}

		return E_FAIL;
	}


    STDMETHOD(PauseAllServices)(void)
	{

		RunTimeGlobals::GetInstance()->WaitSystemInitialization();

		PostThreadMessageEx(RunTimeGlobals::GetInstance()->GetSystemThreadID(),ThreadMessages::unWM_PAUSE_ALL_SERVICES,GetCurrentThreadId(),0);

		DWORD dwRet=MsgWaitForMultipleObjects(0,NULL,FALSE,FrameworkRunningConfig::unSERVICE_THREAD_REPLY_TIMEOUT,QS_ALLPOSTMESSAGE);

		if (dwRet==WAIT_OBJECT_0) {
			MSG msg;
			GetMessage(&msg,NULL,0,0);

			return S_OK;
		}

		return E_FAIL;
	}

    STDMETHOD(ContinueAllServices)(void)
	{
		RunTimeGlobals::GetInstance()->WaitSystemInitialization();

		PostThreadMessageEx(RunTimeGlobals::GetInstance()->GetSystemThreadID(),ThreadMessages::unWM_CONTINUE_ALL_SERVICES,GetCurrentThreadId(),0);

		DWORD dwRet=MsgWaitForMultipleObjects(0,NULL,FALSE,FrameworkRunningConfig::unSERVICE_THREAD_REPLY_TIMEOUT,QS_ALLPOSTMESSAGE);

		if (dwRet==WAIT_OBJECT_0) {
			MSG msg;
			GetMessage(&msg,NULL,0,0);

			return S_OK;
		}

		return E_FAIL;
	}

    STDMETHOD(GetServiceStatus)(DWORD dw_service_id,eServiceStatus* e_status)
	{

		RunTimeGlobals::GetInstance()->WaitSystemInitialization();

		RunTimeGlobals::mapDWORD2ServiceDesc mapServices;

		RunTimeGlobals::GetInstance()->GetAllServices(mapServices);

		RunTimeGlobals::mapDWORD2ServiceDesc::iterator it=mapServices.find(dw_service_id);

		if (it==mapServices.end()) {
			//LOG MESSAGE
			return E_FAIL;
		}

		PostThreadMessageEx(RunTimeGlobals::GetInstance()->GetSystemThreadID(),ThreadMessages::unWM_GET_SERVICE_STATUS,(WPARAM)dw_service_id,(LPARAM)GetCurrentThreadId());

		DWORD dwRet=MsgWaitForMultipleObjects(0,NULL,FALSE,4*FrameworkRunningConfig::unSERVICE_THREAD_REPLY_TIMEOUT,QS_ALLPOSTMESSAGE);

		if (dwRet==WAIT_OBJECT_0) {
			MSG msg;
			GetMessage(&msg,NULL,0,0);
			*e_status=(eServiceStatus)msg.wParam;
			return S_OK;
		}

		return E_FAIL;
	}
    
};

}}; //END Namespace