//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : CDR Clear Fields Policies
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
    CDR_GenericPolicies.h
*/

#include "CDR_GenericPolicies.h"



namespace FrameworkDMP { namespace CDR { namespace Policy {

    using FrameworkDMP::CDR::Policy::StdInvalidNumbers;
    using FrameworkDMP::CDR::Policy::StdValidNumbers;

    template <class _TDerived>
    struct StdClearValue
    {
        static bool Valid(const uint8_t& nVal1,const uint8_t& nVal2)
        {
            return _TDerived::Valid(nVal1) && _TDerived::Valid(nVal2);
        };

        static bool Valid(const uint8_t& nVal1,const uint8_t& nVal2, const uint8_t& nVal3)
        {
            return _TDerived::Valid(nVal1) && _TDerived::Valid(nVal2) && _TDerived::Valid(nVal3);
        };

        static bool Valid(const uint8_t& nVal1,const uint8_t& nVal2, const uint8_t& nVal3, const uint8_t& nVal4)
        {
            return _TDerived::Valid(nVal1) && _TDerived::Valid(nVal2) && _TDerived::Valid(nVal3) && _TDerived::Valid(nVal4);
        };

        static bool Valid(const uint8_t& nVal1,const uint8_t& nVal2, const uint8_t& nVal3, const uint8_t& nVal4, const uint8_t& nVal5)
        {
            return _TDerived::Valid(nVal1) && _TDerived::Valid(nVal2) && _TDerived::Valid(nVal3) && _TDerived::Valid(nVal4) && _TDerived::Valid(nVal5);
        };

        static bool Valid(const uint8_t& nVal1,const uint8_t& nVal2, const uint8_t& nVal3, const uint8_t& nVal4, const uint8_t& nVal5, const uint8_t& nVal6)
        {
            return _TDerived::Valid(nVal1) && _TDerived::Valid(nVal2) && _TDerived::Valid(nVal3) && _TDerived::Valid(nVal4) && _TDerived::Valid(nVal5) && _TDerived::Valid(nVal6);
        };
    };

    struct ClearFValue: public StdInvalidNumbers,
                        public StdValidNumbers,
                        public StdClearValue<ClearFValue>
    {

        using StdClearValue<ClearFValue>::Valid;


        typedef DBSTATUS    status_value_type;

        static const uint8_t     InvalidNumberValue = 0;

        static bool Valid(const BYTE &nVal)   
        {
            return nVal != 0xf;
        };

       
        
    };

    struct ClearBValue: public StdInvalidNumbers,
                        public StdValidNumbers,
                        public StdClearValue<ClearBValue>

    {
        using StdClearValue<ClearBValue>::Valid;

        typedef DBSTATUS    status_value_type;

        static const uint8_t     InvalidNumberValue = 0;

        static bool Valid(const BYTE &nVal)   
        {
            return nVal != 0xb;
        };
    };

    struct ClearCCValue: public StdInvalidNumbers,
                         public StdValidNumbers,
                         public StdClearValue<ClearCCValue>

    {
        using StdClearValue<ClearCCValue>::Valid;


        typedef DBSTATUS    status_value_type;

        static const uint8_t     InvalidNumberValue = 0;

        static bool Valid(const BYTE &nVal)   
        {
            return nVal != 0xCC;
        };


    };

    struct ClearEEValue: public StdInvalidNumbers,
                         public StdValidNumbers,
                         public StdClearValue<ClearEEValue>

    {
        using StdClearValue<ClearEEValue>::Valid;


        typedef DBSTATUS    status_value_type;

        static const uint8_t     InvalidNumberValue = 0;

        static bool Valid(const BYTE &nVal)   
        {
            return nVal != 0xEE;
        };

    };

    struct ClearEValue: public StdInvalidNumbers,
                        public StdValidNumbers,
                        public StdClearValue<ClearEValue>

    {
        using StdClearValue<ClearEValue>::Valid;
    
        typedef DBSTATUS    status_value_type;

        static const uint8_t     InvalidNumberValue = 0;

        static bool Valid(const BYTE &nVal)   
        {
            return nVal != 0xE;
        };


    };


}}}; // End Namespace