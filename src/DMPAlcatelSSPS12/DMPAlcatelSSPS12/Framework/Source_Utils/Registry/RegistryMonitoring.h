
//******************************************************************************
// SRC-MODULE  : Framework Utils
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Registry Monitoring Pattern Implementation
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#pragma warning (push)
#pragma warning (disable : 6258 )

/*! Direct Dependencies:
    PatternsImp.h
*/

#include "Source/PatternsImp.h"

namespace FrameworkUtils { namespace Registry {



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
    class TStaticMultiMonitoringNotifier: public FrameworkPatterns::INotifierPattern
    {  
    public:

        TStaticMultiMonitoringNotifier()      
        {
            CAutoLockInterlockedIntrinsic cSync(&m_lkDestructionSync);
            m_lCounter++;
        }


        virtual ~TStaticMultiMonitoringNotifier()
        {      

            CAutoLockInterlockedIntrinsic cSync(&m_lkDestructionSync);      

            Unmonitor(true);

            m_lCounter--;
            if (m_lCounter==0) {
                PostThreadMessage(m_dwThreadID,WM_QUIT,0,0);

                if ( WAIT_TIMEOUT == WaitForSingleObject(m_hThread,10000)) {
                    TerminateThread(m_hThread,0);
                }            

                CloseHandle(m_hThread);
                m_hThread=NULL;
                m_dwThreadID=0;
            }        
        }

        void Monitor (const stringT& rstr_base_key=_T(""))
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

            //DelMonitoring((ULONG_PTR)psThreadData);
            QueueUserAPC(DelMonitoring,m_hThread,(ULONG_PTR)psThreadData);
        }


