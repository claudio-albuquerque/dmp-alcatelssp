//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Service Definitions
//
// CREATED ON  : 03/09/2007 17:04:10
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:    
    FileWorkItemManager.hpp
    Source_Utils/Threads/ThreadPoolEx.h
*/

#include "FileWorkItemManager.hpp"

#include "Source_Utils/Threads/ThreadPoolEx.h"


namespace FrameworkDMP { namespace WorkManager {

template <  class _TWorkItem > 
class TWorkItemPoolManager
{
public:
    TWorkItemPoolManager():
        m_bInitialized(false),
        m_nWorkItemsOnDecoderQueue(0),
        m_nWorkItemsOnCommiterQueue(0),
        m_nNumberOfFilesInQueue(0)

    {
    }

    ~TWorkItemPoolManager()
    {
    }
        
    bool Initialize(Pool::IThreadPoolControl<_TWorkItem>*  piDecoderThreadPool, 
                    Pool::IThreadPoolControl<_TWorkItem>*  piFinalizerThreadPool)
    {        

        m_piDecoderThreadPool   = piDecoderThreadPool;
        m_piFinalizerThreadPool = piFinalizerThreadPool;

        m_bInitialized=true;
        return true;
    }

    void Finalize()
    {
        m_piDecoderThreadPool->Shutdown();
        m_piFinalizerThreadPool->Shutdown();

        m_bInitialized = false;

    }

    
    bool DispatchWorkItems(const _TWorkItem& refWorkItem)
    {

        if ( true == is_initialworkgroupitem(refWorkItem)) {
            InterlockedIncrement(&m_nNumberOfFilesInQueue);
        }

        QueueDecoderWorkItem(refWorkItem);

        return true;
    }

    BOOL QueueDecoderWorkItem(const _TWorkItem& refWorkItem)
    {
        InterlockedIncrement(&m_nWorkItemsOnCommiterQueue);
        return m_piDecoderThreadPool->QueueRequest(refWorkItem);
    }

    BOOL CompletedDecoderWorkItem(const _TWorkItem& refWorkItem)
    {
        InterlockedDecrement(&m_nWorkItemsOnCommiterQueue);
        
        return QueueFinalizerWorkItem(refWorkItem);
    }

    BOOL QueueFinalizerWorkItem(const _TWorkItem& refWorkItem)
    {
        InterlockedIncrement(&m_nWorkItemsOnCommiterQueue);
        return m_piFinalizerThreadPool->QueueRequest(refWorkItem);
    }

    BOOL CompletedFinalizerWorkItem(const _TWorkItem& refWorkItem)
    {
        
        if ( is_finalworkgroupitem(refWorkItem) == true) {
            InterlockedDecrement(&m_nNumberOfFilesInQueue);
        }

        InterlockedDecrement(&m_nWorkItemsOnCommiterQueue);

        return TRUE;
    }

    

    long GetWorkGroupItemsInQueue(void)
    {
        return m_nNumberOfFilesInQueue;
    }

    long GetWorkItemsInFirstQueue(void)
    {
        return m_nWorkItemsOnCommiterQueue;
    }

    long GetWorkItemsInSecondQueue(void)
    {
        return m_nWorkItemsOnCommiterQueue;
    }

private:
    bool                m_bInitialized;

    FrameworkUtils::Threads::Pool::IThreadPoolControl<_TWorkItem>*                 m_piDecoderThreadPool;
    FrameworkUtils::Threads::Pool::IThreadPoolControl<_TWorkItem>*                 m_piFinalizerThreadPool;

    volatile long      m_nWorkItemsOnDecoderQueue;
    volatile long      m_nWorkItemsOnCommiterQueue;
    volatile long      m_nNumberOfFilesInQueue;
};

}}; //END Namespace