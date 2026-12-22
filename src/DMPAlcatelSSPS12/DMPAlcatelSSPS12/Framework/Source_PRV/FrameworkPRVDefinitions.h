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
#include "FrameworkPRVDefHelpers.h"


namespace FrameworkPRV { namespace ServiceDefinitions {


    using namespace FrameworkService::Factory;
    using namespace FrameworkService::ServiceState;
    using namespace FrameworkService::LinearExecutionLoop;
    //using namespace FrameworkService::InstanceManager;    

    using FrameworkService::InstanceManager::TMsgTimerManager;
    using FrameworkService::InstanceManager::TMsgManager;


    //////////////////////////////////////////////////////////////////////////
    //
    // Single Type Services
    //
    //////////////////////////////////////////////////////////////////////////

//******************************************************************************
//CLASS     ServiceSingleType
/*!
 \brief     _TSrv1Traits    - Classe que implementa servico correspondente ao tipo de servico + Classe referente ao WorkItem  
            _TSrvName       - Nome do servico
            _TRegKeyStr         - Key base do registry do servico
            _TRunTimeGlobals    - Classe que tem definido as variaveis de runtime, por defeito RunTimeGlobals
 
 \note      
 
 \author    claudio.albuquerque
 \date      03/09/2007 18:14:22
*/
//******************************************************************************
template <  typename        _TSrv1Traits,       //Classe que implementa servico correspondente ao tipo de servico + Classe referente ao WorkItem        
            TCHAR const*    _TSrvName,          //Nome do servico
            TCHAR const*    _TRegKeyStr,            //Key base do registry do servico
            class _TRunTimeGlobals=RunTimeGlobals   //Classe que tem definido as variaveis de runtime, por defeito RunTimeGlobals
> 
struct ServiceSingleType 
{
private:

    //typedef typename _TSrv1Traits::ServiceData                                                                  ServiceData;
    //typedef typename _TSrv1Traits::ServiceTraits<BaseInterface>::Service                             ServiceBase;

    typedef Aggregator::TTriple<Shims::IBaseService,IServiceState, IServiceExecutionLoop>                       BaseInterface;
	typedef typename _TSrv1Traits::Service<BaseInterface>::Type										ServiceBase;

    //////////////////////////////////////////////////////////////////////////      

    typedef TServiceStateMsgLoop< TMemSrvExecLoop < Shims::TLinearBaseService<ServiceBase>,
                                                    typename _TSrv1Traits::ServiceTraits, 
                                                                _TSrv1Traits::valueFlag > >                     TimerExecLoopService;

    typedef TServiceFactorySingleType< TimerExecLoopService,_TSrvName,_TRunTimeGlobals>				            ServiceFactory;

    //typedef Aggregator::TDouble< >                 TimerMsgService;

protected:
    typedef TMsgTimerManager <  TimerExecLoopService,
                                Shims::TServiceHandler, 
                                ServiceFactory, 
                                TRegistryConfigurator<_TRegKeyStr> >                                            InstanceMsgTimer;

public:
    typedef InstanceMsgTimer              Provisioning;    

};




    //////////////////////////////////////////////////////////////////////////
    //
    // Dual Type Services
    //
    //////////////////////////////////////////////////////////////////////////



//******************************************************************************
//CLASS     ServiceDualType
/*!
 \brief     Double Type Services class definition
 
 \note     _TSrvID1                 String de identificacao da primeiro tipo de servico            
           _TSrv1Traits             Classe que implementa servico correspondente ao primeiro tipo de servico + Classe referente ao WorkItem
           _TSrvID2                 String de identificacao da segundo tipo de servico
           _TSrv2Traits             Classe que implementa servico correspondente ao segundo tipo de servico + Classe referente ao WorkItem
           _TSrvName                String com o nome do servico
           _TRegKeyStr              String com a chave base do registry do servico
           _TRunTimeGlobals         Classe que tem definido as variaveis de runtime, por defeito RunTimeGlobals
 
 \author    claudio.albuquerque
 \date      03/09/2007 19:14:11
*/
//******************************************************************************
template <  TCHAR const*    _TSrvID1,                 
            typename        _TSrv1Traits,             
            TCHAR const*    _TSrvID2,                 
            typename        _TSrv2Traits,             
            TCHAR const*    _TSrvName,                
            TCHAR const*    _TRegKeyStr,              
            class           _TRunTimeGlobals=RunTimeGlobals       
> 
struct ServiceDualType
{
private:

    //
    //  Com Loop de execucao 
    //

    typedef Aggregator::TTriple<Shims::IBaseService,IServiceState, IServiceExecutionLoop>          BaseInterface;

    typedef Shims::TLinearBaseService < typename _TSrv1Traits::Service<BaseInterface>::Type >            Service1Base;
    
