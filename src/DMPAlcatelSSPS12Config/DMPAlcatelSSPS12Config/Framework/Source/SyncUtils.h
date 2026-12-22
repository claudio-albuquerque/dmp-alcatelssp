#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif

// if defined, will not do any locking on shared data
// #define SKIP_LOCKING
//
#ifdef SKIP_LOCKING
    #pragma message( "WARNING: SKIP_LOCKING defined, locking classes set to void")
#endif


#if _ATL_VER == 0x0800
    //[VC++8] only
    #include <intrin.h>
#endif


#include "TException.h"


namespace FrameworkUtils { namespace Synchronization {
    

    #pragma deprecated(CCriticalSectionAutoLock)

/*
 * Causa um crash ...qq coisa que n esta a funcionar bem no retorno da referencia
 *
*/
class CCriticalSectionAutoInit
{
    CRITICAL_SECTION    m_cs;

public:
    CCriticalSectionAutoInit(DWORD unSpinCount=5000)
    {
        if (InitializeCriticalSectionAndSpinCount(&m_cs,unSpinCount)==FALSE) {

            throw FrameworkUtils::Exceptions::TWin32Exception( _T("InitializeCriticalSectionAndSpinCount"),GetLastError() );
        }

    }

    virtual ~CCriticalSectionAutoInit()
    {
        DeleteCriticalSection(&m_cs);
    }

    operator CRITICAL_SECTION*()
    {
        return &m_cs;
    }

    CRITICAL_SECTION* operator&() 
    {        
        return &m_cs;
    }
    /*
    operator CRITICAL_SECTION&()
    {
        return m_cs;
    }
    */
};

//////////////////////////////////////////////////////////////////////////
//
// General Auto Lock Class
//
//////////////////////////////////////////////////////////////////////////

template <typename T,class LockClass>
class CAutoLock {

public:
    T*   m_T;

    inline CAutoLock (T* ref_t):m_T(ref_t)
    {
        LockClass::Lock(m_T);
    }

    inline ~CAutoLock ()
    {
        LockClass::Unlock(m_T);
    }
};



//////////////////////////////////////////////////////////////////////////
//
// Specific Lock Classes
//
//////////////////////////////////////////////////////////////////////////
class CCriticalSectionLock
{

public:

    inline static void Lock(CRITICAL_SECTION* cs)
    {
#if !defined(SKIP_LOCKING)
        EnterCriticalSection(cs);        
#endif
    }

    inline static void Unlock(CRITICAL_SECTION* cs)
    {
#if !defined(SKIP_LOCKING)
        LeaveCriticalSection(cs);
#endif
    }
};
// --------------------------------------------------------------------


// A common way of locking using _InterlockedCompareExchange.
// Please refer to other sources for a discussion of the many issues
// involved. For example, this particular locking scheme performs well 
// when lock contention is low, as the while loop overhead is small and
// locks are acquired very quickly, but degrades as many callers want
// the lock and most threads are doing a lot of interlocked spinning.
// There are also no guarantees that a caller will ever acquire the
// lock.
#if _ATL_VER == 0x0800
    #pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchange)
#endif

class CInterlockedIntrinsicLock
{
public:
    typedef unsigned LOCK,*PLOCK;    

    enum {LOCK_IS_FREE = 0, LOCK_IS_TAKEN = 1};

    inline static void Lock(LOCK* pl) 
    {
#if !defined(SKIP_LOCKING)
        // If *pl == LOCK_IS_FREE, it is set to LOCK_IS_TAKEN
        // atomically, so only 1 caller gets the lock.
        // If *pl == LOCK_IS_TAKEN,
        // the result is LOCK_IS_TAKEN, and the while loop keeps spinning.
        
        // [VC++8] Only
        while (InterlockedCompareExchange((long *)pl,
            LOCK_IS_TAKEN, // exchange
            LOCK_IS_FREE)  // comparand
            == LOCK_IS_TAKEN)
        {
            // spin!
            // call __yield() here on the Itanium architecture to improve
            // performance.
            
            Sleep(0); //yield thread quantum
            
        }
        // This will also work.
        //while (_InterlockedExchange(pl, LOCK_IS_TAKEN) == 
        //                             LOCK_IS_TAKEN)
        //{
        //    // spin!
        //}

        // At this point, the lock is acquired.
#endif
    }

    inline static void Unlock(LOCK* pl) 
    {
#if !defined(SKIP_LOCKING)
        
        #if _ATL_VER == 0x0800
            _InterlockedExchange((long *)pl, LOCK_IS_FREE);
        #else
            InterlockedExchange((long *)pl, LOCK_IS_FREE);
        #endif
#endif
    }
};


typedef CAutoLock<CInterlockedIntrinsicLock::LOCK,CInterlockedIntrinsicLock>    CAutoLockInterlockedIntrinsic;
typedef CAutoLock<CRITICAL_SECTION,CCriticalSectionLock>                        CAutoLockCriticalSection;


}}