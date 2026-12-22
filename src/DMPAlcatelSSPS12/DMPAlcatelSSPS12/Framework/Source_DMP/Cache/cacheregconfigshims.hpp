//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Database Cache Config Shims Implementation
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
    #pragma message( "Cache Static Definitions :")
    #pragma message( "  - CACHEFLAG_PHONENUMBER_CACHE_ON                      = 0x1")
    #pragma message( "  - CACHEFLAG_DATE_CACHE_ON                             = 0x2")
    #pragma message( "  - CACHEFLAG_NUMBERINGPLAN_CACHE_ON                    = 0x4")
    #pragma message( "  - CACHEFLAG_WORLDNUMBERINGPLAN_CACHE_ON               = 0x8")
    #pragma message( "  - CACHEFLAG_LOCALNUMBERINGPLAN_CACHE_ON               = 0x10")
#endif

#pragma warning( push )
#pragma warning( disable : 4290 )   //C++ exception specification ignored except to indicate a function is not __declspec(nothrow)

/*! Direct Dependencies:
    RegistryCache.h
    ./Source/TException.h
*/

#include "RegistryCache.h"
#include "./Source/TException.h"



#include "CacheRegConfigShims.hpp.tmh"

namespace FrameworkDMP { namespace Cache {


//////////////////////////////////////////////////////////////////////////
//
// Cache Flags Definition
//
//////////////////////////////////////////////////////////////////////////

    static  const uint32_t        unCACHEFLAG_PHONENUMBER_CACHE_ON                      = 0x1;
    static  const uint32_t        unCACHEFLAG_DATE_CACHE_ON                             = 0x2;
	static  const uint32_t        unCACHEFLAG_NUMBERINGPLAN_CACHE_ON                    = 0x4;
    static  const uint32_t        unCACHEFLAG_WORLDNUMBERINGPLAN_CACHE_ON               = 0x8;
    static  const uint32_t        unCACHEFLAG_LOCALNUMBERINGPLAN_CACHE_ON               = 0x8;

    

//******************************************************************************
//CLASS     CacheRegConfigBaseShim
/*!
 \brief     Base Cache Configuration Shim
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/04/2007 16:08:58
*/
//******************************************************************************
template <class _TRegistryConfig>
class CacheRegConfigBaseShim
{
public:
    CacheRegConfigBaseShim()
    {
        m_cReg.Initialize();
    }

    virtual ~CacheRegConfigBaseShim()
    {        
    }


    uint32_t get_ScheduleRenew() const throw(Exceptions::TExitException)
    {
        DWORD unSchedule;

        if (m_cReg.GetValue(REG_KEY_CACHE_RENEW_SCHEDULE,unSchedule)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor REG_KEY_CACHE_RENEW_SCHEDULE Key da Cache");
            throw Exceptions::TExitException();
        }

        return unSchedule;
    }

    CString get_DatabaseConnection() const throw(Exceptions::TExitException) 
    {
        CString strConnectionString;

        if (m_cReg.GetValue(REG_KEY_CACHE_DBCONNECTION,strConnectionString)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!",REG_KEY_CACHE_DBCONNECTION );
            throw Exceptions::TExitException();
        }

        return strConnectionString;
    }


    uint32_t get_ScheduleStartTime() const
    {
        DWORD unStartTime;

        if (m_cReg.GetValue(REG_KEY_CACHE_RENEW_STARTTIME,unStartTime)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!",REG_KEY_CACHE_RENEW_STARTTIME );
            
            return 0;
        }

        return unStartTime;
    }


protected:
    RegistryCache<_TRegistryConfig>  m_cReg;
};




//******************************************************************************
//CLASS     CacheRegConfigGenericShim
/*!
 \brief     Phone Number Cache Configuration Shim
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/04/2007 16:50:36
*/
//******************************************************************************
template <  class _TRegistryConfig ,             
            const wchar_t*  _TCACHE_NAME,
            const wchar_t*  _TCACHE_SP_REG_KEY,
            const uint32_t  _TCACHE_FLAG>
class CacheRegConfigGenericShim: public CacheRegConfigBaseShim<_TRegistryConfig>
{
public:

    CacheRegConfigGenericShim()
    {
    }

    const wchar_t*  get_CacheName() const
    {
        return _TCACHE_NAME;
    }

    CString get_StoredProcedure() const throw(Exceptions::TExitException)
    {
        CString strCacheSP;

        if (m_cReg.GetValue(_TCACHE_SP_REG_KEY,strCacheSP)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!",_TCACHE_SP_REG_KEY );
            throw Exceptions::TExitException();
        }

        return strCacheSP;

    }

