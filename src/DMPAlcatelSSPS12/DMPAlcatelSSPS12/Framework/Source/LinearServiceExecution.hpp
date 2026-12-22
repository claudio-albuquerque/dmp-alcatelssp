//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Implementation of Execution Loops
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
*/
#include "Loki/ScopeGuard.h"

//TraceLog Message Definition
#include "LinearServiceExecution.hpp.tmh"


namespace FrameworkService { namespace LinearExecutionLoop {




    //////////////////////////////////////////////////////////////////////////
    //
    // Interface
    //    
    //! Base interface for Linear Execution Loop
	class IServiceExecutionLoop
	{
	public:        

		virtual bool Run()=0;        
	};

	//////////////////////////////////////////////////////////////////////////
	//
    //! Service Execution Algorithm 
    //
    template <  class    _TService,
                class    _TServiceTraits,                
                bool     _ExecuteOPInitializeBeforeGetData=true
    >
	class TMemSrvExecLoop:    
        public _TService
        //public IServiceExecLoop [Not Necessary]
	{            

	private:
        typedef     _TService                                       baseClass;
        typedef     typename _TServiceTraits::ServiceContainer      DataContainer; 

        DataContainer     m_DataContainer;

	public:
		TMemSrvExecLoop()
		{            
            CONCEPT_MUST_IMPLEMENT(baseClass::Initialize)
            CONCEPT_MUST_IMPLEMENT(baseClass::Finalize);
            CONCEPT_MUST_IMPLEMENT(baseClass::BeginOperation);
            CONCEPT_MUST_IMPLEMENT(baseClass::EndOperation);
            CONCEPT_MUST_IMPLEMENT(baseClass::ExecuteOperation);
            CONCEPT_MUST_IMPLEMENT(baseClass::GetData);
            CONCEPT_MUST_IMPLEMENT(baseClass::OpInitialize);
            CONCEPT_MUST_IMPLEMENT(baseClass::OpFinalize);
            CONCEPT_MUST_IMPLEMENT(baseClass::StoreData);
            CONCEPT_MUST_IMPLEMENT(baseClass::StoreBulkData);
		}

        virtual ~TMemSrvExecLoop()
        {
        } 



		/*! 
		    Returning: 
                  true    - thread will continue
		          false   - thread service will stop
        */
		bool Run(void)
		{                
            using ThreadMessages::StopMessagesExist;
            
			bool bRetVal (true);

			try {
                               

				if (baseClass::BeginOperation() == false)
				{
                    DoTraceMessage(FrameworkWarn,"Nao foi possivel iniciar a sessao de comandos: Ver mensagens anteriores" );
					return true;
				}
                                
                Loki::ScopeGuard guardEndOperation = Loki::MakeGuard(&baseClass::EndOperation , this);
                guardEndOperation;  //Eliminate  warning C4189: 'guardEndOperation' : local variable is initialized but not referenced
     
				while(true)
				 {
					m_DataContainer.clear();
 
                    if (StopMessagesExist()==true) {
 
                        DoTraceMessage(FrameworkDebug,"Recebida Mensagem STOP_OPERATION ou WM_QUIT: No Inicio do Ciclo" );                
						bRetVal = true;
						
                        break;
					}

                    /*! Visual C++ will evaluate left expression [_ExecuteOPInitializeBeforeGetData == true] before right expression. 
                        This type of procedure is compiler dependent
                    */
					if (_ExecuteOPInitializeBeforeGetData == true && baseClass::OpInitialize() == false) {

						DoTraceMessage(FrameworkWarn,"Nao foi possivel iniciar o conjunto de comandos no servico (Ver Mensagens anteriores)." );
						baseClass::OpFinalize();
						bRetVal = true;
						
                        break;
					}

					if (baseClass::GetData(m_DataContainer) == false) {

                        DoTraceMessage(FrameworkError,"Erro no GetData, ver configuracões de acesso à base de dados" );
						bRetVal = true;
						
                        break;
					}

					DoTraceMessage(FrameworkInfo,"Seleccionados %d comandos da queue para processar",(int) m_DataContainer.size() );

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
                    guardOpFinalize;  //Eliminate  warning C4189: 'guardOpFinalize' : local variable is initialized but not referenced

                    bool bAbortExecution (false);
                    unsigned int unNotStored(0);
                    unsigned int unStored(0);

                    DoTraceMessage(FrameworkInfo,"Inicio do processo de um grupo de items de trabalho: ForLoop-ExecuteOperation" );

                    for (DataContainer::iterator it=m_DataContainer.begin(), itEnd = m_DataContainer.end(); it !=  itEnd; ++it)
                    {
                        if (ThreadMessages::StopMessagesExist() == true) {
                            
                            DoTraceMessage(FrameworkInfo,"Recebido um pedido de paragem ou pausa durante a execucao" );
                            
							bRetVal = false;

                            break;
                        }

                        //! ExecuteOperation 
                        //IBaseService::EExecOpRetVal eOpRetVal = baseClass::ExecuteOperation(*it);
						
						//! Analyze the values returned by ExecuteOperation
						switch ( baseClass::ExecuteOperation(*it) )
						{
							case IBaseService::eNotStore:
							{
								++unNotStored;
								break;  
							}

							case IBaseService::eStore:
							{
							
								//! Single item StoreData 
								if ( baseClass::StoreData(*it) == false ) {

									DoTraceMessage(FrameworkError,"Erro no StoreData. Instancia vai ser parada!" );
									bRetVal = false;
									bAbortExecution = true;
								}
								else {
									++unStored;
								}

								break;  
							}

							case IBaseService::eExit:
							{
								bRetVal = false;

								DoTraceMessage(FrameworkInfo,"Execute Operation Requested an Exit " );

								break;
							}

							case IBaseService::eAbort:
							{
								bRetVal = false;
								bAbortExecution = true;

								DoTraceMessage(FrameworkFatal,"Execute Operation Requested an Abort" );

								break;
							}

							default: 
							{
								RUNTIME_ASSERT(FALSE);
								DoTraceMessage(FrameworkFatal,"Valor Retornado pelo ExecuteOperation é desconhecido" );                            
								bRetVal = false;
								bAbortExecution = true;
								break;
							}

						}

						if (bRetVal == false || bAbortExecution == true) {
							break;
						}
                    } //for

					//! In case of failure or request to exit, leave the while
					if (bAbortExecution == true) {
						DoTraceMessage(FrameworkFatal,"Erro no ciclo de execucao, ver mensagens anteriores. Estado de execucao da Instancia = %!bool!",bRetVal );
						break;
					}

                    DoTraceMessage(FrameworkInfo,"Execucao de Batch de Comandos <Finalizada Total CMDs: %d> <CMDs Executados: %u> <CMDs Nao Executados: %u>", (int) m_DataContainer.size(),unStored,unNotStored );

					//! Finally Call the StoreBulkData to store the single values 
					if ( baseClass::StoreBulkData(m_DataContainer) == false) {

						DoTraceMessage(FrameworkFatal,"Erro ao mover comandos em Bulk para historico depois de executado: Instancia vai ser parada" );
						bRetVal = false;
						break;
					}
					else {
						DoTraceMessage(FrameworkInfo,"StoreBulkData executado com sucesso." );
					}

					//! In case of failure or request to exit, leave the while
					if (bRetVal == false) {
						DoTraceMessage(FrameworkError,"Erro no ciclo de execucao. Estado de execucao da Instancia = %!bool!",bRetVal );
						break;
					}

					//! In case of all work itens have failed leave the while
					if (m_DataContainer.size() == unNotStored) {
						DoTraceMessage(FrameworkInfo, "Nao foi executado nenhum comando com sucesso, saindo para o ciclo de pooling" );
						bRetVal = true;
						break;
					}
				}

			}
			catch (std::exception e) 
			{
                DoTraceMessage(FrameworkFatal,"RunOperation vai ser abortada, ocorreu uma excepcao no sistema: %s",e.what() );
				bRetVal = false;
			}

			return bRetVal;
		}

	};

}}; //namespace



#pragma warning (pop)