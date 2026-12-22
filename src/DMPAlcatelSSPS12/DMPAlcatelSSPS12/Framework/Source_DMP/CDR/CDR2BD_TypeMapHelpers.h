//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Type Map Helpers
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
    stlsoft/util/true_typedef.hpp
    ./Source/Patterns_Types.h
*/

#include <stlsoft/util/true_typedef.hpp>

#include "Source/Patterns_Types.h"


using FrameworkPatterns::Types::FirstType;
using FrameworkPatterns::Types::SecondType;

#define CDR2BD_TYPE_MAP_EX(_MTNAME, _MCDR,_MBD)    typename FrameworkPatterns::Types::DualTypeMap< _MTNAME,  _MCDR, _MBD>::value_type
#define CDR2BD_TYPE_MAP(_MTNAME,_MCDR)             typename FrameworkPatterns::Types::DualTypeMap< _MTNAME,  _MCDR, _MCDR::db_value_type>::value_type


#define CDR2BD_TRUE_TYPE_MAP(_MCDR_TYPE, _MNAME)         CDR2BD_TTYPE_MAP_EX(_MCDR_TYPE, _MCDR_TYPE::db_value_type, _MNAME)

#define CDR2BD_TRUE_TYPE_MAP_EX(_MCDR_TYPE, _MBD_TYPE, _MNAME)                                      \
    STLSOFT_GEN_OPAQUE(opaque_cdr_##_MNAME)                                                         \
    STLSOFT_GEN_OPAQUE(opaque_db_##_MNAME)                                                          \
    typedef stlsoft::true_typedef < _MCDR_TYPE, opaque_cdr_##_MNAME>    tt_cdr_##_MNAME;            \
    typedef stlsoft::true_typedef < _MBD_TYPE, opaque_db_##_MNAME>      tt_db_##_MNAME;             \
                                                                                                    \
    inline void operator >> (tt_cdr_##_MNAME& ref_cdr, tt_db_##_MNAME& ref_bd)                      \
    {                                                                                               \
        _MCDR_TYPE& ref = ref_cdr.base_type_value();                                                \
                                                                                                    \
        ref.Get(ref_bd.base_type_value());                                                          \
    }



