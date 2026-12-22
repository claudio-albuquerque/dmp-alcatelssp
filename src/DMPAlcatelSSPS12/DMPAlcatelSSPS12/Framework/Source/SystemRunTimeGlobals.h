//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : 
//
// CREATED ON  : 03/10/2007 17:24:40
//******************************************************************************
#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
        <map>
*/


#include <map>

//TraceLog Message Definition
//#include "SystemRunTimeGlobals.h.tmh" 


namespace FrameworkService {



//******************************************************************************
//CLASS     TRunTimeSystemGlobals
/*!
 \brief     Global Class that is used to Store Global Information At Runtime
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/05/2007 12:06:20
*/
//******************************************************************************
template <  TCHAR const* tchOS_SERVICE,
            TCHAR const* tchMODULE>
class TRunTimeSystemGlobals
{
public:
    struct sServiceDescription {
        CString strServiceName;
        CString strServiceModule;
        CString strService;
    };


    typedef std::map<DWORD,sServiceDescription> mapDWORD2ServiceDesc;

private:
	DWORD					m_dwATLModuleThreadID;
	mapDWORD2ServiceDesc	m_mapServicesMap;
	HANDLE					m_hInitialized;
	CRITICAL_SECTION		m_csSync;




public:
	TRunTimeSystemGlobals(void):
		 m_dwATLModuleThreadID(0)    
	{
		m_hInitialized=CreateEvent(NULL,TRUE,FALSE,NULL);
		InitializeCriticalSection(&m_csSync);
	}

	~TRunTimeSystemGlobals(void)
	{
		DeleteCriticalSection(&m_csSync);
		CloseHandle(m_hInitialized);
	}


	

//////////////////////////////////////////////////////////////////////////
//
//
// Archetype implementation
//

    void SetSystemInitialized(void)
    {
	    SetEvent(m_hInitialized);
    }

    void SetSystemThread(DWORD dw_thread_id)
    {
	    m_dwATLModuleThreadID=dw_thread_id;
    }

    DWORD GetSystemThreadID(void)
    {
        return m_dwATLModuleThreadID;
    }




    bool RegisterService(DWORD dw_service_id,const CString& rstr_name,const CString& rstr_module=tchMODULE)
    {

	    sServiceDescription sServDesc;
	    sServDesc.strServiceName=rstr_name;
	    sServDesc.strServiceModule=rstr_module;
	    sServDesc.strService=tchOS_SERVICE;

	    mapDWORD2ServiceDesc::_Pairib ibRetVal=m_mapServicesMap.insert(mapDWORD2ServiceDesc::value_type(dw_service_id,sServDesc));

	    if (ibRetVal.second==false) {
		    return false;
	    }

	    return true;
    }

    void UnregisterService(DWORD dw_service_id) 
    {
        m_mapServicesMap.erase(dw_service_id);
    }

    void WaitSystemInitialization(void)
    {
        WaitForSingleObjectEx(m_hInitialized,INFINITE,TRUE);
    }

    bool GetAllServices(mapDWORD2ServiceDesc& rmap_services)
    {
        EnterCriticalSection(&m_csSync);

        rmap_services=m_mapServicesMap;

        LeaveCriticalSection(&m_csSync);

        return true;
    }

};
   
};




