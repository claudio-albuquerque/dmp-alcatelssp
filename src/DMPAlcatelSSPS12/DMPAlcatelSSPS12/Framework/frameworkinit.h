//******************************************************************************
// SRC-MODULE  : Framework - Initialzation
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     :  Aglomerate of all Global Initializations that need to be done regarding the Framework.
//
// CREATED ON  : 03/30/2007 12:57:58
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#if defined (FRAMEWORKDMP_SINGLETON_CACHE_ALL) || defined (FRAMEWORKDMP_SINGLETON_CACHE_REGISTRYSHIMS) || \
    defined (FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER) || defined (FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN) || \
    defined (FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN) || defined (FRAMEWORKDMP_SINGLETON_CACHE_DATE)

    #define INIT_FRAMEWORK_DMP_SINGLETONS
    
#endif


#ifdef INIT_FRAMEWORK_DMP_SINGLETONS
    #include "Source_DMP/FrameworkDMPSingletons.hpp"
#endif

class framework_initialization
{

#ifdef INIT_FRAMEWORK_DMP_SINGLETONS
    FrameworkSingleton::ScopedDMPSingletons		DMPSingletonsInit;
#endif
   

public:
    framework_initialization()
    {        
   
#ifdef USE_STLSOFT_FASTFORMAT
        ::fastformat::init();
#endif

        return;

    }

    ~framework_initialization()
    {
#ifdef USE_STLSOFT_FASTFORMAT
        ::fastformat::uninit();
#endif
    }
};
