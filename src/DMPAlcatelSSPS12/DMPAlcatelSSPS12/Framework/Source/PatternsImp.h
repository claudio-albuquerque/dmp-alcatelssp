//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Patterns Implementation
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
        <map>
        <vector>
        <typeinfo>
        TException.h
        Source_Utils/Syncronization/SyncronizationPrimitives.h
        Source_Utils/Threads/Thread.hpp
        SingletonsImp.h
*/

#include <map>
#include <vector>
#include <typeinfo>

//Dependencies
#include "TException.h"
#include "Source_Utils/Syncronization/SyncronizationPrimitives.h"
#include "Source_Utils/Threads/Thread.hpp"

#include "SingletonsImp.h"
#include "Patterns_Functor.h"

//TraceLog Message Definition
//#include "PatternsImp.h.tmh"


namespace FrameworkPatterns  { 


    using namespace FrameworkUtils::Synchronization;
    using namespace FrameworkUtils::Exceptions;
    using namespace FrameworkUtils::Threads;
    using namespace std;




//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
//
// Async Notificator
//
// Implements:
//	- RegisterKeyChangeNotification() for PostThreadMessage
//	- (TODO) RegisterKeyChangeNotification() for APCs
//	- (TODO) RegisterKeyChangeNotification() for IO Completion Ports
//	- NotifyRegistrations()
//
//////////////////////////////////////////////////////////////////////////

interface INotifierPattern {
    //In the future consider add DWORD for notif identification
    virtual void NotifyRegistration(void)=0;
};

template <  class _TNotifier = INotifierPattern,
            DWORD dwMAX_FAILURES=6>
class TAsyncNotifier: public _TNotifier
{
private:
	typedef std::map<DWORD,DWORD>	mapDWORD2DWORD;

	mapDWORD2DWORD		m_mapID_Message;
	mapDWORD2DWORD		m_mapID_NotificationFailures;

    CCriticalSectionAutoInit    m_csAsync;
public:

  

    TAsyncNotifier()
    {
    }

    virtual ~TAsyncNotifier()
    {
    }

    
	//
	// Register for PostThreadMessage Notification
	//
	bool RegisterNotification(DWORD dwThreadId,DWORD wmMessage)
	{

        CAutoLockCriticalSection sync(&m_csAsync);
		mapDWORD2DWORD::_Pairib ibRetVal=m_mapID_Message.insert(mapDWORD2DWORD::value_type(dwThreadId,wmMessage));

		return ibRetVal.second;
	}

    //
    // Unregister for PostThreadMessage Notification
    //
    void UnregisterNotification(DWORD dwThreadId)
    {

        CAutoLockCriticalSection sync(&m_csAsync);
        m_mapID_Message.erase(dwThreadId);        
    }

	void NotifyRegistration(void)
	{
        CAutoLockCriticalSection sync(&m_csAsync);

		//
		// PostThreadMessage Notification
		//
		for (mapDWORD2DWORD::iterator it=m_mapID_Message.begin(), itEnd = m_mapID_Message.end();it != itEnd ; ++it)
		{
			if (PostThreadMessage((*it).first,(*it).second,0,0)==FALSE) {
				
                RUNTIME_ASSERT(_T("PostThreadMessage failed"));
				
                mapDWORD2DWORD::iterator itFail=m_mapID_NotificationFailures.find((*it).first);

				if (itFail==m_mapID_NotificationFailures.end()) {
					m_mapID_NotificationFailures.insert(mapDWORD2DWORD::value_type((*it).first,1));
				} else {
									 
					if (PostThreadMessage((*it).first,(*it).second,0,0)==FALSE) {
						ATLTRACE(_T("PostThreadMessage Retried and failed"));
						(*itFail).second++;
					} else {
						ATLTRACE(_T("PostThreadMessage Retried with success"));
						(*itFail).second=0;
					}
				}
			}
		}

		//
		// Eliminate failures
		//
		for (mapDWORD2DWORD::iterator it=m_mapID_NotificationFailures.begin(), itEnd = m_mapID_NotificationFailures.end(); it != itEnd ; )
		{
			if ((*it).second >= dwMAX_FAILURES) {
				m_mapID_Message.erase((*it).first);
				it=m_mapID_NotificationFailures.erase(it);
				continue;
			}

			it++;
		}

	}
};

//////////////////////////////////////////////////////////////////////////
//
//  RIIA Helper for TAsyncNotifier
//
template<class _TBase>
class TAsyncNotifierHelper
{
private:
    _TBase* m_pThis;

public:    
    TAsyncNotifierHelper(_TBase* pThis):
      m_pThis(pThis)
      {      
          RUNTIME_ASSERT(pThis!=NULL);

          if (pThis!=NULL) {
              m_pThis->Monitor();
              m_pThis->RegisterNotification(GetCurrentThreadId(),ThreadMessages::unWM_TIMER_CHANGED);
          }
          
      }

      ~TAsyncNotifierHelper()
      {
          if (m_pThis!=NULL) {
              m_pThis->Unmonitor(false);
              m_pThis->UnregisterNotification(GetCurrentThreadId());
          }

      }
};






//////////////////////////////////////////////////////////////////////////
//
//  TDispatcher Class
//
template <  typename _Type,
            typename _Key,
            bool bDeleteAllOnDestructor=true>
class TDispatcher
{

private:
    typedef std::map<_Key,_Type>	            mmapKeyType;
    
    mmapKeyType                                 m_mmapRegistry;
    CInterlockedIntrinsic                       m_lkSync;
public:

    typedef  FrameworkUtils::Exceptions::TException<CString,_Key>            TDispatcherException;

    TDispatcher():
      m_lkSync()
    {

    }

    virtual ~TDispatcher()
    {
        if (bDeleteAllOnDestructor==true) {

            for (mmapKeyType::iterator it = m_mmapRegistry.begin(), itEnd = m_mmapRegistry.end(); it != itEnd; ++it) 
            {

                delete (*it).second;
            }

            m_mmapRegistry.clear();
        }

    }

    inline bool Register (const _Type& p_Type, const _Key& r_Key)
    {
        CAutoLockInterlockedIntrinsic cSync(&m_lkSync);
        mmapKeyType::_Pairib retVal=m_mmapRegistry.insert(mmapKeyType::value_type(r_Key,p_Type));

        return retVal.second;

    }

    inline _Type UnRegister(const _Key& r_Key)
    {
        CAutoLockInterlockedIntrinsic cSync(&m_lkSync);

        mmapKeyType::iterator it=m_mmapRegistry.find(r_Key);
        if (it==m_mmapRegistry.end()) {
            return NULL;
        }
        Type pRetVal=(*it)->second;
        m_mmapRegistry.erase(it);
        return pRetVal;
    }

    inline _Type& Dispatcher(const _Key& r_Key)
    {
        CAutoLockInterlockedIntrinsic cSync(&m_lkSync);

        mmapKeyType::iterator it=m_mmapRegistry.find(r_Key);

        if (it==m_mmapRegistry.end()) {
            throw TDispatcherException(_T("Could not find key"),r_Key);
        }

        return (*it).second;
    }

};



}; // END NAMESPACE