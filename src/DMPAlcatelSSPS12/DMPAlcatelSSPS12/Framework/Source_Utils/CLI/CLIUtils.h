//******************************************************************************
// SRC-MODULE  : Framework - Utils
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Helpers for CLI code.
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

namespace FrameworkUtils { namespace CLI { 

#if defined(__cplusplus_cli) && defined(_MANAGED)

//******************************************************************************
//CLASS    nativeroot
/*!
\brief     Use this class to declare native "objects" that live in the GC.

\note      Example:
                struct NativePoint {
                    int x, y;
                };

                ref class R {
                    nativeroot<NativePoint> np;
                };


\author    claudio.albuquerque
\date      03/10/2007 18:59:56
*/
//******************************************************************************
    template<typename T>
    ref class nativeroot {
        T* m_T;

        !nativeroot() {
            if (m_T != nullptr) {
                delete m_T;
                m_T = nullptr;
            }
        }

        ~nativeroot() {
            this->!nativeroot();
        }
        
    public:
        nativeroot() : m_T(new T) {}

        static T* operator&(nativeroot% e) { return e.m_T; }
        static T* operator->(nativeroot% e) { return e.m_T; }
    };








#endif
}}; //END Namespace