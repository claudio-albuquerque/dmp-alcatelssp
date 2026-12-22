/****************************************************************************
|*
|* Thread Module.
|* 
|* Copyright (C) 2006  Synapse. All rights reserved.
|* 
|* This program is free software; you can redistribute it and/or
|* modify it under the terms of the GNU General Public License
|* as published by the Free Software Foundation; either version 2
|* of the License, or (at your option) any later version.
|* 
|* This program is distributed in the hope that it will be useful,
|* but WITHOUT ANY WARRANTY; without even the implied warranty of
|* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
|* GNU General Public License for more details.
|* 
|* You should have received a copy of the GNU General Public License
|* along with this program; if not, write to the Free Software
|* Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
|* 
|* 
|* Module: Thread.h
|*
|* Description:
|*
|*	Create Thread Helper.
|*
|*
|* When         Who     Pos.    What
|*
****************************************************************************/


#pragma  once

#pragma warning (push)
#pragma warning (disable:6258) //TerminateThread() warning message
#pragma warning (disable:4503)

#ifdef DEBUG
    #define TIME_TO_WAIT_FOR_THREAD_INIT_NOTIFICATION           INFINITE
    #ifdef PRINT_FILE_DETAILS_ON_COMPILATION
        #pragma message( "Time to Wait for Initialize Notification = INFINITE")
    #endif
#else
    #define TIME_TO_WAIT_FOR_THREAD_INIT_NOTIFICATION           FrameworkRunningConfig::unSERVICE_THREAD_REPLY_TIMEOUT
    #ifdef PRINT_FILE_DETAILS_ON_COMPILATION
        #pragma message( "Time to Wait for Initialize Notification = FrameworkRunningConfig::unSERVICE_THREAD_REPLY_TIMEOUT")
    #endif
#endif

#define TIME_TO_WAIT_FOR_THREAD_TO_DIE                          FrameworkRunningConfig::unTIME_TO_THREAD_DEATH
#define WM_INIT_NOTIFICATION_MESSAGE                            FrameworkService::ThreadMessages::unWM_INIT_NOTIFICATION_MESSAGE



#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
    #pragma message( "Time to Wait for Thread To Die = FrameworkRunningConfig::unTIME_TO_THREAD_DEATH")
    #pragma message( "Inialize Notification Message = FrameworkService::ThreadMessages::unWM_INIT_NOTIFICATION_MESSAGE")
#endif



/*! Direct Dependencies:
    Policy_Threads.h
    ThreadUtils.h
*/
#include "Policy_Threads.h"
#include "ThreadUtils.h"


//TraceLog Message Definition
#include "Thread.hpp.tmh" 








namespace FrameworkUtils {   namespace Threads {



    using namespace Policies::Threads;



//******************************************************************************
//CLASS     TThreadMemberBase
/*!
 \brief     Base class to bootstrap a thread function to a member
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/23/2007 16:25:56
*/
//******************************************************************************
    template <  typename    _TMemberClass,            
                class       _TPolicyInitThread,
                class       _TThreadParamsExt = void*  //Maybe specialize to avoid this void* inclusion by the default
    >
    class TThreadMemberBase 
    {
    public:

        // Define the pointer func allowed for this operations
        typedef  DWORD (_TMemberClass::* MemberFunc)(void);

        struct ThreadParam
        {
            _TMemberClass*      pThis;        
            MemberFunc          func;
            _TThreadParamsExt   ParamExt;
        };

        static DWORD CALLBACK ThreadFunc(LPVOID lp_void)
        {        
            if(lp_void == NULL) {
                return EXIT_FAILURE;
            }

            ThreadParam *psThreadFunc= (ThreadParam *) lp_void;

            _TMemberClass* pThis=psThreadFunc->pThis;        
            MemberFunc func=psThreadFunc->func;

            _TPolicyInitThread::Initialize(psThreadFunc) ;

            //DWORD dwRetVal=CALL_MEMBER_FN(pThis,func)();      
            DWORD dwRetVal= ((pThis)->*(func)) ();

            _TPolicyInitThread::Finalize();

            DestroyThreadParam(psThreadFunc);

            return dwRetVal;
        }

