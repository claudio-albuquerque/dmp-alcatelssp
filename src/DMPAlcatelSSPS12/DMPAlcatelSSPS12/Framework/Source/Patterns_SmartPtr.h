
//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Smart Pointers Definitions
//
// CREATED ON  : 03/07/2007 17:40:33
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
    "./loki/SmartPtr.h"
*/

#include "./loki/SmartPtr.h"

namespace FrameworkPatterns { namespace SmartPointers {

    #using namespace Loki;


    template <typename T>
    struct RefCountedPtr
    {
        typedef SmartPtr
            <
            T,
            RefCounted,
            DisallowConversion,
            AssertCheck,
            DefaultSPStorage,
            LOKI_DEFAULT_CONSTNESS
            >
            Type;
    };


    template <typename T>
    struct RefCountedMTPtr
    {
        typedef SmartPtr
            <
            T,
            RefCountedMTAdj<ThreadingModel>::RefCountedMT,
            DisallowConversion,
            AssertCheck,
            DefaultSPStorage,
            LOKI_DEFAULT_CONSTNESS
            >
            Type;
    };


    template <typename T>
    struct COMRefCountedPtr
    {
        typedef SmartPtr
            <
            T,
            COMRefCounted,
            DisallowConversion,
            AssertCheck,
            DefaultSPStorage,
            LOKI_DEFAULT_CONSTNESS
            >
            Type;
    };


    template <typename T>
    struct DeepCopyPtr
    {
        typedef SmartPtr
            <
            T,
            DeepCopy,
            DisallowConversion,
            AssertCheck,
            DefaultSPStorage,
            LOKI_DEFAULT_CONSTNESS
            >
            Type;
    };



    template <typename T>
    struct RefLinkedPtr
    {
        typedef SmartPtr
            <
            T,
            RefLinked,
            DisallowConversion,
            AssertCheck,
            DefaultSPStorage,
            LOKI_DEFAULT_CONSTNESS
            >
            Type;
    };


    template <typename T>
    struct DestructiveCopyPtr
    {
        typedef SmartPtr
            <
            T,
            DestructiveCopy,
            DisallowConversion,
            AssertCheck,
            DefaultSPStorage,
            LOKI_DEFAULT_CONSTNESS
            >
            Type;
    };


    template <typename T>
    struct NoCopyPtr
    {
        typedef SmartPtr
            <
            T,
            NoCopy,
            DisallowConversion,
            AssertCheck,
            DefaultSPStorage,
            LOKI_DEFAULT_CONSTNESS
            >
            Type;
    };


}}; //End Namespace