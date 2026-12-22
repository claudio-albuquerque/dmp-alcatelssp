//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Generic NoOp Functor
//
// CREATED ON  : 04/03/2007 11:42:32
//******************************************************************************


#pragma once 


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
*/

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

namespace FrameworkUtils { namespace Policies { namespace Functor {

    struct NoOperation
    {
        template <class T>
        inline void operator()(T&) const {  return; };
    };


}}} //End Namespace