        static ThreadParam* CreateThreadParam(_TMemberClass* lpClassAddress,MemberFunc pf)
        {
            ThreadParam *psThreadFunc=new ThreadParam();

            if(psThreadFunc==NULL) return NULL;

            psThreadFunc->pThis=lpClassAddress;
            psThreadFunc->func=pf;

            return psThreadFunc;
        }

    private:
        static void DestroyThreadParam (ThreadParam* pThreadParam)
        {
            if (pThreadParam != NULL) delete pThreadParam;
        }

    };






//******************************************************************************
//CLASS     Thread

/*!
 \brief     
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/23/2007 16:32:00
*/
//******************************************************************************
    template <
        typename _TMemberClass
        //,class    PolicyInitThread = NoInitThread    
    >
    class Thread
    {

    private: //declare it private to hide details

        struct ThreadParamsExt
        {
            HANDLE hNotificationHandle;
        };

        
        struct ThreadInitializationPolicy;
        
        struct ThreadBase: public TThreadMemberBase<_TMemberClass,ThreadInitializationPolicy,ThreadParamsExt>
        {};

        struct ThreadInitializationPolicy
        {
        public:
            static void Initialize(typename ThreadBase::ThreadParam *psThreadFunc)
            {
                InitializeThreadMsgQueue();

                //SetEvent will cause also Mem delete
                SetEvent(psThreadFunc->ParamExt.hNotificationHandle);   

                //PolicyInitThread::Initialize();
            }

            static void Finalize()
            {
                //PolicyInitThread::Finalize();
            }
        };

        
    

    public:

        //******************************************************************************    
        //FUNCTION  Create
        /*!
         \brief     Create a Thread
         
         \param     lpClassAddress - Pointer to the this pointer of the class
         \param     pfMemberMethod - Pointer the member method
         \param     lpThreadId     - Retur Thread Id
         \param     lstrName       - Pointer to the name of the thread, set to NULL                  
         
         \return    HANDLE to thread 
         
         \note      Rest of Parameters equal to CreateThread
         
         \author    claudio.albuquerque
         \date      03/23/2007 16:38:36
        */
        //******************************************************************************
        static HANDLE Create(   IN _TMemberClass* lpClassAddress,
                                IN typename ThreadBase::MemberFunc pfMemberMethod,
                                OUT LPDWORD lpThreadId, 
                                IN OPTIONAL LPCTSTR lstrName=NULL)
        {
            return Create(NULL,0,lpClassAddress,pfMemberMethod,0,lpThreadId,lstrName);
        }


