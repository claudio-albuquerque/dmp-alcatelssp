//******************************************************************************
// SRC-MODULE  : WRPComutil.h 
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Wrapps the comutil.h, automaticly including the required libs
//
// CREATED ON  : 03/01/2007 15:14:33
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif




#ifdef UNICODE
    #ifdef DEBUG
        #pragma comment( lib, "comsuppwd.lib" )
    #else
        #pragma comment( lib, "comsuppw.lib" )    
    #endif
#else 
    #ifdef DEBUG
        #pragma comment( lib, "comsuppd.lib" )
    #else
        #pragma comment( lib, "comsupp.lib" )    
    #endif
#endif


#include <comutil.h>