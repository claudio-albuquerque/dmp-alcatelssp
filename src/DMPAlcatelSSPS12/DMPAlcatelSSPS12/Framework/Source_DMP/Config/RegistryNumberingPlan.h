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


#include "./Source_Utils/Registry/RegistryMapper.h"


namespace FrameworkDMP { namespace Config {


//Base->Cache
#define REG_KEY_NUMBERINGPLAN_COUNTRY			    _T("NumberingPlan_Country")
#define REG_KEY_NUMBERINGPLAN_LOCAL_SIZE			_T("NumberingPlan_Local_Size")
#define REG_KEY_NUMBERINGPLAN_OPERATOR				_T("NumberingPlan_Operator")
#define REG_KEY_SWITCH_MIN_SIZE				        _T("Switch_MIN_Size")


template <class _TRegistryConfig>
class RegistryNumberingPlan : public Registry::TRegistryMapper<_TRegistryConfig>
{
public:


    BEGIN_REG_MAP_KEYS(_T("General\\NumberingPlan"))
        REG_VALUE(REG_KEY_NUMBERINGPLAN_COUNTRY) 
        REG_VALUE(REG_KEY_NUMBERINGPLAN_LOCAL_SIZE)
        REG_VALUE(REG_KEY_NUMBERINGPLAN_OPERATOR)
        REG_VALUE(REG_KEY_SWITCH_MIN_SIZE)
    END_REG_MAP_KEYS

public:
    RegistryNumberingPlan (void)
    {
    }
    
    ~RegistryNumberingPlan(void)
    {

    }
};


}}; //END Namespace