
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
"Source/TypeTraits.h"

"Source_DMP/WorkManager/CDRWorkItem.h"
"Source_DMP/WorkManager/WorkItemManager.h"

"Source_DMP/Workers/CDRDecoder.hpp"
"Source_DMP/Workers/CDRDecoderConfigData.h"

"Source_DMP/Workers/CDRFinalizer.hpp"
"Source_DMP/Workers/CDRFinalizerConfigData.h"
*/

#include "Source/TypeTraits.h"

#include "Source_DMP/WorkManager/CDRWorkItem.h"
#include "Source_DMP/WorkManager/WorkItemManager.h"

#include "Source_DMP/Workers/CDRDecoder.hpp"
#include "Source_DMP/Workers/CDRDecoderConfigData.h"

#include "Source_DMP/Workers/CDRFastRowsetFinalizer.hpp"
#include "Source_DMP/Workers/CDRFinalizerConfigData.h"


namespace FrameworkDMP { namespace ServiceDefinitions {


    using namespace FrameworkService;


    //******************************************************************************
    //CLASS    TwoStageDMPService
    /*!
    \brief     Service Single Definition Helper

    \note      _Container - vector, dqueue class of containers

    \author    claudio.albuquerque
    \date      03/09/2007 17:01:45
    */
    //******************************************************************************
    template <  template <typename , typename > class _Service,                                                                                 //Servico
                typename _FirstStageWorker,                                                                                                     //First Stage Worker
                typename _SecondStageWorker,                                                                                                    //Second Stage Worker                
                template <typename , typename, typename > class  _DecoderWorker             = Decoder::CDRDecoder,                              //Decoder Implementation
                template <typename , typename, typename > class  _FinalizerWorker           = Finalizer::CDRFastRowsetFinalizer,                //Finalizer Implementation
                typename _FirstStageWorkerConfig                                            = Decoder::CDRDecoderConfigData,
                typename _SecondStageWorkerConfig                                           = Finalizer::CDRFinalizerConfigData,  
                typename _WorkItem                                                          = WorkManager::CDRWorkItem,                         //WorkItem
                typename _WorkItemManager                                                   = WorkManager::TWorkItemPoolManager<_WorkItem>,
                bool     _ExecOPInitBeforeGetData                                           = true,
                typename _Container                                                         = std::vector<_WorkItem>
    > 
    struct TwoStageDMPService
    {
        //helpers to allow a simple way to solve the dependencies of the definitions

        template <class T> 
        struct Service 
        {
            typedef _Service<T,_Container>                                                    Type;
        };

        typedef typename        _WorkItem                                                      WorkItem;        
        typedef typename        _WorkItemManager                                               WorkItemManager;



        typedef Traits::TStageWorkerServiceTraits<WorkItemManager,_FirstStageWorkerConfig>      FirstStageWorkerTraits;
        typedef Traits::TStageWorkerServiceTraits<WorkItemManager,_SecondStageWorkerConfig>     SecondStageWorkerTraits;


        typedef typename _DecoderWorker < _FirstStageWorker, WorkItem, typename FirstStageWorkerTraits>         DecoderWorker;

        typedef typename _FinalizerWorker < _SecondStageWorker, WorkItem, typename SecondStageWorkerTraits>     FinalizerWorker;



        typedef Traits::TTwoStageParallelServiceTraits<WorkItem,
            _Container,
            WorkItemManager,
            DecoderWorker,
            _FirstStageWorkerConfig,
            FinalizerWorker,
            _SecondStageWorkerConfig>               ServiceTraits;





        enum             {valueOpInitializeBeforeGetWorkerFlag = _ExecOPInitBeforeGetData};

    };



}}; //End Namespace