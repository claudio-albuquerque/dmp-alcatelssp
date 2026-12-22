

#pragma once


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

//TraceLog Message Definition
//#include "MRSWLockAPI.h.tmh"

namespace FrameworkUtils { namespace API { namespace Synchronization {



    /*

    Longhorn/Vista SRW APIs

    VOID WINAPI AcquireSRWLockExclusive(PSRWLOCK SRWLock);
    VOID WINAPI AcquireSRWLockShared(PSRWLOCK SRWLock);
    VOID WINAPI InitializeSRWLock(PSRWLOCK SRWLock);
    VOID WINAPI ReleaseSRWLockExclusive(PSRWLOCK SRWLock);
    VOID WINAPI ReleaseSRWLockShared(PSRWLOCK SRWLock);

    */

    // Function names exported from ntdll.dll.
    static const char szInitName[]         = "RtlInitializeResource";
    static const char szDeleteName []      = "RtlDeleteResource";
    static const char szGetExclusiveName[] = "RtlAcquireResourceExclusive";
    static const char szGetSharedName[]    = "RtlAcquireResourceShared";
    static const char szReleaseName[]      = "RtlReleaseResource";
    static const char szDumpName[]         = "RtlDumpResource";

    //Use struct to "hide" details
    typedef struct SRWLOCK 
    {
        CRITICAL_SECTION    mCS;
        HANDLE              mSem1;
        DWORD               mSharedWaiters;
        HANDLE              mSem2;
        DWORD               mExclusiveWaiters;
        DWORD               mNumberActive;
        DWORD               mOwningThreadId;
        DWORD               mU2;
        PVOID               mDebugInfo;
    } *PSRWLOCK;



    // Function prototypes for MRSW resources.
    typedef VOID    (WINAPI *__RtlInitializeResource)     (PSRWLOCK);
    typedef VOID    (WINAPI *__RtlDeleteResource)         (PSRWLOCK);
    typedef BYTE    (WINAPI *__RtlAcqResourceExclusive)   (PSRWLOCK, BYTE fWait);
    typedef BYTE    (WINAPI *__RtlAcqResourceShared)      (PSRWLOCK, BYTE fWait);
    typedef VOID    (WINAPI *__RtlReleaseResource)        (PSRWLOCK);
    typedef VOID    (WINAPI *__RtlDumpResource)           (PSRWLOCK);


    /*
    static VOID  (__stdcall *RtlInitializeSRWLock)           (PSRWLOCK)=NULL;
    static VOID  (__stdcall *RtlDeleteSRWLock)               (PSRWLOCK)=NULL;
    static BYTE  (__stdcall *RtlAcquireSRWLockExclusive)     (PSRWLOCK, BYTE fWait)=NULL;
    static BYTE  (__stdcall *RtlAcquireSRWLockShared)        (PSRWLOCK, BYTE fWait)=NULL;
    static VOID  (__stdcall *RtlReleaseSRWLock)              (PSRWLOCK)=NULL;
    static VOID  (__stdcall *RtlDumpSRWResource)             (PSRWLOCK)=NULL;
    */

    extern __declspec(selectany)  VOID  (__stdcall *RtlInitializeSRWLock)           (PSRWLOCK)=NULL;
    extern __declspec(selectany)  VOID  (__stdcall *RtlDeleteSRWLock)               (PSRWLOCK)=NULL;
    extern __declspec(selectany)  BYTE  (__stdcall *RtlAcquireSRWLockExclusive)     (PSRWLOCK, BYTE fWait)=NULL;
    extern __declspec(selectany)  BYTE  (__stdcall *RtlAcquireSRWLockShared)        (PSRWLOCK, BYTE fWait)=NULL;
    extern __declspec(selectany)  VOID  (__stdcall *RtlReleaseSRWLock)              (PSRWLOCK)=NULL;
    extern __declspec(selectany)  VOID  (__stdcall *RtlDumpSRWResource)             (PSRWLOCK)=NULL;
    

    static bool RtlInitializeSRWFunctions()
    {       


        // If this is the first object constructed, fill in the
        // statics.
        static HINSTANCE hNtdll = NULL;
        if (hNtdll == NULL)
        {
            hNtdll = LoadLibraryA("ntdll.dll");
            if (NULL == hNtdll) return false;

            RtlInitializeSRWLock = (__RtlInitializeResource) GetProcAddress(hNtdll, szInitName);
            if (NULL == RtlInitializeSRWLock)   return false;

            RtlDeleteSRWLock = (__RtlDeleteResource) GetProcAddress(hNtdll, szDeleteName);
            if (NULL == RtlDeleteSRWLock)   return false;

            RtlAcquireSRWLockExclusive = (__RtlAcqResourceExclusive)GetProcAddress(hNtdll, szGetExclusiveName);
            if (NULL == RtlAcquireSRWLockExclusive) return false;

            RtlAcquireSRWLockShared = (__RtlAcqResourceShared) GetProcAddress(hNtdll, szGetSharedName);
            if (NULL == RtlAcquireSRWLockShared)    return false;

            RtlReleaseSRWLock = (__RtlReleaseResource) GetProcAddress(hNtdll, szReleaseName);
            if (NULL == RtlReleaseSRWLock)  return false;

            RtlDumpSRWResource = (__RtlDumpResource)GetProcAddress(hNtdll, szDumpName);
            if (NULL == RtlDumpSRWResource) return false;
        }
         
        return true;
    }



}}} //End namespace