        //******************************************************************************
        //FUNCTION  Create
        /*!
         \brief     Create a Thread
                  
         \param     lpClassAddress - Pointer to the this pointer of the class
         \param     pfMemberMethod - Pointer the member method
         \param     lstrName       - Pointer to the name of the thread, set to NULL
         
         \return    HANDLE to thread
         
         \note      Rest of Parameters equal to CreateThread
         
         \author    claudio.albuquerque
         \date      03/23/2007 16:38:06
        */
        //******************************************************************************
        static HANDLE Create(   IN LPSECURITY_ATTRIBUTES lpThreadAttributes,
                                IN SIZE_T dwStackSize,
                                IN _TMemberClass* lpClassAddress,
                                IN typename ThreadBase::MemberFunc pfMemberMethod,
                                IN DWORD dwCreationFlags,
                                OUT LPDWORD lpThreadId, 
                                IN OPTIONAL LPCTSTR lstrName=NULL)
        {
            HANDLE hNotificationHandle=CreateEvent(NULL,TRUE,FALSE,NULL);

            if (hNotificationHandle==NULL) {
                return NULL;
            }

            typename ThreadBase::ThreadParam *psThreadFunc = ThreadBase::CreateThreadParam(lpClassAddress,pfMemberMethod);

            if(psThreadFunc==NULL) return NULL;

            psThreadFunc->ParamExt.hNotificationHandle=hNotificationHandle;

            HANDLE hRetHandle = NULL;

            hRetHandle = CreateThread(lpThreadAttributes,dwStackSize,ThreadBase::ThreadFunc,(LPVOID) psThreadFunc,dwCreationFlags,lpThreadId); 

            psThreadFunc=NULL;

            if(hRetHandle!=NULL) { 

                HANDLE hListofEvents[]={hNotificationHandle,hRetHandle};
                Sleep(0); 
                while(true)
                {
                    //DO NOT look for new messages on purpose
                    DWORD dwRet=WaitForMultipleObjectsEx(2,hListofEvents,FALSE,TIME_TO_WAIT_FOR_THREAD_INIT_NOTIFICATION,TRUE);

                    if (dwRet==WAIT_OBJECT_0) {
                        //Thread is working fine.
                        SetThreadName(lstrName,*lpThreadId);  
                        break;
                    } else if (dwRet==WAIT_OBJECT_0 + 1) {
                        //Thread died
                        RUNTIME_ASSERT(FALSE);
                        break;                
                    } else if (dwRet==WAIT_TIMEOUT) {
                        RUNTIME_ASSERT(FALSE);
                        TerminateThread(hRetHandle,0);
                        CloseHandle(hRetHandle); 
                        break;
                    } else if(dwRet==WAIT_ABANDONED_0){
                        //Event was terminated...weird
                        RUNTIME_ASSERT(FALSE);
                        break;
                    } else if(dwRet==WAIT_IO_COMPLETION){
                        //APC call weird
                        RUNTIME_ASSERT(FALSE);
                    } 

                }

            } 

            DoTraceMessage(TracePrivate,"ThreadID=%d;ThreadName=%!WSTR!",(*lpThreadId),lstrName);
            
            CloseHandle(hNotificationHandle);

            return hRetHandle;
        }



        //******************************************************************************
        //FUNCTION  Quit
        /*!
         \brief     Sends WM_QUIT message to a thread, and waits TIME_TO_WAIT_FOR_THREAD_TO_DIE for thread termination
         
         \param     rh_thread_handle - Reference HANDLE for thread
         \param     dw_thread_id - Thread ID
         
         \return    None.
         
         \note      Handle will be closed and set to NULL
         
         \author    claudio.albuquerque
         \date      03/23/2007 16:34:57
        */
        //******************************************************************************
        static void Quit(IN OUT HANDLE& rh_thread_handle, IN const DWORD dw_thread_id, IN OPTIONAL const DWORD dw_wait_time =  TIME_TO_WAIT_FOR_THREAD_TO_DIE)
        {
            DWORD   dwWaitRet = 0;
            if (rh_thread_handle != NULL) {

                if (PostThreadMessage(dw_thread_id, WM_QUIT, 0, 0) != FALSE) {

                    dwWaitRet = WaitForSingleObject(rh_thread_handle, dw_wait_time);

                    if (dwWaitRet != WAIT_OBJECT_0 ) {
                        TerminateThread(rh_thread_handle,0);
                    }

                } else {
                    if (GetLastError()!=ERROR_INVALID_THREAD_ID) {
                        TerminateThread(rh_thread_handle,0);
                    }

                }

                CloseHandle(rh_thread_handle);
                rh_thread_handle= NULL;
            }
        }

        
    };



//******************************************************************************
//CLASS     TimerQueue

/*!
 \brief     
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/23/2007 16:46:22
*/
//******************************************************************************
    class TimerQueue
    {
    public:

        // Create the timer queue.
	      TimerQueue():
            m_hTimerQueue(CreateTimerQueue())
          {

              if (m_hTimerQueue == NULL)
              {
                  // Next Queue Timer's the timer is associated with the default timer queue.
                  return;            
              }

          }

          virtual ~TimerQueue()
          {
              // Destroy the timer queue.
              DeleteTimerQueueEx();
              DeleteTimerQueue(m_hTimerQueue);
          }


          HANDLE QueueTimer(WAITORTIMERCALLBACK Callback, PVOID& Parameter, DWORD DueTime,DWORD Period,ULONG Flags=0)
          {
              HANDLE hTimer;
              
              if (CreateTimerQueueTimer(&hTimer, m_hTimerQueue, Callback, &Parameter , DueTime, Period, Flags) == FALSE)
              {
                  return NULL;
              }

              return hTimer;
          }

