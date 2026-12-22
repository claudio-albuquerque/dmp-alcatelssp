//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Registry Cache Config 
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    RegistryMapper.h
*/


#include "Source_Utils/Registry/RegistryMapper.h"


namespace FrameworkDMP { namespace Cache {


//Base->Cache
#define REG_KEY_CACHE_RENEW_SCHEDULE			    _T("RenewCacheSCHEDULE")
#define REG_KEY_CACHE_RENEW_STARTTIME			    _T("RenewCacheStartTime")
#define REG_KEY_CACHE_DBCONNECTION					_T("DBConnection")
#define REG_KEY_PHONENUMBER_CACHE_SP				_T("PhoneNumberCacheSP")
#define REG_KEY_NUMBERINGPLAN_CACHE_SP				_T("PlanoNumeracaoCacheSP")
#define REG_KEY_DATE_CACHE_SP						_T("DateCacheSP")
#define REG_KEY_CACHE_FLAG                          _T("CacheFlag")
#define REG_KEY_WORLDNUMBERINGPLAN_CACHE_SP			_T("WorldNumberingPlanSP")
#define REG_KEY_LOCALNUMBERINGPLAN_CACHE_SP			_T("LocalNumberingPlanSP")


template <class _TRegistryConfig>
class RegistryCache : public Registry::TRegistryMapper<_TRegistryConfig>
{
public:


    BEGIN_REG_MAP_KEYS(_T("General\\Cache"))
        REG_VALUE(REG_KEY_CACHE_RENEW_SCHEDULE) 
        ENCRYPTED_REG_VALUE(REG_KEY_CACHE_DBCONNECTION)
        REG_VALUE(REG_KEY_DATE_CACHE_SP)
        REG_VALUE(REG_KEY_PHONENUMBER_CACHE_SP)
        REG_VALUE(REG_KEY_CACHE_RENEW_STARTTIME)
        REG_VALUE(REG_KEY_CACHE_FLAG)
        REG_VALUE(REG_KEY_NUMBERINGPLAN_CACHE_SP)
        REG_VALUE(REG_KEY_WORLDNUMBERINGPLAN_CACHE_SP)
        REG_VALUE(REG_KEY_LOCALNUMBERINGPLAN_CACHE_SP)
    END_REG_MAP_KEYS

public:
    RegistryCache ()
    {
    }
    
    ~RegistryCache(void)
    {

    }
};


}}; //END Namespace