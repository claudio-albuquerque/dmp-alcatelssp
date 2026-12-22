//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Service Definitions
//
// CREATED ON  : 03/09/2007 17:04:10
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:    
        ServiceDefsHelpers.h
*/
#include "Source/Patterns_Aggregator.h"
//#include "FrameworkPRVDefHelpers.h"


namespace FrameworkRAW { namespace ServiceDefinitions {


    using namespace FrameworkService::Factory;
    using namespace FrameworkService::ServiceState;

    using FrameworkService::InstanceManager::TMsgTimerManager;
    using FrameworkService::InstanceManager::TMsgManager;


   

    //******************************************************************************
    //CLASS     RawServiceSingleType
    /*!
    \brief      _TService           - Classe que implementa servico correspondente ao primeiro tipo de servico
    _TSrvName           - Nome do servico
    _TRegKeyStr         - Key base do registry do servico
    _TRunTimeGlobals    - Classe que tem definido as variaveis de runtime, por defeito RunTimeGlobals

    \note      

    \author    claudio.albuquerque
    \date      03/09/2007 18:14:22
    */
    //******************************************************************************
    template <      
            class _TService,                            //Classe que implementa servico correspondente ao primeiro tipo de servico
            TCHAR const*  _TSrvName,                    //Nome do servico
            TCHAR const*  _TRegKeyStr,                  //Key base do registry do servico
            class _TRunTimeGlobals=RunTimeGlobals       //Classe que tem definido as variaveis de runtime, por defeito RunTimeGlobals
    > 
    struct RawServiceSingleType 
    {
    private:

        //Service Types
        typedef TServiceStateNoMsgLoop< _TService >                                                         NoExecLoop_Service;
        typedef TServiceStateMsgLoop< _TService >                                                           ExecLoop_Service;

        // Type Pure-Raw
        // Factory for Service Type - TimerNoExecLoopService
        typedef TServiceFactorySingleType< NoExecLoop_Service,_TSrvName,_TRunTimeGlobals>			        NoExecLoop_ServiceFactory;


        // Type Controled-Raw
        // Factory for Service Type - TimerExecLoopService
        typedef TServiceFactorySingleType< ExecLoop_Service, _TSrvName, _TRunTimeGlobals>			        ExecLoop_ServiceFactory;


    public:

        // Type Pure-Raw
        // Normal com flow de mensagens de gestao
        typedef TMsgTimerManager <  NoExecLoop_Service,
            Shims::TServiceHandler, 
            NoExecLoop_ServiceFactory,
            TRegistryConfigurator<_TRegKeyStr> >		    MessageAndTimer;

        typedef TMsgManager <   NoExecLoop_Service,
            Shims::TServiceHandler, 
            NoExecLoop_ServiceFactory,
            TRegistryConfigurator<_TRegKeyStr> >                Message;


        // Type Controled-Raw
        // Normal com controle de mensagens de gestao
        typedef TMsgTimerManager <  ExecLoop_Service,
            Shims::TServiceHandler, 
            ExecLoop_ServiceFactory,
            TRegistryConfigurator<_TRegKeyStr> >		    ManagedMessageAndTimer;


        typedef TMsgManager <   ExecLoop_Service,
            Shims::TServiceHandler, 
            ExecLoop_ServiceFactory,
            TRegistryConfigurator<_TRegKeyStr> >                 ManagedMessage;


    };


}}; //End Namespace