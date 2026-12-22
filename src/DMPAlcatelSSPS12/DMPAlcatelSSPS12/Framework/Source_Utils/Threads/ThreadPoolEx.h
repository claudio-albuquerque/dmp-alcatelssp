//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Implements a thread pool
//
// CREATED ON  : 03/08/2007 18:11:28
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
        <atlutil.h>
*/

#include <atlutil.h>

//TraceLog Message Definition
//#include "ThreadPoolEx.h.tmh" 

//
//
// Extension to ATL::CThreadPool 
//      - Added suport to "attach" for a file opened for overlapped I/O completion.
//      - Added managing the OVERLAPPED structure through a Memory Pool
//
// This class is a simple IO completion port based thread pool
//	Worker:
//		is a class that is responsible for handling requests
//		queued on the thread pool.
//		It must have a typedef for RequestType, where request type
//		is the datatype to be queued on the pool
//		RequestType must be castable to (DWORD)
//		The value -1 is reserved for shutdown
//		of the pool
//		Worker must also have a void Execute(RequestType request, void *pvParam, OVERLAPPED *pOverlapped) function
//	ThreadTraits:
//		is a class that implements a static CreateThread function
//		This allows for overriding how the threads are created


namespace FrameworkUtils {  namespace Threads { namespace Pool {


// IThreadPoolConfigEx
__interface __declspec(uuid("73F739E6-E996-4f56-9429-83BC3DFFEE78")) 
IThreadPoolConfigEx : public IUnknown
{
    STDMETHOD(SetQueuedCompletionTimeout)(DWORD dwMaxWait);
    STDMETHOD(GetQueuedCompletionTimeout)(DWORD *pdwMaxWait);    
};

//////////////////////////////////////////////////////////////////////////
// IThreadPoolControl
// Used to allow the a polimorphic use of the worker thread pool class template. 
template <typename RequestType>
class IThreadPoolControl : public IThreadPoolConfig 
{
public:
    virtual HRESULT Initialize(void *pvWorkerParam=NULL, int nNumThreads=0, DWORD dwStackSize=0, HANDLE hCompletion=INVALID_HANDLE_VALUE) throw()=0;
    virtual void Shutdown(DWORD dwMaxWait=0) throw()=0;
    virtual HANDLE GetQueueHandle() throw()=0;
    virtual int GetNumThreads() throw()=0;  
    virtual BOOL QueueRequest(RequestType requestWorker,DWORD dwData=0) throw()=0;
    virtual bool AttachCompletionHandle(HANDLE hCompletion) throw() =0;


};




template <  class _TWorker , 
            class _TThreadTraits=DefaultThreadTraits
>
class CThreadPoolEx: public IThreadPoolControl<typename _TWorker::RequestType>,
                     public IThreadPoolConfigEx
{
    //Already defined for the CThreadPool class
    //#define ATLS_POOL_SHUTDOWN ((OVERLAPPED*) ((__int64) -1))
public:
    struct OVERLAPPEDEX: public OVERLAPPED
    {
        typename _TWorker::RequestType                    requestWorker;        
    };



protected:

    CSimpleMap<DWORD, HANDLE> m_threadMap;

    typedef vector<OVERLAPPEDEX*>       vecPOVERLAPPEDEX;
    
    vecPOVERLAPPEDEX                    m_allOverlappedStructs;
    vecPOVERLAPPEDEX                    m_freeOverlappedStruct;

    DWORD                               m_dwThreadEventId;

    CCriticalSectionAutoInit            m_critSec;
    DWORD                               m_dwStackSize;
    DWORD                               m_dwMaxWait;
    DWORD                               m_dwQueuedCompletionTimeout;

    void                                *m_pvWorkerParam;
    LONG                                m_bShutdown;

    HANDLE                              m_hThreadEvent;
    HANDLE                              m_hRequestQueue;

public:

    CThreadPoolEx() throw() :
          m_hRequestQueue(NULL),
          m_pvWorkerParam(NULL),
          m_dwMaxWait(ATLS_DEFAULT_THREADPOOLSHUTDOWNTIMEOUT),
          m_bShutdown(FALSE),
          m_dwThreadEventId(0),
          m_dwStackSize(0),
          m_dwQueuedCompletionTimeout(INFINITE)
      {
      }

      ~CThreadPoolEx() throw()
      {
          Shutdown();
      }

      // Initialize the thread pool
      // if nNumThreads > 0, then it specifies the number of threads
      // if nNumThreads < 0, then it specifies the number of threads per proc (-)
      // if nNumThreads == 0, then it defaults to two threads per proc
      // hCompletion is a handle of a file to associate with the completion port
      // pvWorkerParam is a parameter that will be passed to Worker::Execute
      //	dwStackSize:
      //		The stack size to use when creating the threads
      HRESULT Initialize(void *pvWorkerParam=NULL, int nNumThreads=0, DWORD dwStackSize=0, HANDLE hCompletion=INVALID_HANDLE_VALUE) throw()
      {
          RUNTIME_ASSERT( m_hRequestQueue == NULL );

          if (m_hRequestQueue)   // Already initialized
              return AtlHresultFromWin32(ERROR_ALREADY_INITIALIZED);


          m_hThreadEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
          if (!m_hThreadEvent)
          {
              return AtlHresultFromLastError();
          }

          // Create IO completion port to queue the requests
          m_hRequestQueue = CreateIoCompletionPort(hCompletion,NULL, 0, nNumThreads);
          if (m_hRequestQueue == NULL)
          {
              // failed creating the Io completion port
              CloseHandle(m_hThreadEvent);
              return AtlHresultFromLastError();		
          }
          m_pvWorkerParam = pvWorkerParam;
          m_dwStackSize = dwStackSize;

          HRESULT hr = SetSize(nNumThreads);
          if (hr != S_OK)
          {
              // Close the request queue handle
              CloseHandle(m_hRequestQueue);

              // Clear the queue handle
              m_hRequestQueue = NULL;
              
              CloseHandle(m_hThreadEvent);

              return hr;
          }

          return S_OK;
      }

      // Shutdown the thread pool
      // This function posts the shutdown request to all the threads in the pool
      // It will wait for the threads to shutdown a maximum of dwMaxWait MS.
      // If the timeout expires it just returns without terminating the threads.
      void Shutdown(DWORD dwMaxWait=0) throw()
      {
          if (!m_hRequestQueue)   // Not initialized
              return;

          CAutoLockCriticalSection lock(m_critSec);

          if (dwMaxWait == 0)
              dwMaxWait = m_dwMaxWait;

          HRESULT hr = InternalResizePool(0, dwMaxWait);

          if (hr != S_OK)
              ATLTRACE(atlTraceUtil, 0, _T("Thread pool not shutting down cleanly : %08x"), hr);
          // If the threads have not returned, then something is wrong

          for (int i = m_threadMap.GetSize() - 1; i >= 0; i--)
          {
              HANDLE hThread = m_threadMap.GetValueAt(i);
              DWORD dwExitCode;
              GetExitCodeThread(hThread, &dwExitCode);
              if (dwExitCode == STILL_ACTIVE)
              {
                  ATLTRACE(atlTraceUtil, 0, _T("Terminating thread"));
                  TerminateThread(hThread, 0);
              }
              CloseHandle(hThread);
          }

          // Close the request queue handle
          CloseHandle(m_hRequestQueue);

          // Clear the queue handle
          m_hRequestQueue = NULL;

          RUNTIME_ASSERT(m_threadMap.GetSize() == 0);

          m_freeOverlappedStruct.clear();
          for (size_t nIndex=0;nIndex<m_allOverlappedStructs.size();nIndex++)
          {
              OVERLAPPEDEX* p=m_allOverlappedStructs[nIndex];
              delete p;

          }          

          m_allOverlappedStructs.clear();


          CloseHandle(m_hThreadEvent);

      }

      // IThreadPoolConfig methods
      HRESULT STDMETHODCALLTYPE SetSize(int nNumThreads) throw()
      {
          if (nNumThreads == 0)
              nNumThreads = -ATLS_DEFAULT_THREADSPERPROC;

          if (nNumThreads < 0)
          {
              SYSTEM_INFO si;
              GetSystemInfo(&si);
              nNumThreads = (int) (-nNumThreads) * si.dwNumberOfProcessors;
          }

          return InternalResizePool(nNumThreads, m_dwMaxWait);
      }

      HRESULT STDMETHODCALLTYPE GetSize(int *pnNumThreads) throw()
      {
          if (!pnNumThreads)
              return E_POINTER;

          *pnNumThreads = GetNumThreads();
          return S_OK;
      }

      HRESULT STDMETHODCALLTYPE SetTimeout(DWORD dwMaxWait) throw()
      {
          m_dwMaxWait = dwMaxWait;

          return S_OK;
      }

      HRESULT STDMETHODCALLTYPE GetTimeout(DWORD *pdwMaxWait) throw()
      {
          if (!pdwMaxWait)
              return E_POINTER;

          *pdwMaxWait = m_dwMaxWait;

          return S_OK;
      }

      HRESULT STDMETHODCALLTYPE SetQueuedCompletionTimeout(DWORD dwMaxWait) throw()
      {
          m_dwQueuedCompletionTimeout = dwMaxWait;

          return S_OK;
      }

      HRESULT STDMETHODCALLTYPE GetQueuedCompletionTimeout(DWORD *pdwMaxWait) throw()
      {
          if (!pdwMaxWait)
              return E_POINTER;

          *pdwMaxWait = m_dwQueuedCompletionTimeout;

          return S_OK;
      }

      // IUnknown methods
      HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv) throw()
      {
          if (!ppv)
              return E_POINTER;

          *ppv = NULL;

          if (InlineIsEqualGUID(riid, __uuidof(IUnknown)) ||
              InlineIsEqualGUID(riid, __uuidof(IThreadPoolConfig)))
          {
              *ppv = static_cast<IThreadPoolConfig*>(this);
              AddRef();
              return S_OK;
          }
          return E_NOINTERFACE;
      }

