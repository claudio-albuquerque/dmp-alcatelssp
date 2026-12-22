#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif


#if _WIN32_WINNT < 0x0500
    #pragma hdrstop ("Please #define _WIN32_WINNT >= 0x0500")
#endif

#include <map>
#include <vector>
#include <typeinfo>

#include "TException.h"
#include "SyncUtils.h"
#include "Thread.h"

using namespace FrameworkUtils::Synchronization;
using namespace FrameworkUtils::Exceptions;
using namespace FrameworkUtils::Threads;

namespace Patterns
{


using namespace std;
//////////////////////////////////////////////////////////////////////////
//
// Singleton Pattern
//
// ::TBaseClass - Base class for this template that pattern should be implemented for
//
// Implements:
//	- GetInstance();
//	- DestroyInstance()
//
//////////////////////////////////////////////////////////////////////////
template <class TBaseClass>
class SingletonPattern: public TBaseClass
{
public:

	static TBaseClass* m_pThis;

private:
	SingletonPattern()
	{
	}

    SingletonPattern(const SingletonPattern&)
    {
    }

    virtual ~SingletonPattern()
    {
    }

public:
	static TBaseClass& GetInstance()
	{
		if (m_pThis==NULL) {
			m_pThis=new TBaseClass();
		}

		return *m_pThis;
	}

	static void DestroyInstance()
	{
		if (m_pThis!=NULL) {
			delete m_pThis;
		}

	}

};

template <class TBaseClass> TBaseClass* SingletonPattern<TBaseClass>::m_pThis=NULL;

//////////////////////////////////////////////////////////////////////////
//
// TDoubleAggregator
//
// Aggregates two classes into a single class via public derivation
//
//////////////////////////////////////////////////////////////////////////
template <class T,class Y>
class TDoubleAggregator: public T, public Y
{
public:
    TDoubleAggregator()
    {
    }
};


//////////////////////////////////////////////////////////////////////////
//
// TTripleAggregator
//
// Aggregates three classes into a single class via public derivation
//
//////////////////////////////////////////////////////////////////////////
template <class T,class Y, class K>
class TTripleAggregator: public T, public Y, public K
{
public:
    TTripleAggregator()
    {
    }
};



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

template <class _TNotifier=INotifierPattern,DWORD dwMAX_FAILURES=6>
class TAsyncNotifier: public _TNotifier
{
private:
	typedef std::map<DWORD,DWORD>	mapDWORD2DWORD;

	mapDWORD2DWORD		m_mapID_Message;
	mapDWORD2DWORD		m_mapID_NotificationFailures;

    //CRITICAL_SECTION        m_csAsync; 
    CCriticalSectionAutoInit    m_csAsync;
public:

  

    TAsyncNotifier()
    {
        //InitializeCriticalSectionAndSpinCount(&m_csAsync,5000);
    }

