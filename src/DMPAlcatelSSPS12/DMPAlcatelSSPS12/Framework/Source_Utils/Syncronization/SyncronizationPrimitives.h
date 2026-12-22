#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

//Dependencies
#include "TException.h"
#include "MRSWLockAPI.h"

//TraceLog Message Definition
//#include "SyncronizationPrimitives.h.tmh" 




namespace FrameworkUtils { namespace Synchronization {
  

    //State using namespace to simplify working with the MRSW structure and function
    using namespace FrameworkUtils::API::Synchronization;

/*************************************************************************
*
*   Specific Locking Classes
*
**************************************************************************/
    
    //////////////////////////////////////////////////////////////////////////
    // Interlocked Intrinsic Class
    //
    // Lock archetype for Interlocked Syncronization
    //
    // Note:
    // A common way of locking using _InterlockedCompareExchange.
    // Please refer to other sources for a discussion of the many issues
    // involved. For example, this particular locking scheme performs well 
    // when lock contention is low, as the while loop overhead is small and
    // locks are acquired very quickly, but degrades as many callers want
    // the lock and most threads are doing a lot of interlocked spinning.
    // There are also no guarantees that a caller will ever acquire the
    // lock.
    class CInterlockedIntrinsic
    {
    public:
        typedef unsigned LOCK,*PLOCK;    

        enum ELockState {LOCK_IS_FREE = 0, LOCK_IS_TAKEN = 1};
       

        CInterlockedIntrinsic() :
            m_IntrinsicLock(LOCK_IS_FREE)
        {

        }

        CInterlockedIntrinsic(const ELockState eLockState) :
            m_IntrinsicLock(eLockState)
        {

        }

        operator PLOCK()
        {
            return &m_IntrinsicLock;
        }

        PLOCK operator&() 
        {        
            return &m_IntrinsicLock;
        }

    private:
        LOCK    m_IntrinsicLock;

    };



/*************************************************************************
*
*   Specific Resource Managment RII Lock Classes
*
**************************************************************************/
    //////////////////////////////////////////////////////////////////////////
    //
    // Interlocked Intrinsic
    //
    typedef CInterlockedIntrinsic           CInterlockedIntrinsicAutoInit;   

    //////////////////////////////////////////////////////////////////////////
    //
    // Critical Section
    //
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

    };


    //////////////////////////////////////////////////////////////////////////
    //
    // Multi Reader Single Writer
    //
    // RAII Management of the MRSW Lock
    class CMRSWAutoInit
    {
        SRWLOCK    m_cs;

    public:
        CMRSWAutoInit()
        {
            //Be on the Safe side and call Initialize just to be sure 
            if (RtlInitializeSRWFunctions()==false) {

                throw FrameworkUtils::Exceptions::TWin32Exception( _T("RtlInitializeSRWFunctions"),GetLastError() );
            }

            RtlInitializeSRWLock(&m_cs);

        }


        virtual ~CMRSWAutoInit()
        {
            RtlDeleteSRWLock(&m_cs);
        }

        operator SRWLOCK*()
        {
            return &m_cs;
        }

        (SRWLOCK*) operator&() 
        {        
            return &m_cs;
        }

    };


    
/*************************************************************************
*
*   RAII Lock Classes
*
**************************************************************************/

    //////////////////////////////////////////////////////////////////////////
    //
    // Generic Auto Lock Class
    //
    // RAII Management of any Lock that is conformant with Lock archetype
    template <typename T,class LockClass>
    class CAutoLock 
    {
        T*   m_T;
    public:
        

        inline CAutoLock (T* ref_t):m_T(ref_t)
        {
            LockClass::Lock(m_T);
        }

        inline ~CAutoLock ()
        {
            LockClass::Unlock(m_T);
        }
    };

    template <typename T,class LockClass>
    class CAutoUnlock 
    {
        T*   m_T;
    public:
        
        inline CAutoUnlock (T* ref_t):m_T(ref_t)
        {
            LockClass::Unlock(m_T);        
        }

        inline ~CAutoUnlock ()
        {
            LockClass::Lock(m_T);
        }
    };



