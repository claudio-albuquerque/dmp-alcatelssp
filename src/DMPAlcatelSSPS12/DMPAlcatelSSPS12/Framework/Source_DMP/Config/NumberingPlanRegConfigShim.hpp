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
#endif

#pragma warning( push )
#pragma warning( disable : 4290 )   //C++ exception specification ignored except to indicate a function is not __declspec(nothrow)

/*! Direct Dependencies:
    RegistryNumberingPlan.h
    ./Source/TException.h
*/


#include "RegistryNumberingPlan.h"
#include "./Source/TException.h"




#include "NumberingPlanRegConfigShim.hpp.tmh"


namespace FrameworkDMP { namespace Config {


    

//******************************************************************************
//CLASS     NumberingPlanRegConfigShim
/*!
 \brief     Numbering Plan Registry Configuration Shim
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/04/2007 16:08:58
*/
//******************************************************************************
template <class _TRegistryConfig>
class NumberingPlanRegConfigShim
{
public:
    NumberingPlanRegConfigShim()
    {
        m_cReg.Initialize();
    }

    ~NumberingPlanRegConfigShim()
    {        
    }

    bool get_CountryCode(stringT& str_country_code) const
    {
        if (m_cReg.GetValue(REG_KEY_NUMBERINGPLAN_COUNTRY,str_country_code)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!", REG_KEY_NUMBERINGPLAN_COUNTRY);
            return false;
        }

        return true;
    }

    stringT get_CountryCode() const throw(Exceptions::TExitException)
    {
        stringT strCountryCode;

        if (false == get_CountryCode(strCountryCode)) {
            throw Exceptions::TExitException();
        }

        return strCountryCode;
    }

    
    bool get_NumberingSize(DWORD& un_numbering_size) const
    {
        if (m_cReg.GetValue(REG_KEY_NUMBERINGPLAN_LOCAL_SIZE,un_numbering_size)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!",REG_KEY_NUMBERINGPLAN_LOCAL_SIZE );
            return false;
        }

        return true;
    }



    uint32_t get_NumberingSize() const throw(Exceptions::TExitException) 
    {
        DWORD unNumberingSize;

        if (get_NumberingSize(unNumberingSize) == false) {
            throw Exceptions::TExitException();
        }

        return unNumberingSize;
    }
    

    bool get_OperatorCode(stringT& str_operator_code) const
    {
        if (m_cReg.GetValue(REG_KEY_NUMBERINGPLAN_OPERATOR,str_operator_code)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!", REG_KEY_NUMBERINGPLAN_OPERATOR);
            return false;
        }

        return true;
    }

    stringT get_OperatorCode() const throw(Exceptions::TExitException)
    {
        stringT   strCountryCode;

        if (false == get_OperatorCode(strCountryCode) ) {
            throw Exceptions::TExitException();
        }

        return strCountryCode;
    }


    bool get_SwitchMINSize(DWORD& un_switch_min_size) const
    {
        if (m_cReg.GetValue(REG_KEY_SWITCH_MIN_SIZE,un_switch_min_size)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!",REG_KEY_SWITCH_MIN_SIZE );
            return false;
        }

        return true;
    }

    uint32_t get_SwitchMINSize() const throw(Exceptions::TExitException) 
    {
        DWORD unSwitchMINSize;

        if (get_SwitchMINSize(unSwitchMINSize) == false) {
            throw Exceptions::TExitException();
        }

        return unSwitchMINSize;
    }



protected:
    RegistryNumberingPlan<_TRegistryConfig>  m_cReg;
};



}}; //END Namespace

#pragma warning( pop )