    private:
        //////////////////////////////////////////////////////////////////////////
        //
        // Thread Callback for the notify change of key values
        //   
        static DWORD CALLBACK WaitCallbackHandler(PVOID )
        {        
            while (true) {

                vecHANDLE vecLocalHandles(m_vecEventHandles);
                DWORD dwSize= (DWORD) m_vecEventHandles.size();
                HANDLE	*pHandle = dwSize == 0 ? NULL : &vecLocalHandles[0];
                DWORD dwRet=MsgWaitForMultipleObjectsEx(dwSize,pHandle,INFINITE,QS_ALLPOSTMESSAGE,MWMO_INPUTAVAILABLE|MWMO_ALERTABLE);

                if (dwRet>=WAIT_OBJECT_0 && dwRet<WAIT_OBJECT_0+dwSize) 
                {
                    EventFire(dwRet-WAIT_OBJECT_0);

                    continue;
                }


                if (dwRet>=WAIT_ABANDONED_0 && dwRet<WAIT_ABANDONED_0+dwSize) 
                {
                    //DWORD dwRetVal = GetLastError();
                    //TODO: Add coment!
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

                if (dwRet == WAIT_FAILED) 
                {
                    //DWORD dwRetVal = GetLastError();
                    //TODO: Add coment!
                    continue;
                }

                if (dwRet==WAIT_IO_COMPLETION) {
                    continue;
                }


            }

            return 0;
        }


        static void CALLBACK AddMonitoring(ULONG_PTR dwParam)
        {
            if (dwParam==NULL) {
                RUNTIME_ASSERT(FALSE);
                return;
            }

            SAddThreadData* psParamData=reinterpret_cast<SAddThreadData*> (dwParam);
            if (psParamData==NULL) {
                RUNTIME_ASSERT(FALSE);
                return;
            }

            HANDLE hEvent;

            {
                CAutoLockInterlockedIntrinsic cSync(&m_lkAddSync);

                mapStringT2HANDLE::iterator it =  m_mapMonitoringList.find(psParamData->strData);

                if (it != m_mapMonitoringList.end() ) {
                    m_mmapMonitoringEventList.insert(mmapHANDLE2LPVOID::value_type( (*it).second,psParamData->pThis));

                    delete psParamData;
                    return;
                }

                hEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
                if (hEvent==NULL) {
                    RUNTIME_ASSERT(FALSE);
                    delete psParamData;
                    return;
                }

                m_mmapMonitoringEventList.insert(mmapHANDLE2LPVOID::value_type(hEvent,psParamData->pThis));

                m_mapMonitoringList.insert(mapStringT2HANDLE::value_type(psParamData->strData,hEvent));

                m_vecEventHandles.push_back(hEvent);

            }       

            _TMonitor::RegisterMonitoring(hEvent,psParamData->strData);

            delete psParamData;

        }

        static void CALLBACK DelMonitoring(ULONG_PTR dwParam)
        {
            SDelThreadData* psParamData=reinterpret_cast<SDelThreadData*> (dwParam);
            if (psParamData==NULL) {
                RUNTIME_ASSERT(FALSE);
                return;
            }

            CAutoLockInterlockedIntrinsic cSync(&m_lkAddSync);


            vecHANDLE vecHandle;

            try {
                for (mmapHANDLE2LPVOID::iterator itEvent=m_mmapMonitoringEventList.begin(), itEventEnd = m_mmapMonitoringEventList.end() ; itEvent != itEventEnd ; )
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

                for (vecHANDLE::iterator itHandle=vecHandle.begin() , itHandleEnd = vecHandle.end(); itHandle != itHandleEnd; ++itHandle )
                {

                    if (m_mmapMonitoringEventList.find(*itHandle)!=m_mmapMonitoringEventList.end()) {
                        continue;
                    }

                    for (mapStringT2HANDLE::iterator itCString = m_mapMonitoringList.begin(), itCStringEnd = m_mapMonitoringList.end(); itCString != itCStringEnd ; ++itCString)
                    {
                        if ((*itCString).second == (*itHandle) ) {
                            _TMonitor::UnregisterMonitoring( (*itHandle) , (*itCString).first );
                            m_mapMonitoringList.erase(itCString);                    
                            break;
                        }
                    }

                    m_vecEventHandles.erase( std::find(m_vecEventHandles.begin(),m_vecEventHandles.end(),*itHandle) );

                    CloseHandle(*itHandle);
                }

            }catch(...)
            {   
                //During a process shutdown can cause an exception
                //Trap-It 
            }
            delete psParamData;
        }


        static void CALLBACK EventFire(DWORD dwParam)
        {
            vector<TStaticMultiMonitoringNotifier*> vecPThis;
            HANDLE  hEvent;
            stringT strData;

            {   
                CAutoLockInterlockedIntrinsic cSync (&m_lkAddSync);

                __if_exists(_TMonitor::ReRegisterMonitoring) 
                {
                    hEvent=m_vecEventHandles[dwParam];
                    for (mapStringT2HANDLE::iterator it = m_mapMonitoringList.begin(), itEnd = m_mapMonitoringList.end() ; it != itEnd; ++it)
                    {
                        if ((*it).second==hEvent) {
                            strData = (*it).first;
                            break;
                        }
                    }
                }       
                mmapHANDLE2LPVOID::iterator itBegin= m_mmapMonitoringEventList.lower_bound(m_vecEventHandles[dwParam]);
                mmapHANDLE2LPVOID::iterator itEnd= m_mmapMonitoringEventList.upper_bound(m_vecEventHandles[dwParam]);

                for (;itBegin!=itEnd;itBegin++) {
                    vecPThis.push_back((TStaticMultiMonitoringNotifier*)(*itBegin).second);
                }


            }

            if(vecPThis.size()==0) {
                RUNTIME_ASSERT(FALSE);
                //NOTE: Pensar como tratar isto (remover fechar o evento...)
                return;
            }

            for (vector<TStaticMultiMonitoringNotifier*>::iterator it = vecPThis.begin(), itEnd = vecPThis.end(); it != itEnd; ++it)
            {

                (*it)->NotifyRegistration();
            }

            __if_exists(_TMonitor::ReRegisterMonitoring) {
                _TMonitor::ReRegisterMonitoring(hEvent,strData);
            }
        }


    private:
        struct      SAddThreadData 
        {
            TStaticMultiMonitoringNotifier*     pThis;
            stringT                             strData;
        };

        struct      SDelThreadData 
        {
            TStaticMultiMonitoringNotifier*     pThis;
            bool                                bAll;
        };


        static      mmapHANDLE2LPVOID					m_mmapMonitoringEventList;
        static      vecHANDLE							m_vecEventHandles;    
        static      mapStringT2HANDLE					m_mapMonitoringList;

        static      HANDLE                              m_hThread;
        static      DWORD                               m_dwThreadID;
        static      LONG                                m_lCounter;

        static      CInterlockedIntrinsic               m_lkAddSync;
        static      CInterlockedIntrinsic               m_lkDestructionSync;
    };
    //////////////////////////////////////////////////////////////////////////
    //
    // Static Initializations Begins
    //
    template <class _TMonitor> DWORD                        TStaticMultiMonitoringNotifier<_TMonitor>::m_dwThreadID(0);
    template <class _TMonitor> HANDLE                       TStaticMultiMonitoringNotifier<_TMonitor>::m_hThread(NULL);
    template <class _TMonitor> LONG                         TStaticMultiMonitoringNotifier<_TMonitor>::m_lCounter(0);

