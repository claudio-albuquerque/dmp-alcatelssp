
//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Patterns Implementation - Aggregator
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#define DUAL_TYPE_DEFINITION_INCLUDED


/*! Direct Dependencies:        
*/


namespace FrameworkPatterns { namespace Types {

    static const int NoneType       =   0;
    static const int FirstType      =   1;
    static const int SecondType     =   2;

    template <int _TUseType, typename _FType, typename _SType>
    struct DualTypeMap
    {
    };

    template <typename _FType, typename _SType>
    struct DualTypeMap<FirstType, _FType, _SType>
    {
        typedef     _FType      value_type;
    };

    template <typename _FType, typename _SType>
    struct DualTypeMap<SecondType, _FType, _SType>
    {
        typedef     _SType      value_type;
    };


}};