//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Traits Definition
//
// CREATED ON  : 03/01/2007 15:14:33
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
        <vector>
        Source_Utils/Syncronization/SyncronizationData.h
*/

#include <vector>
#include "Source_Utils/Syncronization/SyncronizationData.h"

namespace FrameworkService { namespace Traits {
 
        

//******************************************************************************
//CLASS    TTypeTraits 
/*!
 \brief     Defines the type traits for any type
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/09/2007 16:45:07
*/
//******************************************************************************
    template <  typename _Type  >
    struct TTypeTraits
    {
        typedef typename _Type                           Value;
        typedef typename _Type*                          Ptr;
        typedef typename _Type&                          Ref;
    };


    

//******************************************************************************
//CLASS     TGenericServiceTraits
/*!
 \brief     Defines a generic service traits (Service + Data)
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/09/2007 16:43:37
*/
//******************************************************************************
    template < typename _TServiceData > 
    struct TGenericServiceTraits
    {        
        typedef typename _TServiceData                                     ServiceData;
    };


//******************************************************************************
//CLASS     TSingleServiceTraits
/*!
 \brief     Defines a single execution service traits 
 
 \note      _TServiceDataContainer - Not using Template Template Parameters because of Template Argument Matching
 
 \author    claudio.albuquerque
 \date      03/09/2007 16:45:40
*/
//******************************************************************************
    template <  typename _TServiceData,                         
                typename _TStdDataContainer=std::vector<_TServiceData>
    > 
    struct TSingleServiceTraits : public TGenericServiceTraits<_TServiceData>
    {
        typedef typename _TStdDataContainer                                ServiceContainer;
    };


   
//******************************************************************************
//CLASS     TBulkServiceTraits
/*!
 \brief     Defines a bulk execution service traits
 
 \note      _TServiceDataContainer - Not using Template Template Parameters because of Template Argument Matching
 
 \author    claudio.albuquerque
 \date      03/09/2007 16:54:37
*/
//******************************************************************************
    template <  typename _TServiceKey,
                typename _TServiceData,
                typename _TStdDataContainer=std::map<_TServiceKey,_TServiceData>
    > 
    struct TBulkServiceTraits : public TGenericServiceTraits<_TServiceData>
    {

        typedef typename    _TServiceKey                                  ServiceKey;        
        typedef typename    _TStdDataContainer                            ServiceContainer;
    };





//******************************************************************************
//CLASS     TMultiServiceTraits
/*!
 \brief     Defines a multi service execution service traits 
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/09/2007 16:55:11
*/
//******************************************************************************

    template <  typename _TWorkItemManager,
                typename _TStageWorkerConfig                
    > struct TStageWorkerServiceTraits 
    {       
        typedef     typename    _TStageWorkerConfig                             Config;

        typedef     FrameworkUtils::Synchronization::TMRSWSharedData<Config>    SharedConfig;

        typedef std::pair<const SharedConfig*, _TWorkItemManager*>              InitConfig;

    };


    template <  typename _TServiceData,
                typename _TServiceDataContainer,
                typename _TWorkItemManager,
                typename _TFirstStageWorker,
                typename _TFirstStageWorkerConfig,
                typename _TSecondStageWorker,
                typename _TSecondStageWorkerConfig
    > struct TTwoStageParallelServiceTraits : public TGenericServiceTraits<_TServiceData>
    {

        typedef     typename    _TServiceDataContainer                                          ServiceContainer;

        typedef     typename    _TWorkItemManager                                               WorkItemManager;

        typedef     typename    _TFirstStageWorker                                              FirstStageWorker;
        typedef     typename    _TSecondStageWorker                                             SecondStageWorker;
                
        typedef TStageWorkerServiceTraits<WorkItemManager, _TFirstStageWorkerConfig>            FirstStageTraits;
        typedef TStageWorkerServiceTraits<WorkItemManager, _TSecondStageWorkerConfig>           SecondStageTraits;

    };



}}; //End Namespace