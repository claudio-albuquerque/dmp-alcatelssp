//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Implements a Memory Pool
//
// CREATED ON  : 03/08/2007 18:11:28
//******************************************************************************
#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#include <hash_map>

//Dependencies
#include "SyncUtils.h"

//TraceLog Message Definition
#include "MemoryPool.h.tmh" 

/*! TODO: 
    - Add Clean Up Policy
    - Change Return value to a class like a "smart-pointer"
*/
namespace FrameworkUtils { namespace Memory { namespace Pool {



    using namespace FrameworkUtils::Synchronization;


template <  typename StorageType,
            class AllocationType=CRTAllocationPolicy<StorageType>
          >
class TMemoryPool
{
public:
    typedef std::pair<StorageType*,DWORD>                   pairStorageBuffer;


public:
    
    TMemoryPool()
    {
    };

    ~TMemoryPool()
    {
        for (mapPointerDWORD::iterator it=m_mapFullMemory.begin() , itEnd = m_mapFullMemory.end() ; it != itEnd ; ++it)
        {
            AllocationType::deallocate ((*it).first);
        }
    }

    inline pairStorageBuffer LockPointer(DWORD dw_size=1)
    {
        pairStorageBuffer pairRetVal;
        
        pairRetVal.second=dw_size;

        CAutoLockCriticalSection cSync(m_cs);

        //mmapDWORDPointer::iterator it=m_mapFreeMemory.upper_bound(dw_size);

        mmapDWORDPointer::iterator it,itEnd;
        for (it=m_mapFreeMemory.begin(), itEnd = m_mapFreeMemory.end() ;it != itEnd; ++it)
        {
            if ((*it).first>=dw_size) break;
        }

        if (it!=m_mapFreeMemory.end())
        {
            pairRetVal.first=(*it).second;            
            m_mapFreeMemory.erase(it);
        } else {
            pairRetVal.first=AllocationType::allocate(dw_size);                
            m_mapFullMemory.insert(mapPointerDWORD::value_type(pairRetVal.first,dw_size));
        }      
        
        DoTraceMessage(FrameworkDebug,(_T("Allocate: ")),(_T("%p"),pairRetVal.first))
        return pairRetVal;
    }

    inline void ReleasePointer(pairStorageBuffer pairBuffer)
    {
        DoTraceMessage(FrameworkDebug,(_T("Release: ")),(_T("%p"),pairBuffer.first))

        CAutoLockCriticalSection cSync(m_cs);

        mapPointerDWORD::iterator it=m_mapFullMemory.find(pairBuffer.first);

        if (it==m_mapFullMemory.end()) {
            RUNTIME_ASSERT(FALSE);
            return;
        }

        m_mapFreeMemory.insert(mmapDWORDPointer::value_type((*it).second,(*it).first));
        //m_mapFullMemory.erase(it);
                
    }

private:
    typedef stdext::hash_multimap<DWORD,StorageType*>               mmapDWORDPointer;
    typedef stdext::hash_map<StorageType*,DWORD>                    mapPointerDWORD;


    mmapDWORDPointer    m_mapFreeMemory;

    mapPointerDWORD     m_mapFullMemory;

    CCriticalSectionAutoInit    m_cs;
};

typedef TMemoryPool<BYTE,VMAllocationPolicy<BYTE> >         CBYTEVirtualMemPool;


}}}; //End Namespace