      ULONG STDMETHODCALLTYPE AddRef() throw()
      {
          return 1;
      }

      ULONG STDMETHODCALLTYPE Release() throw()
      {
          return 1;
      }


      HANDLE GetQueueHandle() throw()
      {
          return m_hRequestQueue;
      }

      int GetNumThreads() throw()
      {
          return m_threadMap.GetSize();
      }

      // QueueRequest adds a request to the thread pool
      // it will be picked up by one of the threads and dispatched to the worker
      // in WorkerThreadProc

      BOOL QueueRequest(typename _TWorker::RequestType requestWorker,DWORD dwData=0) throw()
      {
          if (!PostQueuedCompletionStatus(m_hRequestQueue, dwData, NULL,GetOverlapped(requestWorker)) )
              return FALSE;

          return TRUE;
      }



      OVERLAPPED* GetOverlapped(typename _TWorker::RequestType requestWorker) throw ()
      {
          RUNTIME_ASSERT(__has_assign(_TWorker::RequestType));

          OVERLAPPEDEX* pOverlapped=NULL;

          {          
              CAutoLockCriticalSection      lock(m_critSec);
              if (m_freeOverlappedStruct.size()!=0) {
                  pOverlapped=m_freeOverlappedStruct[m_freeOverlappedStruct.size()-1];
                  m_freeOverlappedStruct.pop_back();
              } else {
                  pOverlapped=new OVERLAPPEDEX();
                  m_allOverlappedStructs.push_back(pOverlapped);              
              }
          }

          memset(pOverlapped,0,sizeof(OVERLAPPED));
          pOverlapped->requestWorker=requestWorker;

          return pOverlapped;
      }

