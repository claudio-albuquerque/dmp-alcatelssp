//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Implementation of Parallel Execution Loops
//
// CREATED ON  : 03/07/2007 17:40:33
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#pragma warning (push)
#pragma warning (disable:4503)

/*! Direct Dependencies:
        Loki/ScopeGuard.h
        Source_Utils/Threads/ThreadPoolEx.h
*/
#include "Loki/ScopeGuard.h"
#include "Source_Utils/Threads/ThreadPoolEx.h"

//TraceLog Message Definition
#include "TwoStageParallelSrvExec.hpp.tmh"

#define THREADPOOL_STARTUP_QUANTITY     (1)

namespace FrameworkService { namespace ParallelExecutionLoop {

       
    //
    // Interfaces
    //    
    
    //////////////////////////////////////////////////////////////////////////
    /*! 
        IParallelSrvExecLoop Interface Definition
    */
    class IParallelSrvExecLoop
    {
    public:        

        virtual bool Run()=0;        
    };

    //////////////////////////////////////////////////////////////////////////
    /*! 
        IWorkloadManager Interface Definition
    */
    class IWorkloadManager
    {
    public:
        virtual uint32_t    GetWorkGroupItemsInQueue(void) = 0;

        virtual uint32_t    GetWorkItemsInFirstQueue(void) = 0;

        virtual uint32_t    GetWorkItemsInSecondQueue(void) = 0;

    };

    //////////////////////////////////////////////////////////////////////////
    /*! 
        IDualWorkers Interface Definition
    */
    class IDualWorkers
    {
    public:
        virtual HRESULT    SetFirstWorkerPoolSize(sint32_t n_thread_pool) = 0;

        virtual HRESULT    SetSecondWorkerPoolSize(sint32_t n_thread_pool) = 0;
    };

    //////////////////////////////////////////////////////////////////////////