    bool    get_CacheFlagState() const
    {
        DWORD unCacheFlag;

        if (m_cReg.GetValue(REG_KEY_CACHE_FLAG,unCacheFlag)==false) {
            DoTraceMessage(FrameworkError,"Erro ao ler do registry o valor %!WSTR!",REG_KEY_CACHE_FLAG );
            return false;
        }

        if (unCacheFlag & _TCACHE_FLAG) {
            return true;
        }

        return false;
    }

};





//******************************************************************************
//CLASS     CacheRegConfigPhoneNumberShim:
/*!
\brief     Phone Number Cache Configuration Shim

\note      

\author    claudio.albuquerque
\date      04/04/2007 16:50:36
*/
//******************************************************************************

__declspec(selectany) extern const wchar_t       szPhoneNumberCacheName[]		=   {L"Phone Number"};
__declspec(selectany) extern const wchar_t       szPhoneNumberCacheSP[]		    =   {REG_KEY_PHONENUMBER_CACHE_SP};

template <class _TRegistryConfig>
class CacheRegConfigPhoneNumberShim: public CacheRegConfigGenericShim<  _TRegistryConfig,
                                                                        szPhoneNumberCacheName,
                                                                        szPhoneNumberCacheSP,
                                                                        unCACHEFLAG_PHONENUMBER_CACHE_ON>
{
public:
    CacheRegConfigPhoneNumberShim()
    {
    }
};

//******************************************************************************
//CLASS    CacheRegConfigNumberingPlanShim
/*!
\brief     Numbering Plan Cache Configuration Shim

\note      

\author    claudio.albuquerque
\date      04/04/2007 16:50:36
*/
//******************************************************************************
__declspec(selectany) extern const wchar_t       szNumberingPlanCacheName[]		=   {L"Numbering Plan"};
__declspec(selectany) extern const wchar_t       szNumberingPlanCacheSP[]		=   {REG_KEY_NUMBERINGPLAN_CACHE_SP};

template <class _TRegistryConfig>
class CacheRegConfigNumberingPlanShim: public CacheRegConfigGenericShim<_TRegistryConfig,
                                                                        szNumberingPlanCacheName,
                                                                        szNumberingPlanCacheSP,
                                                                        unCACHEFLAG_NUMBERINGPLAN_CACHE_ON>
{
public:
    CacheRegConfigNumberingPlanShim()
    {}

};



//******************************************************************************
//CLASS    CacheRegConfigDateShim
/*!
\brief     Date Cache Configuration Shim

\note      

\author    claudio.albuquerque
\date      04/04/2007 16:50:36
*/
//******************************************************************************
__declspec(selectany) extern const wchar_t       szDateCacheName[]		=   {L"Dates"};
__declspec(selectany) extern const wchar_t       szDateCacheSP[]		=   {REG_KEY_DATE_CACHE_SP};

template <class _TRegistryConfig>
class CacheRegConfigDateShim: public CacheRegConfigGenericShim< _TRegistryConfig,
                                                                szDateCacheName,
                                                                szDateCacheSP,
                                                                unCACHEFLAG_DATE_CACHE_ON>
{
public:
    CacheRegConfigDateShim()
    {}

};




//******************************************************************************
//CLASS    CacheRegConfigWorldNumberingPlanShim
/*!
\brief     Date Cache Configuration Shim

\note      

\author    claudio.albuquerque
\date      04/04/2007 16:50:36
*/
//******************************************************************************
__declspec(selectany) extern const wchar_t       szWorldNumberingPlanCacheName[]	=   {L"World Numbering Plan Cache"};
__declspec(selectany) extern const wchar_t       szWorldNumberingPlanCacheSP[]		=   {REG_KEY_WORLDNUMBERINGPLAN_CACHE_SP};

template <class _TRegistryConfig>
class CacheRegConfigWorldNumberingPlanShim: public CacheRegConfigGenericShim<   _TRegistryConfig,
                                                                                szWorldNumberingPlanCacheName,
                                                                                szWorldNumberingPlanCacheSP,
                                                                                unCACHEFLAG_WORLDNUMBERINGPLAN_CACHE_ON>
{
public:
    CacheRegConfigWorldNumberingPlanShim()
    {}

};


//******************************************************************************
//CLASS    CacheRegConfigLocalNumberingPlanShim
/*!
\brief     Date Cache Configuration Shim

\note      

\author    claudio.albuquerque
\date      04/04/2007 16:50:36
*/
//******************************************************************************
__declspec(selectany) extern const wchar_t       szLocalNumberingPlanCacheName[]	=   {L"Local Numbering Plan Cache"};
__declspec(selectany) extern const wchar_t       szLocalNumberingPlanCacheSP[]		=   {REG_KEY_LOCALNUMBERINGPLAN_CACHE_SP};

template <class _TRegistryConfig>
class CacheRegConfigLocalNumberingPlanShim: public CacheRegConfigGenericShim<   _TRegistryConfig,
                                                                                szLocalNumberingPlanCacheName,
                                                                                szLocalNumberingPlanCacheSP,
                                                                                unCACHEFLAG_LOCALNUMBERINGPLAN_CACHE_ON>
{
public:
    CacheRegConfigLocalNumberingPlanShim()
    {}

};


}}; //END Namespace

#pragma warning( pop )