      bool AttachCompletionHandle(HANDLE hCompletion) throw()
      {
          if (m_hRequestQueue==NULL) return false;

          m_hRequestQueue = CreateIoCompletionPort(hCompletion,m_hRequestQueue,NULL, 0);

          return m_hRequestQueue==NULL?false:true;
      }


protected:

    DWORD ThreadProc() //throw()
    {
        DWORD dwBytesTransfered;
        ULONG_PTR dwCompletionKey;

        OVERLAPPEDEX* pOverlapped;

        // this block is to ensure theWorker gets destructed before the 
        // thread handle is closed
        {
            // We instantiate an instance of the worker class on the stack
            // for the life time of the thread.
            _TWorker theWorker;

            if (theWorker.Initialize(m_pvWorkerParam) == FALSE)
            {
                return 1;
            }

            SetEvent(m_hThreadEvent);
            // Get the request from the IO completion port
            while (true)
            {
                DWORD dwRetVal=GetQueuedCompletionStatus(m_hRequestQueue, &dwBytesTransfered, &dwCompletionKey, (LPOVERLAPPED*)&pOverlapped, m_dwQueuedCompletionTimeout);
                if (FALSE != dwRetVal) 
                {
                    if (pOverlapped == ATLS_POOL_SHUTDOWN) // Shut down
                    {
                        LONG bResult = InterlockedExchange(&m_bShutdown, FALSE);
                        if (bResult) // Shutdown has not been cancelled
                            break;

                        // else, shutdown has been cancelled -- continue as before
                    }
                    else										// Do work
                    {

                        // Process the request.  Notice the following:
                        // (1) It is the worker's responsibility to free any memory associated
                        // with the request if the request is complete
                        // (2) If the request still requires some more processing
                        // the worker should queue the request again for dispatching
                        theWorker.Execute(pOverlapped->requestWorker, dwBytesTransfered,m_pvWorkerParam, pOverlapped);

                        pOverlapped->requestWorker = _TWorker::RequestType();

                        CAutoLockCriticalSection lock(m_critSec);
                        m_freeOverlappedStruct.push_back(pOverlapped);
                    }
                } else {
                    if (WAIT_TIMEOUT == GetLastError()) {
                        theWorker.ExecuteTimeout(m_pvWorkerParam);
                    }
                }
                
            }

            theWorker.Terminate(m_pvWorkerParam);
        }

        m_dwThreadEventId = GetCurrentThreadId();
        SetEvent(m_hThreadEvent);

        return 0; 
    }