    //////////////////////////////////////////////////////////////////////////
    //
    // Critical Section Lock Class
    //
    // Lock archetype for Critical Section
    class CCriticalSectionLock
    {

    public:

        inline static void Lock(CRITICAL_SECTION* cs)
        {
            EnterCriticalSection(cs);        
        }

        inline static void Unlock(CRITICAL_SECTION* cs)
        {
            LeaveCriticalSection(cs);
        }
    };



    //////////////////////////////////////////////////////////////////////////
    //
    // Interlocked Lock Class
    //
    // Lock archetype for Interlocked Syncronization
    //
    // Note:
    // A common way of locking using _InterlockedCompareExchange.
    // Please refer to other sources for a discussion of the many issues
    // involved. For example, this particular locking scheme performs well 
    // when lock contention is low, as the while loop overhead is small and
    // locks are acquired very quickly, but degrades as many callers want
    // the lock and most threads are doing a lot of interlocked spinning.
    // There are also no guarantees that a caller will ever acquire the
    // lock.

    class CInterlockedIntrinsicLock
    {
    public:

        inline static void Lock(CInterlockedIntrinsic::LOCK volatile* pl) 
        {
            // If *pl == LOCK_IS_FREE, it is set to LOCK_IS_TAKEN
            // atomically, so only 1 caller gets the lock.
            // If *pl == LOCK_IS_TAKEN,
            // the result is LOCK_IS_TAKEN, and the while loop keeps spinning.
            
            // [VC++8] Only
            while (InterlockedCompareExchange((long *)pl,
                CInterlockedIntrinsic::LOCK_IS_TAKEN, // exchange
                CInterlockedIntrinsic::LOCK_IS_FREE)  // comparand
                == CInterlockedIntrinsic::LOCK_IS_TAKEN)
            {
                #ifdef _M_IA64
                    __yield(); // call on the Itanium architecture to improve performance
                #else
                    Sleep(0); //yield thread quantum                
                #endif
                            
            }
            // This will also work.
            //while (_InterlockedExchange(pl, LOCK_IS_TAKEN) == 
            //                             LOCK_IS_TAKEN)
            //{
            //    // spin!
            //}

            // At this point, the lock is acquired.
        }

        inline static void Unlock(CInterlockedIntrinsic::LOCK volatile* pl) 
        {
            
            #if defined(_MSC_VER) && (_MSC_VER >= 1400)
                _InterlockedExchange((long *)pl, CInterlockedIntrinsic::LOCK_IS_FREE);
            #else
                InterlockedExchange((long *)pl, CInterlockedIntrinsic::LOCK_IS_FREE);
            #endif
        }

    };




    //////////////////////////////////////////////////////////////////////////
    //
    // MRSW-Shared Lock Class
    //
    // Lock archetype for Shared MRSW 
    class CMRSWSharedLock
    {

    public:

        inline static void Lock(SRWLOCK* cs,BYTE fWait=TRUE)
        {
            RtlAcquireSRWLockShared(cs,fWait);        
        }

        inline static void Unlock(SRWLOCK* cs)
        {
            RtlReleaseSRWLock(cs);
        }
    };

    //////////////////////////////////////////////////////////////////////////
    //
    // MRSW-Exclusive Lock Class
    //
    // Lock archetype for Exclusive MRSW 
    class CMRSWExclusiveLock
    {

    public:

        inline static void Lock(SRWLOCK* cs,BYTE fWait=TRUE)
        {
            RtlAcquireSRWLockExclusive(cs,fWait);        
        }

        inline static void Unlock(SRWLOCK* cs)
        {
            RtlReleaseSRWLock(cs);
        }
    };

                                        
typedef CAutoLock<CInterlockedIntrinsic::LOCK,CInterlockedIntrinsicLock>    CAutoLockInterlockedIntrinsic;
typedef CAutoLock<CRITICAL_SECTION,CCriticalSectionLock>                        CAutoLockCriticalSection;
typedef CAutoLock<SRWLOCK,CMRSWExclusiveLock>                                   CAutoLockMSRWExclusive;
typedef CAutoLock<SRWLOCK,CMRSWSharedLock>                                      CAutoLockMSRWShared;

}} //End Namespace