	//
    //! Implementation Service Execution Algorithm 
    //
    template <  class    _TService,
                class    _TServiceTraits,                
                bool     _ExecuteOPInitializeBeforeGetData=true
    >
	class TTwoStagePool:    
        public _TService        
	{            
    
	private:
        typedef     typename    _TService                                   baseClass;

        typedef     typename    _TServiceTraits::ServiceContainer           DataContainer; 
        
        typedef     typename    _TServiceTraits::WorkItemManager            WorkItemManager; 

        typedef     typename    _TServiceTraits::ServiceData                WorkItem; 

        typedef     typename    _TServiceTraits::FirstStageWorker           FirstStageWorker; 
        typedef     typename    _TServiceTraits::FirstStageTraits::Config   FirstStageWorkerConfig;

        typedef     typename    _TServiceTraits::SecondStageWorker          SecondStageWorker;
        typedef     typename    _TServiceTraits::SecondStageTraits::Config  SecondStageWorkerConfig; 

        typedef     typename    _TServiceTraits::FirstStageTraits::InitConfig     FirstThreadPoolInitConfig;
        typedef     typename    _TServiceTraits::SecondStageTraits::InitConfig    SecondThreadPoolInitConfig;

        typedef     typename    _TServiceTraits::FirstStageTraits::SharedConfig   SharedFirstStageConfig;
        typedef     typename    _TServiceTraits::SecondStageTraits::SharedConfig  SharedSecondStageConfig;
        
        
	public:
		TTwoStagePool()
		{
            CONCEPT_MUST_IMPLEMENT(baseClass::Initialize);
            CONCEPT_MUST_IMPLEMENT(baseClass::Finalize);
            CONCEPT_MUST_IMPLEMENT(baseClass::BeginOperation);
            CONCEPT_MUST_IMPLEMENT(baseClass::EndOperation);
            CONCEPT_MUST_IMPLEMENT(baseClass::GetInterpreter);
            CONCEPT_MUST_IMPLEMENT(baseClass::GetWorkersConfigData);
            CONCEPT_MUST_IMPLEMENT(baseClass::GetWorkItems);
            CONCEPT_MUST_IMPLEMENT(baseClass::OpInitialize);
            CONCEPT_MUST_IMPLEMENT(baseClass::OpFinalize);
            


            CONCEPT_MUST_IMPLEMENT(WorkItemManager::Initialize);
            CONCEPT_MUST_IMPLEMENT(WorkItemManager::Finalize);
            CONCEPT_MUST_IMPLEMENT(WorkItemManager::DispatchWorkItems);
            CONCEPT_MUST_IMPLEMENT(WorkItemManager::GetWorkGroupItemsInQueue);
            CONCEPT_MUST_IMPLEMENT(WorkItemManager::GetWorkItemsInFirstQueue);
            CONCEPT_MUST_IMPLEMENT(WorkItemManager::GetWorkItemsInSecondQueue);

		}

        virtual ~TTwoStagePool()
        {
        }
   
        /*! 
        Returning: 
            true    - thread service will stop
            false   - thread will continue
        */
        bool Initialize(uint32_t un_ID,const stringT& rstr_ID,const stringT& str_instance_type,const stringT& rstr_reg_key)
        {            
            //Initializar a base
            if ( false == baseClass::Initialize(un_ID, rstr_ID,str_instance_type, rstr_reg_key) ) {
                DoTraceMessage(FrameworkError,"Falhou a inicializer o servico base" );
                return false;
            }

            DoTraceMessage(FrameworkInfo,"Servico Base Inicializada com sucesso" );

            FirstStageWorkerConfig      cFirstConfig;
            SecondStageWorkerConfig     cSecondConfig;

            GetWorkersConfigData(cFirstConfig,cSecondConfig);
            m_SharedFirstStageConfig.WriteData(cFirstConfig);
            m_SharedSecondStageConfig.WriteData(cSecondConfig);

            //Inicializar o WorkItemManager
            m_WorkItemManager.Initialize(&m_FirstStageWorkerPool,&m_SecondStageWorkerPool);            

            // Iniciar Thread Pools Necessarias
            m_sFirstCnfgInit = auto_ptr<FirstThreadPoolInitConfig> (new FirstThreadPoolInitConfig (&m_SharedFirstStageConfig,&m_WorkItemManager));
            
            if (FAILED(m_FirstStageWorkerPool.Initialize(m_sFirstCnfgInit.get(),THREADPOOL_STARTUP_QUANTITY)) ) {
                DoTraceMessage(FrameworkError,"Error initializing First Stage Thread Pool, terminating Initialization");
                return false;
            }

            m_sSecondCnfgInit = auto_ptr<SecondThreadPoolInitConfig> (new SecondThreadPoolInitConfig (&m_SharedSecondStageConfig,&m_WorkItemManager));

            if (FAILED(m_SecondStageWorkerPool.Initialize(m_sSecondCnfgInit.get(),THREADPOOL_STARTUP_QUANTITY)) ) {
                DoTraceMessage(FrameworkError,"Error initializing Second Stage Thread Pool, terminating Initialization");
                return false;
            }

            DoTraceMessage(FrameworkInfo,"Dual Stage Pool Inicializada com sucesso" );

            return true;
        }

        bool Finalize()
        {

            m_FirstStageWorkerPool.Shutdown(0);
            m_SecondStageWorkerPool.Shutdown(0);            

            m_WorkItemManager.Finalize();

            DoTraceMessage(FrameworkInfo,"Dual Stage Pool Finalizado com sucesso" );

            return baseClass::Finalize();
        }

        //////////////////////////////////////////////////////////////////////////
        /*! 
            IDualWorkers Implementation

            Methods:
                HRESULT    SetFirstWorkerPoolSize(int32_t n_thread_pool)
                HRESULT    SetSecondWorkerPoolSize(int32_t n_thread_pool)
                void    SetFirstWorkerConfigData(const FirstStageWorkerConfig& ref_config)
                void    SetSecondWorkerConfigData(const SecondStageWorkerConfig& ref_config)

        */
        HRESULT    SetFirstWorkerPoolSize(sint32_t n_thread_pool)
        {
            return m_FirstStageWorkerPool.SetSize(n_thread_pool);
        }        
        
        HRESULT    SetSecondWorkerPoolSize(sint32_t n_thread_pool)
        {
            return m_SecondStageWorkerPool.SetSize(n_thread_pool);
        }


        //////////////////////////////////////////////////////////////////////////
        /*! 
            IWorkloadManager Implementation

            Methods:
                uint32_t    GetWorkGroupItemsInQueue(void)
                uint32_t    GetWorkItemsInDecoderQueue(void)
                uint32_t    GetWorkItemsInFinalizerQueue(void)
        */

        uint32_t    GetWorkGroupItemsInQueue(void)
        {
            return  (uint32_t) m_WorkItemManager.GetWorkGroupItemsInQueue();
        }

        uint32_t    GetWorkItemsInFirstQueue(void)
        {
            return  (uint32_t) m_WorkItemManager.GetWorkItemsInFirstQueue();
        }

        uint32_t    GetWorkItemsInSecondQueue(void)
        {
            return  (uint32_t) m_WorkItemManager.GetWorkItemsInSecondQueue();
        }

		/*! 
            bool Run(void)
		    Returning: 
                  true    - thread service will stop
		          false   - thread will continue
        */
		bool Run(void)
		{                
            using ThreadMessages::StopMessagesExist;
            
			bool bRetVal (false);

			try {                              
                
                if (baseClass::BeginOperation() == false)
                {
                    DoTraceMessage(FrameworkWarn,"Nao foi possivel iniciar a sessao de comandos: Ver mensagens anteriores" );
                    return true;
                }

                Loki::ScopeGuard guardEndOperation = Loki::MakeGuard(&baseClass::EndOperation , this);
                guardEndOperation;  //just to eliminate warning C4189


				while(true)
				{


					m_DataContainer.clear();
 
                    if (StopMessagesExist()==true) {
 
                        DoTraceMessage(FrameworkDebug,"Recebida Mensagem STOP_OPERATION ou WM_QUIT: No Inicio do Ciclo" );                
						bRetVal = true;
						
                        break;
					}

                    FirstStageWorkerConfig      cFirstConfig;
                    SecondStageWorkerConfig     cSecondConfig;
                                        
                    GetWorkersConfigData(cFirstConfig,cSecondConfig);
                    m_SharedFirstStageConfig.WriteData(cFirstConfig);
                    m_SharedSecondStageConfig.WriteData(cSecondConfig);

                    /*! Visual C++ will evaluate left expression [_ExecuteOPInitializeBeforeGetData == true] before right expression. 
                        This type of procedure is compiler dependent
                    */
					if (_ExecuteOPInitializeBeforeGetData == true && baseClass::OpInitialize() == false) {

						DoTraceMessage(FrameworkWarn,"Nao foi possivel iniciar o conjunto de comandos no servico (Ver Mensagens anteriores)." );
						baseClass::OpFinalize();
						bRetVal = true;
						
                        break;
					}

					if (baseClass::GetWorkItems(m_DataContainer) == false) {

                        DoTraceMessage(FrameworkError,"Erro no GetData, ver configuracões de acesso à base de dados" );
						bRetVal = true;
						
                        break;
					}

					DoTraceMessage(FrameworkInfo,"Seleccionados %d work itens da queue para processar",(int) m_DataContainer.size() );

					if (m_DataContainer.size()==0) {

						bRetVal = true;

						break;
					}

                    /*! Visual C++ will evaluate left expression [_ExecuteOPInitializeBeforeGetData == true] before right expression. 
                        This type of procedure is compiler dependent
                    */
					if (_ExecuteOPInitializeBeforeGetData == false && baseClass::OpInitialize() == false) {

						DoTraceMessage(FrameworkWarn,"Nao foi possivel iniciar o conjunto de comandos no servico (Ver Mensagens anteriores)." );
						baseClass::OpFinalize();
						bRetVal = true;

						break;
					}

                    Loki::ScopeGuard guardOpFinalize = Loki::MakeGuard(&baseClass::OpFinalize , this);
                    guardOpFinalize;  //just to eliminate warning C4189

                    bool bExitWhile (false);                    

                    DoTraceMessage(FrameworkInfo,"Inicio do Dispatch do grupo de items de trabalho" );

                    if ( 1 == m_DataContainer.size() ) {
                        
                        set_activity_unique(*m_DataContainer.begin());
                        
                        if (m_WorkItemManager.DispatchWorkItems(*m_DataContainer.begin()) == false) {                            
                            bRetVal = true;                            
                        }

                    } else {
                    
                        set_activity_start(*m_DataContainer.begin());
                        set_activity_stop(*m_DataContainer.rbegin());

                        for (DataContainer::iterator it=m_DataContainer.begin(), itEnd = m_DataContainer.end(); it !=  itEnd; ++it)
                        {
                            if (ThreadMessages::StopMessagesExist() == true) {
                                
                                DoTraceMessage(FrameworkInfo,"Recebido um pedido de paragem ou pausa durante a execucao" );
                                bRetVal = true;

                                break;
                            }


                            if (m_WorkItemManager.DispatchWorkItems(*it) == false) {                            
                                bRetVal = true;
                                break;
                            }
                            
                        } //for
                    }

                    DoTraceMessage(FrameworkInfo,"Finalizacao do Dispatch do grupo de items de trabalho" );
					
					//! In case of failure or request to exit, leave the while
					if (bRetVal == true || bExitWhile == true) {
						DoTraceMessage(FrameworkError,"Erro no ciclo de execucao, ver mensagens anteriores. Estado de execucao da Instancia = %!bool!",bRetVal );
						break;
					}
					

				}

			}
			catch (std::exception e) 
			{
                DoTraceMessage(FrameworkError,"RunOperation vai ser abortada, ocorreu uma excepcao no sistema: %s",e.what() );
				bRetVal = true;
			}

			return bRetVal;
		}

        //////////////////////////////////////////////////////////////////////////
        //Members
        private:
            DataContainer                                                          m_DataContainer;
            WorkItemManager                                                        m_WorkItemManager;

            FrameworkUtils::Threads::Pool::CThreadPoolEx<FirstStageWorker>         m_FirstStageWorkerPool;
            FrameworkUtils::Threads::Pool::CThreadPoolEx<SecondStageWorker>        m_SecondStageWorkerPool;

            SharedFirstStageConfig                                                 m_SharedFirstStageConfig;
            SharedSecondStageConfig                                                m_SharedSecondStageConfig;
            
            auto_ptr<SecondThreadPoolInitConfig>                                   m_sSecondCnfgInit;
            auto_ptr<FirstThreadPoolInitConfig>                                    m_sFirstCnfgInit;

	};

}}; //namespace


#pragma warning (pop)