    virtual ~TAsyncNotifier()
    {
        //DeleteCriticalSection(&m_csAsync);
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
		for (mapDWORD2DWORD::iterator it=m_mapID_Message.begin();it!=m_mapID_Message.end();it++)
		{
			if (PostThreadMessage((*it).first,(*it).second,0,0)==FALSE) {
				ATLTRACE(_T("PostThreadMessage failed"));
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
		for (mapDWORD2DWORD::iterator it=m_mapID_NotificationFailures.begin();it!=m_mapID_NotificationFailures.end();)
		{
			if ((*it).second>=dwMAX_FAILURES) {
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
// Registry Configurator
//
// Implements:
//	- GetBaseRegistryKey()
//	- GetBaseKey()
//
//////////////////////////////////////////////////////////////////////////
template <TCHAR const* tch_base_reg_key, HKEY h_basekey=HKEY_LOCAL_MACHINE>
class TRegistryConfigurator
{
private:
	TRegistryConfigurator()
	{
	}

public:
	static const TCHAR* GetBaseRegistryKey()  
	{
		return tch_base_reg_key;
	}

	static HKEY GetBaseKey()
	{
		return h_basekey;
	}
};

//////////////////////////////////////////////////////////////////////////
//
// Registry Modifier 
//
// _TMonitor - Monitor Archetype must implement RegisterMonitoring,ReRegisterMonitoring and UnRegisterMonitoring
//  
//  Derive class must implement INotifyRegistration interface
//  (can be used directly with a class TAsyncNotifier)
//
//////////////////////////////////////////////////////////////////////////

template <class _TMonitor>
class TStaticMultiMonitoringNotifier: public INotifierPattern
{
public:   

    typedef     multimap<HANDLE,LPVOID>                 mmapHANDLE_PTHIS;
    typedef     map<CString,HANDLE>                     mapCString_HANDLE;
    typedef     vector<HANDLE>                          vecHANDLE;

private:
    struct      SAddThreadData {
        TStaticMultiMonitoringNotifier* pThis;
        CString strData;
    };

    struct      SDelThreadData {
        TStaticMultiMonitoringNotifier* pThis;
        bool bAll;
    };
    
    
    static      mmapHANDLE_PTHIS    m_mmapMonitoringEventList;
    static      vecHANDLE           m_vecEventHandles;    
    static      mapCString_HANDLE   m_mapMonitoringList;

    static      HANDLE              m_hThread;
    static      DWORD               m_dwThreadID;
    static      LONG                m_lCounter;
    
    static      CInterlockedIntrinsicLock::LOCK               m_lkAddSync;
    static      CInterlockedIntrinsicLock::LOCK               m_lkDestructionSync;
   
public:


    TStaticMultiMonitoringNotifier()      
    {
        CAutoLockInterlockedIntrinsic cSync(&m_lkDestructionSync);
        m_lCounter++;
    }

    ~TStaticMultiMonitoringNotifier()
    {      
        
        CAutoLockInterlockedIntrinsic cSync(&m_lkDestructionSync);

        //Unmonitor(true);

        m_lCounter--;
        if (m_lCounter==0) {
            if (PostThreadMessage(m_dwThreadID,WM_QUIT,0,0)==FALSE) {
                //TerminateThread(m_hThread,0);
            }            
            
            CloseHandle(m_hThread);
            m_hThread=NULL;
            m_dwThreadID=0;
        }        
    }

    void Monitor (const CString& rstr_base_key=_T(""))
    {
        if (m_hThread==NULL)
        {
            //Using CreateThread instead of Thread::ThreadCreate because it's necessary to 
            //be running on a static function            
            m_hThread=CreateThread(NULL,0,WaitCallbackHandler,NULL,0,&m_dwThreadID);
        }


        SAddThreadData* psThreadData = new SAddThreadData();

        psThreadData->pThis   = this;
        psThreadData->strData = rstr_base_key;

        QueueUserAPC(AddMonitoring,m_hThread,(ULONG_PTR)psThreadData);     

    }

    
    void Unmonitor(bool bAll=false)
    {
        SDelThreadData* psThreadData = new SDelThreadData();

        psThreadData->pThis = this;
        psThreadData->bAll  = bAll;

        QueueUserAPC(DelMonitoring,m_hThread,(ULONG_PTR)psThreadData);
    }
   

private:
    //////////////////////////////////////////////////////////////////////////
    //
    // Thread Callback for the notify change of key values
    //   
    static DWORD CALLBACK WaitCallbackHandler(PVOID lpParameter)
    {        
        while (true) {
        
            DWORD dwSize= (DWORD) m_vecEventHandles.size();
            DWORD dwRet=MsgWaitForMultipleObjectsEx(dwSize,&m_vecEventHandles[0],INFINITE,QS_ALLPOSTMESSAGE,MWMO_INPUTAVAILABLE|MWMO_ALERTABLE);

            if (dwRet>=WAIT_OBJECT_0 && dwRet<WAIT_OBJECT_0+dwSize) 
            {
                EventFire(dwRet-WAIT_OBJECT_0);
                
                continue;
            }

            if (dwRet==WAIT_OBJECT_0+dwSize) {
                MSG msg;
                GetMessage(&msg,NULL,0,0);

                if (msg.message==WM_QUIT) {
                    break;
                }
                
                continue;
            }

            if (dwRet==WAIT_IO_COMPLETION) {
                dwSize=(DWORD) m_vecEventHandles.size();
                continue;
            }
            
        }

        return 0;
    }

    
    static void CALLBACK AddMonitoring(ULONG_PTR dwParam)
    {
        if (dwParam==NULL) {
            ASSERT(FALSE);
            return;
        }

        SAddThreadData* psParamData=reinterpret_cast<SAddThreadData*> (dwParam);
        if (psParamData==NULL) {
            ASSERT(FALSE);
            return;
        }

        HANDLE hEvent;

        {
            CAutoLockInterlockedIntrinsic cSync(&m_lkAddSync);

            mapCString_HANDLE::iterator it =  m_mapMonitoringList.find(psParamData->strData);

            if (it != m_mapMonitoringList.end() ) {
                m_mmapMonitoringEventList.insert(mmapHANDLE_PTHIS::value_type( (*it).second,psParamData->pThis));

                delete psParamData;
                return;
            }

            hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
            if (hEvent==NULL) {
                ASSERT(FALSE);
                delete psParamData;
                return;
            }

            m_mmapMonitoringEventList.insert(mmapHANDLE_PTHIS::value_type(hEvent,psParamData->pThis));

            m_mapMonitoringList.insert(mapCString_HANDLE::value_type(psParamData->strData,hEvent));

            m_vecEventHandles.push_back(hEvent);

        }       

        _TMonitor::RegisterMonitoring(hEvent,psParamData->strData);

        delete psParamData;

    }

    static void CALLBACK DelMonitoring(ULONG_PTR dwParam)
    {
        SDelThreadData* psParamData=reinterpret_cast<SDelThreadData*> (dwParam);
        if (psParamData==NULL) {
            ASSERT(FALSE);
            return;
        }
        
        CAutoLockInterlockedIntrinsic cSync(&m_lkAddSync);


        vecHANDLE vecHandle;

        try {
        for (mmapHANDLE_PTHIS::iterator itEvent=m_mmapMonitoringEventList.begin();itEvent!=m_mmapMonitoringEventList.end();)
        {
            if ((*itEvent).second == psParamData->pThis) {
              
                vecHandle.push_back((*itEvent).first);
                itEvent=m_mmapMonitoringEventList.erase(itEvent);
  
                if (psParamData->bAll==true)  {
                    continue;
                } else {
                    break;
                }
            }

            itEvent++;
        }

        for (vecHANDLE::iterator itHandle=vecHandle.begin(); itHandle!=vecHandle.end();itHandle++)
        {
            
            if (m_mmapMonitoringEventList.find(*itHandle)!=m_mmapMonitoringEventList.end()) {
                continue;
            }

            for (mapCString_HANDLE::iterator itCString=m_mapMonitoringList.begin();itCString!=m_mapMonitoringList.end();itCString++)
            {
                if ((*itCString).second == (*itHandle) ) {
                    _TMonitor::UnregisterMonitoring(*itHandle,(*itCString).first );
                    m_mapMonitoringList.erase(itCString);                    
                    break;
                }
            }

            CloseHandle(*itHandle);
        }

        delete psParamData;

        }catch(...)
        {   
            //During a process shutdown can cause an exception
            //Trap-It 
        }
    }


    static void CALLBACK EventFire(DWORD dwParam)
    {
        vector<TStaticMultiMonitoringNotifier*> vecPThis;
        HANDLE  hEvent;
        CString strData;

        {   
            CAutoLockInterlockedIntrinsic cSync (&m_lkAddSync);

            __if_exists(_TMonitor::ReRegisterMonitoring) 
            {
                hEvent=m_vecEventHandles[dwParam];
                for (mapCString_HANDLE::iterator it=m_mapMonitoringList.begin();it!=m_mapMonitoringList.end();it++)
                {
                    if ((*it).second==hEvent) {
                        strData=(*it).first;
                        break;
                    }
                }
            }       
            mmapHANDLE_PTHIS::iterator itBegin= m_mmapMonitoringEventList.lower_bound(m_vecEventHandles[dwParam]);
            mmapHANDLE_PTHIS::iterator itEnd= m_mmapMonitoringEventList.upper_bound(m_vecEventHandles[dwParam]);

            for (;itBegin!=itEnd;itBegin++) {
                vecPThis.push_back((TStaticMultiMonitoringNotifier*)(*itBegin).second);
            }


        }
        
        if(vecPThis.size()==0) {
            ASSERT(FALSE);
            //NOTE: Pensar como tratar isto (remover fechar o evento...)
            return;
        }

        for (vector<TStaticMultiMonitoringNotifier*>::iterator it=vecPThis.begin(); it!=vecPThis.end(); it++)
        {
            
            (*it)->NotifyRegistration();
        }

        __if_exists(_TMonitor::ReRegisterMonitoring) {
            _TMonitor::ReRegisterMonitoring(hEvent,strData);
        }
    }

};

//Static Initializations Begins
template <class _TMonitor> DWORD                TStaticMultiMonitoringNotifier<_TMonitor>::m_dwThreadID(0);
template <class _TMonitor> HANDLE               TStaticMultiMonitoringNotifier<_TMonitor>::m_hThread(NULL);
template <class _TMonitor> LONG                 TStaticMultiMonitoringNotifier<_TMonitor>::m_lCounter(0);

template <class _TMonitor> CInterlockedIntrinsicLock::LOCK      TStaticMultiMonitoringNotifier<_TMonitor>::m_lkAddSync(CInterlockedIntrinsicLock::LOCK_IS_FREE);
template <class _TMonitor> CInterlockedIntrinsicLock::LOCK      TStaticMultiMonitoringNotifier<_TMonitor>::m_lkDestructionSync(CInterlockedIntrinsicLock::LOCK_IS_FREE);

template <class _TMonitor> TStaticMultiMonitoringNotifier<class Y>::mapCString_HANDLE     TStaticMultiMonitoringNotifier<_TMonitor>::m_mapMonitoringList;
template <class _TMonitor> TStaticMultiMonitoringNotifier<class Y>::vecHANDLE                TStaticMultiMonitoringNotifier<_TMonitor>::m_vecEventHandles;
template <class _TMonitor> TStaticMultiMonitoringNotifier<class Y>::mmapHANDLE_PTHIS         TStaticMultiMonitoringNotifier<_TMonitor>::m_mmapMonitoringEventList;

//Static Initializations Ends

//////////////////////////////////////////////////////////////////////////
template <class _TRegConfig,DWORD dwNOTIFY_TYPE=REG_NOTIFY_CHANGE_LAST_SET>
class TRegistryMonitoring
{
public:
    //////////////////////////////////////////////////////////////////////////
    //
    // Start Monitoring or Continue Monitoring the registry key for changes
    // 
    // Returns:
    // :: ERROR_SUCCESS in case of success
    // :: RegNotifyChangeKeyValue Error values or GetLastError values 
    //
    // Remarks: If the thread that called MonitorKeyChanges exits, the event is signaled.
    //
    static DWORD RegisterMonitoring(HANDLE hEvent,const CString& rstr_base_key=_T(""))
    {

        CString strMonRegKey;

        if (_tcslen(_TRegConfig::GetBaseRegistryKey())!=0)
        {            
            if (rstr_base_key.IsEmpty()==false) {
                strMonRegKey.Format(_T("%s\\%s"),_TRegConfig::GetBaseRegistryKey(),rstr_base_key);
            } else {
                strMonRegKey=_TRegConfig::GetBaseRegistryKey();
            }
        }
        else {
            if (rstr_base_key.IsEmpty()==false) {
                strMonRegKey=rstr_base_key;
            } else {
                ASSERT(FALSE);                
                return -1;
            }   
        }

        CRegKey cRegBaseKey;
        if (cRegBaseKey.Open(_TRegConfig::GetBaseKey(),strMonRegKey,KEY_READ|KEY_NOTIFY)!=ERROR_SUCCESS) {
            return ((DWORD)-1);
        }

        DWORD dwRetVal=RegNotifyChangeKeyValue(cRegBaseKey.Detach(),TRUE,dwNOTIFY_TYPE,hEvent,TRUE);
        if (dwRetVal!=ERROR_SUCCESS) {
            return dwRetVal;
        }

        return ERROR_SUCCESS;
    }

    static DWORD UnregisterMonitoring(HANDLE hEvent,const CString& rstr_base_key=_T(""))
    {
        return ERROR_SUCCESS;
    }


    static DWORD ReRegisterMonitoring(HANDLE hEvent,const CString& rstr_base_key=_T(""))
    {
        return RegisterMonitoring(hEvent,rstr_base_key);
    }



};




//////////////////////////////////////////////////////////////////////////
//
//  TException Class
//
template <typename _Type,typename _Key,bool bDeleteAllOnDestructor=true>//, class DispatchModel,class RegistryPolicy>
class TDispatcher
{

private:
    typedef std::map<_Key,_Type>	            mmapKeyType;
    
    mmapKeyType                                 m_mmapRegistry;
    CInterlockedIntrinsicLock::LOCK             m_lkSync;
public:

    typedef  FrameworkUtils::Exceptions::TException<CString,_Key>            TDispatcherException;

    TDispatcher():
      m_lkSync(CInterlockedIntrinsicLock::LOCK_IS_FREE)
    {

    }

    virtual ~TDispatcher()
    {
        if (bDeleteAllOnDestructor==true) {

            for (mmapKeyType::iterator it=m_mmapRegistry.begin(); it!=m_mmapRegistry.end(); it++) 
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





////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////
#pragma deprecated(TRegModifyNotifier)

/*
template <class _TNotifier, class _TRegConfig, DWORD dwNOTIFY_TYPE=REG_NOTIFY_CHANGE_LAST_SET>
class TRegModifyNotifier//: public INotification
{
private:
    HANDLE				m_hRegWait;
    HANDLE				m_hEvent;
    _TNotifier*         m_pDThis;
    CRegKey				m_cRegBaseKey;
    CString             m_strMonRegKey;

    static      int     m_count[20];
    static      _TNotifier* m_pStatic;      
public:


    TRegModifyNotifier():
        m_hEvent(NULL),
          m_hRegWait(NULL),
          m_pDThis(NULL)
      {
          m_hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
          if (m_hEvent==NULL) {
              ASSERT(FALSE);
              //throw (DWORD (-1));
          }


      }

      virtual  ~TRegModifyNotifier()
      {
          if (m_hRegWait!=NULL)	{
              UnregisterWait(m_hRegWait);
          }
          if (m_hEvent!=NULL) {
              CloseHandle(m_hEvent);
          }
      }


      //////////////////////////////////////////////////////////////////////////
      //
      // Start Monitoring or Continue Monitoring the registry key for changes
      // 
      // Returns:
      // :: ERROR_SUCCESS in case of success
      // :: RegNotifyChangeKeyValue Error values or GetLastError values 
      //
      // Remarks: If the thread that called MonitorKeyChanges exits, the event is signaled.
      //
      DWORD MonitorKeyChanges(const CString& rstr_base_key=_T(""))
      {

          if (_tcslen(_TRegConfig::GetBaseRegistryKey())!=0)
          {            
              if (rstr_base_key.IsEmpty()==false) {
                  m_strMonRegKey.Format(_T("%s\\%s"),_TRegConfig::GetBaseRegistryKey(),rstr_base_key);
              } else {
                  m_strMonRegKey=_TRegConfig::GetBaseRegistryKey();
              }
          }
          else {
              if (rstr_base_key.IsEmpty()==false) {
                  m_strMonRegKey=rstr_base_key;
              } else {
                  ASSERT(FALSE);                
                  return -1;
              }   
          }

          if (m_cRegBaseKey.Open(_TRegConfig::GetBaseKey(),m_strMonRegKey,KEY_READ|KEY_NOTIFY)!=ERROR_SUCCESS) {
              return ((DWORD)-1);
          }

          DWORD dwRetVal=RegNotifyChangeKeyValue(m_cRegBaseKey.Detach(),TRUE,dwNOTIFY_TYPE,m_hEvent,TRUE);
          if (dwRetVal!=ERROR_SUCCESS) {
              return dwRetVal;
          }

          if (m_hRegWait!=NULL)	{
              UnregisterWait(m_hRegWait);
          }
          if (RegisterWaitForSingleObject(&m_hRegWait,m_hEvent,WaitCallbackHandler,this,INFINITE,WT_EXECUTEDEFAULT )==FALSE) {
              return GetLastError();
          }

          m_pDThis=dynamic_cast<_TNotifier*>(this);
          if (m_pDThis==NULL) {
              ASSERT(FALSE);
              throw std::bad_cast();
          }

          return ERROR_SUCCESS;
      }

      //////////////////////////////////////////////////////////////////////////
      //
      // Callback for the notify change of key values
      //



protected:

    const CString GetMonitoringRegKey() const
    {
        return m_strMonRegKey;
    }
private:
    //////////////////////////////////////////////////////////////////////////
    //
    // Thread Callback for the notify change of key values
    //
    void RegModifyNotification()
    {

        //if (m_pDThis!=NULL)
        m_pDThis->NotifyRegistration();

        //RegNotifyChangeKeyValue(m_cRegBaseKey,TRUE,dwNOTIFY_TYPE,m_hEvent,TRUE);


    }
    static void CALLBACK WaitCallbackHandler(PVOID lpParameter,BOOLEAN TimerOrWaitFired )
    {

        TRegModifyNotifier* pThis=(TRegModifyNotifier*) lpParameter;

        pThis->RegModifyNotification();

        return;
    }

};
*/


}; // END NAMESPACE