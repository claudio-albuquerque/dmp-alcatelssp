//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Patterns Implementation
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:    
    Source_Utils/Syncronization/SyncronizationPrimitives.h
    Loki/Singleton
*/

#include "Source_Utils/Syncronization/SyncronizationPrimitives.h"
#include "Loki/Singleton.h"

namespace FrameworkPatterns  { namespace Singleton{

    using FrameworkUtils::Synchronization::CCriticalSectionAutoInit;
    using FrameworkUtils::Synchronization::CAutoLockCriticalSection;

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
// Note: Uses double check locking, only correctly implemented in VC++ 8.0
//
//////////////////////////////////////////////////////////////////////////
template <class _TBaseClass>
class StaticImp : public _TBaseClass
{
public:
    typedef typename _TBaseClass        SingletonClass;

private:
    StaticImp()
    {
    }

    StaticImp(const StaticImp&)
    {
    }

    virtual ~StaticImp()
    {
    }

public:
    static _TBaseClass* GetInstance()
    {
        if (m_pThis==NULL) {

            CAutoLockCriticalSection cLock(m_cSync);
            if (m_pThis==NULL) {

                m_pThis=new _TBaseClass();
            }
        }

        return m_pThis;
    }

    static void DestroyInstance()
    {
        if (m_pThis!=NULL) {

            CAutoLockCriticalSection cLock(m_cSync);
            if (m_pThis==NULL) {

                delete m_pThis;
                m_pThis=NULL;
            }

        }

    }

private:

    static _TBaseClass* volatile        m_pThis;
    static CCriticalSectionAutoInit     m_cSync;


};

template <class _TBaseClass> _TBaseClass* volatile StaticImp<_TBaseClass>::m_pThis=NULL;
template <class _TBaseClass> CCriticalSectionAutoInit StaticImp<_TBaseClass>::m_cSync;



template <class _TSingleton>
class LokiST: public Loki::SingletonHolder< _TSingleton, 
                                            Loki::CreateUsingNew, 
                                            Loki::DefaultLifetime,
                                            Loki::SingleThreaded,
                                            Loki::Mutex >
{    
};


}}; //End Namespace