    typedef Shims::TLinearBaseService < typename _TSrv2Traits::Service<BaseInterface>::Type >            Service2Base;


    typedef TServiceStateMsgLoop< TMemSrvExecLoop < Service1Base,
                                                                typename _TSrv1Traits::ServiceTraits, 
                                                                _TSrv1Traits::valueFlag 
                                                              > >                               TimerExecLoopService1;
                                                              
    
    typedef TServiceStateMsgLoop< TMemSrvExecLoop < Service2Base,
                                                                typename _TSrv2Traits::ServiceTraits, 
                                                                _TSrv2Traits::valueFlag 
                                                              > >                               TimerExecLoopService2;

    typedef TTypeFactory<_TSrvID1,TimerExecLoopService1>                                         ServiceTypeFactory1;
    typedef TTypeFactory<_TSrvID2,TimerExecLoopService2>                                         ServiceTypeFactory2;

    typedef TServiceFactoryDualType<BaseInterface,
                                    _TSrvName,
                                    ServiceTypeFactory1,
                                    ServiceTypeFactory2,
                                    _TRunTimeGlobals>                                               ServiceFactory;



   
    //
    //  Sem Loop de execucao
    //
    typedef IServiceState                                                           NoMsgBaseInterface;
    typedef typename _TSrv1Traits::Service<NoMsgBaseInterface>::Type                Service1NoMsgBase;
    typedef typename _TSrv2Traits::Service<NoMsgBaseInterface>::Type                Service2NoMsgBase;


    typedef TServiceStateNoMsgLoop<Service1NoMsgBase>                               TimerExecNoMsgLoopService1;
    typedef TServiceStateNoMsgLoop<Service2NoMsgBase>                               TimerExecNoMsgLoopService2;

    typedef TTypeFactory<_TSrvID1,TimerExecNoMsgLoopService1>                       NoMsgServiceTypeFactory1;
    typedef TTypeFactory<_TSrvID2,TimerExecNoMsgLoopService2>                       NoMsgServiceTypeFactory2;

    typedef TServiceFactoryDualType< NoMsgBaseInterface,
                                    _TSrvName,
                                    NoMsgServiceTypeFactory1,
                                    NoMsgServiceTypeFactory2,
                                    _TRunTimeGlobals>                               NoMsgServiceFactory;




protected:
    //! Normal
    typedef TMsgTimerManager <  BaseInterface,
                                Shims::TServiceHandler,
                                ServiceFactory,
                                TRegistryConfigurator<_TRegKeyStr> >                 MultiInstanceMsgTimer;

    //! Sem Loop de Execucao, ou seja nao é realizada tratamento das mensagens dwWM...
    typedef TMsgTimerManager <  NoMsgBaseInterface,
                                Shims::TServiceHandler, 
                                NoMsgServiceFactory,
                                TRegistryConfigurator<_TRegKeyStr> >                  NoMsgMultiInstanceMsgTimer;

public:
    //typedef     BaseInterface                       ProvisioningInterface;
    
    typedef     MultiInstanceMsgTimer               Provisioning;

    typedef     BaseInterface						MessageAndTimerInterface;
    typedef     NoMsgMultiInstanceMsgTimer          MessageAndTimer;

};




    //////////////////////////////////////////////////////////////////////////
    //
    // Triple Type Services
    //
    //////////////////////////////////////////////////////////////////////////

template <  
        TCHAR const*  _TSrvID1,                 //String de identificacao da primeiro tipo de servico
        typename      _TSrv1Traits,             //Classe que implementa servico correspondente ao primeiro tipo de servico + Classe referente ao WorkItem
        TCHAR const*  _TSrvID2,                 //String de identificacao da segundo tipo de servico
        typename      _TSrv2Traits,             //Classe que implementa servico correspondente ao segundo tipo de servico + Classe referente ao WorkItem
        TCHAR const*  _TSrvID3,                 //String de identificacao da terceiro tipo de servico
        typename      _TSrv3Traits,             //Classe que implementa servico correspondente ao terceiro tipo de servico + Classe referente ao WorkItem
        TCHAR const*  _TSrvName,                //Nome do servico
        TCHAR const*  _TRegKeyStr,              //Key base do registry do servico
        class _TRunTimeGlobals=RunTimeGlobals   //Classe que tem definido as variaveis de runtime, por defeito RunTimeGlobals
> 
struct ServiceTripleType 
{
private:
    typedef typename _TSrv1Traits::ServiceData                                                  ServiceData1;
    typedef typename _TSrv2Traits::ServiceData                                                  ServiceData2;
    typedef typename _TSrv3Traits::ServiceData                                                  ServiceData3;
    
    typedef Aggregator::TTriple<Shims::IBaseService,IServiceState, IServiceExecutionLoop>          BaseInterface;
    
