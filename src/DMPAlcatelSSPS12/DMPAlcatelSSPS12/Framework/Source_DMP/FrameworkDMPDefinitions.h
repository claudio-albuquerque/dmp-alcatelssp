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
        ../Source/Patterns_Aggregator.h
        ../Source/DualStageParallelSrvExec.hpp
*/

#include "../Source/Patterns_Aggregator.h"
#include "../Source/TwoStageParallelSrvExec.hpp"

#include "FrameworkDMPDefHelpers.h"


namespace FrameworkDMP { namespace ServiceDefinitions {


    using namespace FrameworkService::Factory;
    using namespace FrameworkService::ServiceState;
    using namespace FrameworkService::LinearExecutionLoop;



typedef Aggregator::TPenta< Shims::IBaseService,
                                ServiceState::IServiceState, 
                                ParallelExecutionLoop::IParallelSrvExecLoop,
                                ParallelExecutionLoop::IWorkloadManager,
                                ParallelExecutionLoop::IDualWorkers>                                        IServiceBase;


interface IServiceType
{
    virtual IServiceBase* CreateService(uint32_t un_srv_id,const stringT& rstr_id, const stringT& rstr_instance) = 0;
    virtual void DeleteService(uint32_t un_srv_id,IServiceBase* p_service) = 0 ;
    virtual stringT getSchedulerKey() const = 0;
    virtual stringT getInstanceType() const = 0;
};


//******************************************************************************
//CLASS     ServiceType
/*!
\brief     _TSrv1Traits    - Classe que implementa servico correspondente ao tipo de servico + Classe referente ao WorkItem  
_TSrvName           - Nome do servico
_TRegKeyStr         - Key base do registry do servico
_TRunTimeGlobals    - Classe que tem definido as variaveis de runtime, por defeito RunTimeGlobals

\note      

\author    claudio.albuquerque
\date      03/09/2007 18:14:22
*/
//******************************************************************************
template <  TCHAR const*    _TSrvID1,                 
            typename        _TSrv1Traits,                   
            TCHAR const*    _TSrvName,                
            TCHAR const*    _TRegSchedulerKey,
            class           _TRunTimeGlobals=RunTimeGlobals 
> 
struct ServiceType: public IServiceType
{

public:
    typedef IServiceBase                                       service_base_interface;



private:
    typedef typename _TSrv1Traits::Service<service_base_interface>::Type                                             Srv1Base;

    //! Use public derivation instead of typedef to solve Compiler Warning (level 1) C4503
    struct Srv1Traits: public _TSrv1Traits::ServiceTraits
    {};

    //! Use public derivation instead of typedef to solve Compiler Warning (level 1) C4503


    struct DualStage : public
        TServiceStateMsgLoop< 
            ParallelExecutionLoop::TTwoStagePool<  Shims::TParallelBaseService <Srv1Base>,
                                                    typename Srv1Traits, 
                                                    _TSrv1Traits::valueOpInitializeBeforeGetWorkerFlag>>                                            
    {};
    
    typedef TServiceFactory< DualStage ,_TSrvName,_TRunTimeGlobals>               ServiceFactory;

public:

    //typename service_base_interface CreateSpecificService(uint32_t un_srv_id,const CString& rstr_id, const CString& rstr_instance)
    typename service_base_interface* CreateService(uint32_t un_srv_id,const stringT& rstr_id, const stringT& rstr_instance)
    {        
        return ServiceFactory::CreateSpecificService(un_srv_id,rstr_id,rstr_instance);
    }

    //static void DeleteSpecificService(DWORD dw_srv_id,typename ServiceTypeTraits::Ptr p_service)
    void DeleteService(uint32_t un_srv_id,typename service_base_interface* p_service)
    {
        DualStage* pOriginal = dynamic_cast<DualStage*> (p_service);

        ServiceFactory::DeleteSpecificService(un_srv_id,pOriginal);
    }

    stringT getSchedulerKey() const
    {
        return stringT(_TRegSchedulerKey);
    }

    stringT getInstanceType() const
    {
        return stringT(_TSrvID1);
    }    

};

}}; //End Namespace