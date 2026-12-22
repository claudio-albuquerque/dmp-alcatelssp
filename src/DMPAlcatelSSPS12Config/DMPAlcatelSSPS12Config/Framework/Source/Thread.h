/****************************************************************************
|*
|* Thread Module.
|* 
|* Copyright (C) 2006  Synapse. All rights reserved.
|* email address <synapse@synapse.com>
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

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif



#ifdef DEBUG
    #define TIME_TO_WAIT_FOR_THREAD_INIT_NOTIFICATION           INFINITE
#else
    #define TIME_TO_WAIT_FOR_THREAD_INIT_NOTIFICATION           ServiceFramework::RunningConfig::dwSERVICE_THREAD_REPLY_TIMEOUT
#endif

#define TIME_TO_WAIT_FOR_THREAD_TO_DIE                          ServiceFramework::RunningConfig::dwTIME_TO_THREAD_DEATH
#define WM_INIT_NOTIFICATION_MESSAGE                            ServiceFramework::ThreadMessages::dwWM_INIT_NOTIFICATION_MESSAGE

#define CALL_MEMBER_FN(object,ptrToMember)  ((object)->*(ptrToMember))


namespace FrameworkUtils { namespace Threads {


class ThreadBase {
protected:

    typedef struct tagTHREADNAME_INFO
    {
        DWORD dwType;  // must be 0x1000
        LPCSTR szName; // pointer to name (in user addr space)
        DWORD dwThreadID; // thread ID (-1=caller thread)
        DWORD dwFlags; // reserved for future use, must be zero
    } THREADNAME_INFO;

public:
    static void ThreadQuit(HANDLE& rh_thread_handle, const DWORD dw_thread_id)
    {
        DWORD   dwWaitRet = 0;
        if (rh_thread_handle != NULL) {

            if (PostThreadMessage(dw_thread_id, WM_QUIT, 0, 0) != FALSE) {

                dwWaitRet = WaitForSingleObject(rh_thread_handle, TIME_TO_WAIT_FOR_THREAD_TO_DIE);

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


    static bool SetThreadName(LPCTSTR lpstr_name, DWORD dw_thread_id)
    {
        if (lpstr_name == NULL)
        {
            return false;
        }
        // the ANSI value for thread name
        char* pszThreadName = NULL;
        int nOutBufferLen = (int)_tcslen(lpstr_name) + 1;
        pszThreadName = new char[nOutBufferLen];
        if (pszThreadName == NULL)
        {
            _ASSERTE(false);
            return false;
        }
#ifdef _UNICODE
        if (WideCharToMultiByte(CP_ACP, 0, lpstr_name, -1, pszThreadName, nOutBufferLen, NULL, NULL) == 0)
        {
            delete[] pszThreadName;
            pszThreadName = NULL;
            return false;
        }
#else // _UNICODE not defined
        strcpy(pszThreadName, lpstr_name);
#endif
        THREADNAME_INFO info;
        info.dwType = 0x1000;
        info.szName = pszThreadName;
        info.dwThreadID = dw_thread_id;
        info.dwFlags = 0;
        __try
        {
            RaiseException(0x406D1388, 0, sizeof(info)/sizeof(DWORD), (DWORD*)&info);
        }
        __except (EXCEPTION_CONTINUE_EXECUTION)
        {
        }

        delete[] pszThreadName;
        pszThreadName = NULL;

        return true;
    }


};

//////////////////////////////////////////////////////////////////////////


template <typename T,typename K>
class Thread: public ThreadBase
{
public:
    // Define the pointer func allowed for this operations
    typedef  DWORD (T::*RUNMEMBERFUNC)(K);


private: //declare it private to hide details

    struct SThreadParam
    {
        T* pThis;
        K  Param;
        HANDLE  hNotificationHandle;
        RUNMEMBERFUNC func;
    };

public:
    static HANDLE ThreadCreate(IN T* lpClassAddress,RUNMEMBERFUNC pf,IN K& Parameter,OUT LPDWORD lpThreadId, LPCTSTR lstrName=NULL)
    {
        return ThreadCreate(NULL,0,lpClassAddress,pf,Parameter,0,lpThreadId,lstrName);
    }

    static HANDLE ThreadCreate(IN LPSECURITY_ATTRIBUTES lpThreadAttributes,IN SIZE_T dwStackSize,IN T* lpClassAddress,RUNMEMBERFUNC pf,
        IN K& Parameter,IN DWORD dwCreationFlags,OUT LPDWORD lpThreadId, LPCTSTR lstrName=NULL)
    {
        HANDLE hNotificationHandle=CreateEvent(NULL,TRUE,FALSE,NULL);
        if (hNotificationHandle==NULL) {
            return NULL;
        }

        SThreadParam *psThreadFunc=new SThreadParam();
        if(psThreadFunc==NULL) return NULL;
        psThreadFunc->pThis=lpClassAddress;
        psThreadFunc->Param=Parameter;
        psThreadFunc->func=pf;

        psThreadFunc->hNotificationHandle=hNotificationHandle;
        HANDLE hRetHandle = NULL;


        hRetHandle = CreateThread(lpThreadAttributes,dwStackSize,ThreadFunc,(LPVOID) psThreadFunc,dwCreationFlags,lpThreadId); 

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
                    ASSERT(FALSE);
                    break;                
                } else if (dwRet==WAIT_TIMEOUT) {
                    ASSERT(FALSE);
                    TerminateThread(hRetHandle,0);
                    CloseHandle(hRetHandle); 
                    break;
                } else if(dwRet==WAIT_ABANDONED_0){
                    //Event was terminated...weird
                    ASSERT(FALSE);
                    break;
                } else if(dwRet==WAIT_IO_COMPLETION){
                    //APC call weird
                    ASSERT(FALSE);
                } 

            }

        } 

        delete psThreadFunc;
        CloseHandle(hNotificationHandle);

        return hRetHandle;
    }

    static DWORD CALLBACK ThreadFunc(LPVOID lp_void)
    {
        SThreadParam *psThreadFunc=(SThreadParam *) lp_void;
        if(psThreadFunc==NULL) {
            return EXIT_FAILURE;
        }
        MSG msg;
        PeekMessage(&msg, NULL, WM_USER, WM_USER, PM_NOREMOVE);


        //set the name in the thread
        //SetThreadName(psThreadFunc->lstrThreadName,-1);

        T* pThis=psThreadFunc->pThis;
        K  Param=psThreadFunc->Param;
        RUNMEMBERFUNC func=psThreadFunc->func;

        SetEvent(psThreadFunc->hNotificationHandle);

        //Delete handle in ThreadCreate
        //delete psThreadFunc;
        psThreadFunc=NULL;


        return CALL_MEMBER_FN(pThis,func)(Param);      
    }

};



template <typename T>
class Thread<T,void>: public ThreadBase
{

public:
    // Define the pointer func allowed for this operations
    typedef  DWORD (T::*RUNMEMBERFUNC)(void);

private: //declare it private to hide details

    struct SThreadParam
    {
        T* pThis;    
        HANDLE  hNotificationHandle;
        RUNMEMBERFUNC func;
    };


public:
    static HANDLE ThreadCreate(IN T* lpClassAddress,RUNMEMBERFUNC pf,OUT LPDWORD lpThreadId, LPCTSTR lstrName=NULL)
    {
        return ThreadCreate(NULL,0,lpClassAddress,pf,0,lpThreadId,lstrName);
    }

    static HANDLE ThreadCreate(IN LPSECURITY_ATTRIBUTES lpThreadAttributes,IN SIZE_T dwStackSize,IN T* lpClassAddress,RUNMEMBERFUNC pf,
        IN DWORD dwCreationFlags,OUT LPDWORD lpThreadId, LPCTSTR lstrName=NULL)
    {
        HANDLE hNotificationHandle=CreateEvent(NULL,TRUE,FALSE,NULL);
        if (hNotificationHandle==NULL) {
            return NULL;
        }

        SThreadParam *psThreadFunc=new SThreadParam();
        if(psThreadFunc==NULL) return NULL;
        psThreadFunc->pThis=lpClassAddress;        
        psThreadFunc->func=pf;

        psThreadFunc->hNotificationHandle=hNotificationHandle;
        HANDLE hRetHandle = NULL;


        hRetHandle = CreateThread(lpThreadAttributes,dwStackSize,ThreadFunc,(LPVOID) psThreadFunc,dwCreationFlags,lpThreadId); 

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
                    ASSERT(FALSE);
                    break;                
                } else if (dwRet==WAIT_TIMEOUT) {
                    ASSERT(FALSE);
                    TerminateThread(hRetHandle,0);
                    CloseHandle(hRetHandle); 
                    break;
                } else if(dwRet==WAIT_ABANDONED_0){
                    //Event was terminated...weird
                    ASSERT(FALSE);
                    break;
                } else if(dwRet==WAIT_IO_COMPLETION){
                    //APC call weird
                    ASSERT(FALSE);
                } 

            }

        } 

        delete psThreadFunc;
        CloseHandle(hNotificationHandle);

        return hRetHandle;
    }

    static DWORD CALLBACK ThreadFunc(LPVOID lp_void)
    {
        SThreadParam *psThreadFunc=(SThreadParam *) lp_void;
        if(psThreadFunc==NULL) {
            return EXIT_FAILURE;
        }
        MSG msg;
        PeekMessage(&msg, NULL, WM_USER, WM_USER, PM_NOREMOVE);


        //set the name in the thread
        //SetThreadName(psThreadFunc->lstrThreadName,-1);

        T* pThis=psThreadFunc->pThis;        
        RUNMEMBERFUNC func=psThreadFunc->func;

        SetEvent(psThreadFunc->hNotificationHandle);

        //Delete handle in ThreadCreate
        //delete psThreadFunc;
        psThreadFunc=NULL;


        return CALL_MEMBER_FN(pThis,func)();      
    }
};




}}; // END NAMESPACE

