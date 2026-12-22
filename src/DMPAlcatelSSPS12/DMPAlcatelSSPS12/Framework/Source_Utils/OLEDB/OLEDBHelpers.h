//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : OLEDB RAII Class
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:    
        OLEDBUtils.hpp
*/

#include "OLEDBUtils.hpp"

namespace FrameworkUtils { namespace OLEDB {

    

//******************************************************************************
//CLASS     TScopedClass
/*!
 \brief     BoltIn that provides RAII to the set of OLEDB Command and Accessor Classes
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/03/2007 13:16:03
*/
//******************************************************************************
    template <class _OLEDBAccessor>
    class TScopedClass: public _OLEDBAccessor
    {
    public:
        TScopedClass():
            Init()
        {
        }

        template <class _ConstrucParam>
        explicit TScopedClass(const _ConstrucParam& Param):
            _OLEDBAccessor(Param)            
        {
            Init();
        }

        template <  typename _ConstrucParam1,
                    typename _ConstrucParam2>
        explicit TScopedClass(const _ConstrucParam1& Param1, const _ConstrucParam2& Param2):
            _OLEDBAccessor(Param1,Param2)
        {
            Init();
        }

        ~TScopedClass()
        {
            if (SUCCEEDED(m_hrSingleExec)) {
                Close();
            }

            if (SUCCEEDED(m_hrALLExec)) {
                CloseAll();
            }

        }

        template <  class OLEDBDataConnection>
        inline HRESULT Exec (OLEDBDataConnection& _DBConnect,DWORD unRetries,DWORD unSleepTime)
        {
            return m_hrSingleExec = OLEDBExecute(_DBConnect,*this,unRetries,unSleepTime);
        }
        
        inline HRESULT Exec (DWORD unRetries = FrameworkRunningConfig::unDEFAULT_DATABASE_NUMBER_OF_RETRIES,
                             DWORD unSleepTime = FrameworkRunningConfig::unDEFAULT_DATABASE_SLEEP_TIME)
        {
            return m_hrALLExec = OLEDBExecute(*this,unRetries,unSleepTime);
        }

    private:
        void Init(void)
        {
            m_hrALLExec = E_UNEXPECTED;
            m_hrSingleExec = E_UNEXPECTED;
        }

        HRESULT m_hrALLExec;
        HRESULT m_hrSingleExec;
    };

}};