    typedef typename _TSrv1Traits::ServiceTraits<BaseInterface>::Service                        Service1Base;
    typedef typename _TSrv2Traits::ServiceTraits<BaseInterface>::Service                        Service2Base;
    typedef typename _TSrv3Traits::ServiceTraits<BaseInterface>::Service                        Service3Base;

    //////////////////////////////////////////////////////////////////////////      


    

    typedef TServiceStateMsgLoop< TMemSrvExecLoop < Shims::TLinearBaseService<Service1Base> , 
                                                                ServiceData1,
                                                                _TSrv1Traits::valueFlag> >      TimerExecLoopService1;

    typedef TServiceStateMsgLoop< TMemSrvExecLoop < Shims::TLinearBaseService<Service2Base> , 
                                                                ServiceData2,
                                                                _TSrv2Traits::valueFlag> >      TimerExecLoopService2;

    typedef TServiceStateMsgLoop< TMemSrvExecLoop < Shims::TLinearBaseService<Service3Base> , 
                                                                ServiceData3,
                                                                _TSrv3Traits::valueFlag> >      TimerExecLoopService3;

    typedef TTypeFactory<_TSrvID1,TimerExecLoopService1>                                        ServiceTypeFactory1;
    typedef TTypeFactory<_TSrvID2,TimerExecLoopService2>                                        ServiceTypeFactory2;
    typedef TTypeFactory<_TSrvID3,TimerExecLoopService3>                                        ServiceTypeFactory3;

    typedef TServiceFactoryTripleType< BaseInterface,
                                       _TSrvName,
                                       ServiceTypeFactory1,
                                       ServiceTypeFactory2,
                                       ServiceTypeFactory3,
                                       _TRunTimeGlobals>                                           ServiceFactory;

    //typedef Aggregator::TDouble< Shims::TServiceHandler, ServiceFactory >                          TimerMsgService;


    //////////////////////////////////////////////////////////////////////////      
    //
    //  Sem Loop de execucao
    //
    typedef IServiceState                                                                                           NoMsgBaseInterface;

    typedef typename _TSrv1Traits::ServiceTraits<NoMsgBaseInterface>::Service                                       NoMsgService1Base;
    typedef typename _TSrv2Traits::ServiceTraits<NoMsgBaseInterface>::Service                                       NoMsgService2Base;
    typedef typename _TSrv3Traits::ServiceTraits<NoMsgBaseInterface>::Service                                       NoMsgService3Base;


    typedef TServiceStateNoMsgLoop<NoMsgService1Base>                                                               TimerExecNoMsgLoopService1;
    typedef TServiceStateNoMsgLoop<NoMsgService2Base>                                                               TimerExecNoMsgLoopService2;
    typedef TServiceStateNoMsgLoop<NoMsgService3Base>                                                               TimerExecNoMsgLoopService3;

    typedef TTypeFactory<_TSrvID1,TimerExecNoMsgLoopService1>                                                       NoMsgServiceTypeFactory1;
    typedef TTypeFactory<_TSrvID2,TimerExecNoMsgLoopService2>                                                       NoMsgServiceTypeFactory2;
    typedef TTypeFactory<_TSrvID3,TimerExecNoMsgLoopService3>                                                       NoMsgServiceTypeFactory3;

    typedef TServiceFactoryTripleType< NoMsgBaseInterface,
                                        _TSrvName,
                                        NoMsgServiceTypeFactory1,
                                        NoMsgServiceTypeFactory2,
                                        NoMsgServiceTypeFactory3,
                                        _TRunTimeGlobals>                                                           NoMsgServiceFactory;

//    typedef Aggregator::TDouble< Shims::TServiceHandler, NoMsgServiceFactory >                                      NoMsgTimerMsgService;


protected:
    //Normal
    typedef TMsgTimerManager <  BaseInterface,
                                Shims::TServiceHandler, 
                                ServiceFactory,
                                TRegistryConfigurator<_TRegKeyStr> >                                                MessageAndTimer;


    //Sem Loop de Execucao, ou seja nao é realizada tratamento das mensagens dwWM...
    typedef TMsgTimerManager <  NoMsgBaseInterface,
                                Shims::TServiceHandler, 
                                NoMsgServiceFactory,
                                TRegistryConfigurator<_TRegKeyStr> >                                                TimerOnly;

    typedef NoMsgBaseInterface																					    TimerOnlyInterface;

public:

    typedef     BaseInterface                       ProvisioningInterface;
    typedef     MessageAndTimer                     Provisioning;

    typedef     TimerOnlyInterface					ProvisioningJustTimerInterface;
    typedef     TimerOnly                           ProvisioningJustTimer;
};

//////////////////////////////////////////////////////////////////////////
//
// Quad Triple Type Services
//
//////////////////////////////////////////////////////////////////////////


}}; //End Namespace