          BOOL DeleteTimerQueueEx(HANDLE CompletionEvent = INVALID_HANDLE_VALUE)
          {
              return ::DeleteTimerQueueEx(m_hTimerQueue,CompletionEvent);
          }


          BOOL DeleteTimerQueueTimer(HANDLE TimerHandle,HANDLE CompletionEvent = INVALID_HANDLE_VALUE)
          {
              return ::DeleteTimerQueueTimer(m_hTimerQueue,TimerHandle,CompletionEvent);
          }

    protected:   
        HANDLE m_hTimerQueue;


    };



//******************************************************************************
//CLASS     TimerQueueBoltIn
/*!
 \brief     
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/23/2007 16:46:52
*/
//******************************************************************************
    template <typename _TMemberClass>
    class TimerQueueBoltIn: private TimerQueue,
							public _TMemberClass
    {
	private:
        struct ThreadParam: public TThreadMemberBase<_TMemberClass,NoInitThreadPolicy>
        {};

		

	public:
		TimerQueueBoltIn(): m_pThreadParam(NULL)
		{
		}
        
        template <typename T1>
        TimerQueueBoltIn(const T1& param1): 
            _TMemberClass(param1),
            m_pThreadParam(NULL)
        {
        }

        template <typename T1, typename T2>
        TimerQueueBoltIn(const T1& param1,const T2& param2): 
            _TMemberClass(param1,param2),
            m_pThreadParam(NULL)
        {
        }

        template <typename T1, typename T2, typename T3>
        TimerQueueBoltIn(const T1& param1,const T2& param2,const T3& param3): 
            _TMemberClass(param1,param2,param3),
            m_pThreadParam(NULL)
        {
        }

		/*virtual*/ ~TimerQueueBoltIn()
		{
			for (vecHANDLE::const_iterator it=m_vecTimerHandles.begin(), itEnd=m_vecTimerHandles.end();
				it!=itEnd;
				++it)
		{
				::DeleteTimerQueueTimer(m_hTimerQueue,(*it), INVALID_HANDLE_VALUE);
			}

			if (NULL != m_pThreadParam) {
				ThreadBase::DestroyThreadParam(m_pThreadParam);
			}
		}

        bool QueueTimer(	IN typename TimerQueueBoltIn::ThreadBase::MemberFunc pfMemberMethod,
                            IN DWORD DueTime, 
                            IN DWORD Period,  
                            IN ULONG Flags=0)
        {        
            HANDLE hTimer(NULL);
			
			if (NULL == m_pThreadParam) {
                m_pThreadParam  = ThreadBase::CreateThreadParam(this,pfMemberMethod);
			}
            
            if ( CreateTimerQueueTimer(&hTimer, m_hTimerQueue, WaitOrTimerCallback , m_pThreadParam, DueTime, Period, Flags) == FALSE )
            {
                return NULL;
            }
			m_vecTimerHandles.push_back(hTimer);

            return (hTimer!=FALSE);
        }

	private:
		static VOID CALLBACK WaitOrTimerCallback(PVOID lpParameter,BOOLEAN TimerOrWaitFired)
		{
			ThreadBase::ThreadFunc(lpParameter);
		}

	private:

        typename TimerQueueBoltIn::ThreadBase::ThreadParam*	    m_pThreadParam;
		vecHANDLE							                    m_vecTimerHandles;

    };


    /*
    class ThreadPooling
    {
    //    WT_SET_MAX_THREADPOOL_THREADS
    public:

    BOOL QueueUserWorkItem(LPTHREAD_START_ROUTINE Function,PVOID Context,ULONG Flags)=0;

    BOOL RegisterWaitForSingleObject(PHANDLE phNewWaitObject,HANDLE hObject,WAITORTIMERCALLBACK Callback,PVOID Context,ULONG dwMilliseconds,ULONG dwFlags) = 0;

    BOOL UnregisterWaitEx(HANDLE WaitHandle,HANDLE CompletionEvent);

    };
    */

}}; // END NAMESPACE

#pragma warning (pop)