    template <class _TMonitor> CInterlockedIntrinsic        TStaticMultiMonitoringNotifier<_TMonitor>::m_lkAddSync;
    template <class _TMonitor> CInterlockedIntrinsic        TStaticMultiMonitoringNotifier<_TMonitor>::m_lkDestructionSync;

    template <class _TMonitor> mapStringT2HANDLE	        TStaticMultiMonitoringNotifier<_TMonitor>::m_mapMonitoringList;
    template <class _TMonitor> vecHANDLE                    TStaticMultiMonitoringNotifier<_TMonitor>::m_vecEventHandles;
    template <class _TMonitor> mmapHANDLE2LPVOID	        TStaticMultiMonitoringNotifier<_TMonitor>::m_mmapMonitoringEventList;

    //Static Initializations Ends
    //
    //////////////////////////////////////////////////////////////////////////








    template <  class _TRegConfig,
                DWORD dwNOTIFY_TYPE=REG_NOTIFY_CHANGE_LAST_SET>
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
        static DWORD RegisterMonitoring(HANDLE hEvent,const stringT& rstr_base_key=_T(""))
        {

            stringT strMonRegKey;

            if (_tcslen(_TRegConfig::GetBaseRegistryKey())!=0)
            {            
                if (false == rstr_base_key.empty()) {

                    strMonRegKey = _TRegConfig::GetBaseRegistryKey();
                    strMonRegKey += _T("\\");
                    strMonRegKey += rstr_base_key;

                    //strMonRegKey.Format(_T("%s\\%s"),_TRegConfig::GetBaseRegistryKey(),rstr_base_key);
                } else {
                    strMonRegKey = _TRegConfig::GetBaseRegistryKey();
                }
            }
            else {
                if (false == rstr_base_key.empty()) {

                    strMonRegKey = rstr_base_key;
                } else {

                    RUNTIME_ASSERT(FALSE);                
                    return INFINITE;
                }   
            }

            CRegKey cRegBaseKey;
            if (cRegBaseKey.Open(_TRegConfig::GetBaseKey(),strMonRegKey.c_str(),KEY_READ|KEY_NOTIFY)!=ERROR_SUCCESS) {
                return INFINITE;
            }

            DWORD dwRetVal=RegNotifyChangeKeyValue(cRegBaseKey.Detach(),TRUE,dwNOTIFY_TYPE,hEvent,TRUE);
            if (dwRetVal!=ERROR_SUCCESS) {
                return dwRetVal;
            }

            return ERROR_SUCCESS;
        }

        static DWORD UnregisterMonitoring(HANDLE /*hEvent*/ ,const stringT& /*rstr_base_key=_T("") */ )
        {
            return ERROR_SUCCESS;
        }


        static DWORD ReRegisterMonitoring(HANDLE hEvent,const stringT& rstr_base_key=_T(""))
        {
            return RegisterMonitoring(hEvent,rstr_base_key);
        }



    };

}};

#pragma warning (pop)