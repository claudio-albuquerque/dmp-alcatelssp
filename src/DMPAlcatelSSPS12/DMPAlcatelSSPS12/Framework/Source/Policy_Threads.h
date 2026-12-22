//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Policy for Threads
//
// CREATED ON  : 03/23/2007 16:01:28
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif



namespace FrameworkUtils { namespace Policies { namespace Threads {

    class NoInitThreadPolicy
    {
    public:
        template <typename _ThreadParam>
        static void Initialize(typename _ThreadParam *psThreadFunc)
        {
            return;
        }

        static void Finalize()
        {
            return;
        }
    };


   
    //////////////////////////////////////////////////////////////////////////
    //
    //  DualThreadPolicy
    //
    //////////////////////////////////////////////////////////////////////////
    template < class T1, class T2>
    struct DualThreadPolicy
    {
        static void Initialize(void)
        {
            T1::Initialize();
            T2::Initialize();
        }

        static void Finalize(void)
        {
            T2::Finalize();
            T1::Finalize();
            
        }
    };



}}}; //END NAMESPACE