

//******************************************************************************
// SRC-MODULE  : WRPfastformat.h
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Wrapps the stlsoft fastformat library
//
// CREATED ON  : 03/01/2007 15:14:33
//******************************************************************************

#pragma once

#ifndef USE_STLSOFT_FASTFORMAT
    #pragma message ("USE_STLSOFT_FASTFORMAT not defined global initialization not automatic")
#endif

#pragma warning( push )

#include <fastformat/implicit_link.h>
#include <fastformat/fastformat.hpp>

#include <stlsoft/shims/access/string.hpp>
#include <stlsoft/shims/access/string/std/time.hpp>
#include <comstl/shims/access/string/guid.hpp>
#include <comstl/shims/access/string/variant.hpp>
#include <mfcstl/shims/access/string/cstring.hpp>

#pragma warning( pop)


/*

Sample Code:


    namespace ff = ::fastformat;
    {
        stlsoft::simple_string      s;

        GUID            guid;
        VARIANT         var;

        var.vt = VT_I4;

        ff::fmt(s, "Param #1: {{{0}}; param #2: {1}; param #1 again: {0}", guid, var);

        fprintf(stdout, "Result: %.*s\n", int(s.size()), s.c_str());
    }


    ::puts("to std::string; passing time argument");
    {       

        std::string     s;
        time_t          t   =   ::time(NULL);
        struct tm       *tm =   ::gmtime(&t);

        ff::fmt(s, "Param #1: {0}; param #2: {1}; param #1 again: {0}", tm, "def");

        fprintf(stdout, "Result: %.*s\n", int(s.size()), s.c_str());
    }


*/