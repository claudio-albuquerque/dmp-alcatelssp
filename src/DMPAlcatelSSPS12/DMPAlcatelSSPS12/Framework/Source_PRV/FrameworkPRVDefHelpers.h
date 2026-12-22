
//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Maps User Definitions of Services to Service Type Traits 
//
// CREATED ON  : 03/09/2007 17:04:10
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:    
*/

namespace FrameworkPRV { namespace ServiceDefinitions {


    using namespace FrameworkService;


    //******************************************************************************
    //CLASS     SequenceService
    /*!
    \brief     Service Single Definition Helper

    \note      _Container - vector, dqueue class of containers

    \author    claudio.albuquerque
    \date      03/09/2007 17:01:45
    */
    //******************************************************************************
    template <  template <class , class > class _Service,
                typename _Data,                                
                typename _Container=std::vector<_Data>,
				bool     _ExecuteOPInitializeBeforeGetData=true
    > 
    struct SequenceService
    {
        template <class T> 
        struct Service 
        {
            typedef _Service<T,_Container>                                     Type;
        };

        typedef struct Traits::TSingleServiceTraits<_Data,_Container>          ServiceTraits;

        enum             {valueFlag = _ExecuteOPInitializeBeforeGetData};
    };



    //******************************************************************************
    //CLASS     BulkMemService
    /*!
    \brief     Service Bulk Definition Helper

    \note      _Container - map, multimap class of containers

    \author    claudio.albuquerque
    \date      03/09/2007 16:58:34
    */
    //******************************************************************************
    template <  template <class , class > class _Service,
                typename _Key,
                typename _Data,                         
                typename _Container = std::map<_Key,vector<_Data>>,
				bool     _ExecuteOPInitializeBeforeGetData = true
    > 
    struct BulkService
    {
        template <class T> 
        struct Service 
        {
            typedef _Service<T,_Container>                                   Type;
        };

        typedef Traits::TBulkServiceTraits<_Key,_Data,_Container>            ServiceTraits;

        enum             {valueFlag = _ExecuteOPInitializeBeforeGetData};
    };



}}; //End Namespace