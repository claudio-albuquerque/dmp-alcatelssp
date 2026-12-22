//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : CDR Fields Generic Policies
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
    <oledb.h>
*/

#include <oledb.h>


namespace FrameworkDMP { namespace CDR { namespace Policy {

    
    struct StdValidNumbers
    {
        //
        //  Valid 
        //
        template<class T>
        struct ValidNumber
        {};

        template<>
        struct ValidNumber<DBSTATUS>
        {
            enum 
            {
                Value = DBSTATUS_S_OK
            };
        };


    };

    struct StdInvalidNumbers
    {
        template<class T>
        struct InvalidNumber
        {
            enum 
            {
                Value = 0
            };
        };

        template<>
        struct InvalidNumber<DBSTATUS>
        {
            enum 
            {
                Value = DBSTATUS_S_ISNULL
            };
        };

        template<>
        struct InvalidNumber<TCHAR const*>
        {
            static const TCHAR*     Value;
        };
        // TODO !!!!
        //template<class T> const TCHAR* InvalidNumber<TCHAR const*>::Value = 0;

        template<>
        struct InvalidNumber<void>
        {
            enum 
            {
                Value = 0
            };
        };

    };

    struct StdNoValidation
    {

        //
        // Do Nothing Validation Implementation
        //

        template<typename _TArg>
        static bool Valid(const _TArg&)             
        {
            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg&, const _TArg&)
        {
            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg&, const _TArg&, const _TArg&)
        {
            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg&, const _TArg&, const _TArg&, const _TArg&)
        {
            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg&,const _TArg&, const _TArg&, const _TArg&, const _TArg&)
        {
            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg&,const _TArg&, const _TArg&, const _TArg&, const _TArg&, const _TArg&)
        {
            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg&,const _TArg&, const _TArg&, const _TArg&, const _TArg&, const _TArg&,const _TArg&)
        {
            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg&,const _TArg&, const _TArg&, const _TArg&, const _TArg&, const _TArg&,const _TArg&,const _TArg&)
        {
            return true;
        };

        template<typename _TArg>
        static bool Valid(const _TArg&,const _TArg&, const _TArg&, const _TArg&, const _TArg&, const _TArg&,
                          const _TArg&,const _TArg&, const _TArg&, const _TArg&, const _TArg&, const _TArg&)
        {
            return true;
        };


        /*
         In case of necessity of different types for each parameter validation
        template<typename _TArg>
        static bool Valid(const _TArg1&,const _TArg2&, const _TArg3&, const _TArg4&, const _TArg5&, const _TArg6&)
        {
            return true;
        };
        */
    };
    

    struct NoValidation: public StdInvalidNumbers,
                         public StdValidNumbers,
                         public StdNoValidation
    {
        typedef DBSTATUS    status_value_type;
    };

}}}; // End Namespace