    static DWORD WINAPI WorkerThreadProc(LPVOID pv) //throw()
    {
        CThreadPoolEx* pThis = static_cast< CThreadPoolEx* >(pv); 

        return pThis->ThreadProc();
    } 

    HRESULT InternalResizePool(int nNumThreads, int dwMaxWait) throw()
    {
        if (!m_hRequestQueue)   // Not initialized
            return E_FAIL;

        // UnSynch check to avoid getting the critical section when no doing nothing
        // Size Read may be invalid so will check again when in the critical section
        if (nNumThreads == m_threadMap.GetSize())
        {
            return S_OK;
        }

        CAutoLockCriticalSection lock(m_critSec);

        int nCurThreads = m_threadMap.GetSize();
        if (nNumThreads == nCurThreads)
        {
            return S_OK;
        }
        else if (nNumThreads < nCurThreads)
        {
            int nNumShutdownThreads = nCurThreads - nNumThreads;
            for (int nThreadIndex = 0; nThreadIndex < nNumShutdownThreads; nThreadIndex++)
            {    
                ResetEvent(m_hThreadEvent);

                InterlockedExchange(&m_bShutdown, TRUE);
                PostQueuedCompletionStatus(m_hRequestQueue, 0, 0, ATLS_POOL_SHUTDOWN);
                DWORD dwRet = WaitForSingleObject(m_hThreadEvent, dwMaxWait);

                if (dwRet == WAIT_TIMEOUT)
                {
                    LONG bResult = InterlockedExchange(&m_bShutdown, FALSE);
                    if (bResult) // Nobody picked up the shutdown message
                    {
                        return AtlHresultFromWin32(WAIT_TIMEOUT);
                    }
                }
                else if (dwRet != WAIT_OBJECT_0)
                {
                    return AtlHresultFromLastError();
                }

                int nIndex = m_threadMap.FindKey(m_dwThreadEventId);
                if (nIndex != -1)
                {
                    HANDLE hThread = m_threadMap.GetValueAt(nIndex);
                    // Wait for the thread to shutdown
                    if (WaitForSingleObject(hThread, 60000) == WAIT_OBJECT_0) 
                    {
                        CloseHandle(hThread);
                        m_threadMap.RemoveAt(nIndex);
                    }
                    else
                    {
                        // Thread failed to terminate
                        return E_FAIL;
                    }
                }
            }
        }
        else
        {
            int nNumNewThreads = nNumThreads - nCurThreads;
            // Create and initialize worker threads

            for (int nThreadIndex = 0; nThreadIndex < nNumNewThreads; nThreadIndex++)
            {
                DWORD dwThreadID;
                ResetEvent(m_hThreadEvent);
                CHandle hdlThread( _TThreadTraits::CreateThread(NULL, m_dwStackSize, WorkerThreadProc, (LPVOID)this, 0, &dwThreadID) );

                if (!hdlThread)
                {
                    HRESULT hr = AtlHresultFromLastError();
                    RUNTIME_ASSERT(hr != S_OK);
                    return hr;
                }

                DWORD dwRet = WaitForSingleObject(m_hThreadEvent, dwMaxWait);
                if (dwRet != WAIT_OBJECT_0)
                {
                    if (dwRet == WAIT_TIMEOUT)
                    {
                        return HRESULT_FROM_WIN32(WAIT_TIMEOUT);
                    }
                    else
                    {
                        return AtlHresultFromLastError();
                    }
                }

                if (m_threadMap.Add(dwThreadID, hdlThread) != FALSE)
                {
                    hdlThread.Detach();
                }
            }
        }
        return S_OK;
    }

}; 


}}}; //End Namespace