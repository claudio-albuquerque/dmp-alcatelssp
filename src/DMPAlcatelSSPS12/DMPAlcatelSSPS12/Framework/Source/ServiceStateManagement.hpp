//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Manages the service state [Pause, Continue, Stop, Run]
//
// CREATED ON  : 03/08/2007 18:11:28
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
        ConstFramework.hpp
*/



//#include <atlbase.h>

//Dependencies
#include "ConstFramework.hpp"

//TraceLog Message Definition
#include "ServiceStateManagement.hpp.tmh" 


namespace FrameworkService  { namespace ServiceState {


    //Using namespace to allow for easy migration from Monitoring to Manager
    using namespace FrameworkService::WMI; 

	class IServiceState
	{
	public:
		virtual bool RunOperation()=0;
		virtual HANDLE StopOperation(bool b=false)=0;
		virtual bool ContinueOperation()=0;
		virtual bool PauseOperation()=0;
        virtual eServiceStatus GetServiceState() const=0;
	};
	
    //////////////////////////////////////////////////////////////////////////
    //
    // Global Shared Service state management 
    //
    //////////////////////////////////////////////////////////////////////////
    template <class _TService>
    class TServiceThreadManager: public _TService
    {

    public: //Interface

        virtual DWORD ThreadHandler(void)=0;

    public:

        TServiceThreadManager():
              m_hThread(NULL),
              m_dwThreadid(0),
              m_unID(0),
              m_strID(_T("")),
              m_bRunning(false)
          {
          }


        virtual ~TServiceThreadManager(void)
        {
            if (m_hThread!=NULL) {

                Thread<TServiceThreadManager>::Quit(m_hThread,m_dwThreadid,FrameworkRunningConfig::unTIME_TO_THREAD_DEATH);
            }              
        }


        bool Initialize(uint32_t un_ID,const stringT& str_ID,const stringT& str_instance_type,const stringT& str_reg_key)
        {
          m_strID = str_ID;
          m_unID  = un_ID;

          bool bRetVal=_TService::Initialize(un_ID,str_ID,str_instance_type,str_reg_key);

          if (bRetVal==true) {

              m_hThread=Thread<TServiceThreadManager>::Create(this,&TServiceThreadManager::BaseThreadHandler,&m_dwThreadid,NULL);

              if (m_hThread==NULL) {
                  DoTraceMessage(FrameworkError,"Erro a criar a thread para o servico (CreateThread)" );
                  return false;
              }
          }

          return bRetVal;
        }

        bool IsThreadRunning(void)  const
        {
            return m_bRunning;
        }

    private:
        DWORD BaseThreadHandler()
        {
          
          m_bRunning=true;
          
          ThreadHandler();
          
          m_bRunning=false;
          
          return 0;
        }

    protected:
        DWORD                   m_dwThreadid;
        HANDLE                  m_hThread;
        stringT                 m_strID;
        uint32_t                m_unID;

    private:
        bool                    m_bRunning;

    };
    
    
    
    
    //////////////////////////////////////////////////////////////////////////
	//
	// Implements the Service state management 
	//
	//////////////////////////////////////////////////////////////////////////
	template <class _TService> 
	class TServiceStateMsgLoop: public TServiceThreadManager<_TService>
	{

	public:

        TServiceStateMsgLoop():
            m_eServiceState(eIdle),
            m_Sync()

        {
        }


		  virtual ~TServiceStateMsgLoop(void)
		  {

		  }

		
          bool RunOperation(void)
          {
              CAutoLockInterlockedIntrinsic cSync(m_Sync);
              //CComCritSecLock<CComCriticalSection> cSync(m_csSync);

              if (IsThreadRunning()==false) {
                  DoTraceMessage(FrameworkFatal,"A instancia esta parada: Thread %d ID %d - %!WSTR!",m_dwThreadid,m_unID,m_strID.c_str() );
                  return false;
              }

              if (m_eServiceState==ePaused || m_eServiceState==eRunning)
              {
                  DoTraceMessage(FrameworkDebug,"RunOperation Called - Servico already running. Chamada será ignorada" );
                  return false;
              }

              DoTraceMessage(FrameworkDebug,"RunOperation Called - Envio de Thread Message." );
              if (PostThreadMessageEx(m_dwThreadid,ThreadMessages::unWM_RUN_OPERATION,0,0)==FALSE) {
                  DoTraceMessage(FrameworkDebug,"Falhou a enviar a mensagem RunOperation para a Thread %d",m_dwThreadid );                  
                  return false;
              }

              m_eServiceState=eRunning;

              return true;
          }



          HANDLE StopOperation(bool bSync=false)
          {
              DoTraceMessage(FrameworkDebug,"StopOperation Called on TServiceStateMsgLoop (Envio de Thread Message)." );

              PostThreadMessageEx(m_dwThreadid,ThreadMessages::unWM_STOP_OPERATION,0,0);

              if (bSync==true) WaitForSingleObject(m_hThread,FrameworkRunningConfig::unTIME_TO_THREAD_DEATH);

              { //Create Stack Framework to allow early destruction of Syncronization object
                  CAutoLockInterlockedIntrinsic cSync(m_Sync);

                  m_eServiceState=eStopped;
              }

              return bSync==true?NULL:m_hThread;
          }

          bool PauseOperation(void)
          {
              CAutoLockInterlockedIntrinsic cSync(m_Sync);

              if (IsThreadRunning()==false) {
                  DoTraceMessage(FrameworkFatal,"A instancia esta parada Thread %d ID %d - %!WSTR!",m_dwThreadid, m_unID, m_strID.c_str() );
                  return false;
              }

              if (m_eServiceState!=eRunning && m_eServiceState!=eIdle) {
                  DoTraceMessage(FrameworkDebug,"Pedido de Pausa , Servico nao esta a correr ou já esta pausado. Chamada será ignorada" );
                  return false;
              }

              DoTraceMessage(FrameworkWarn,"Servico recebeu um pedido de Pausa, ficará inactivo até novo pedido" );

              if (PostThreadMessageEx(m_dwThreadid,ThreadMessages::unWM_PAUSE_SERVICE,0,0)==FALSE) {
                  DoTraceMessage(FrameworkDebug,"Falhou a enviar a mensagem PauseOperation para a a thread %u",m_dwThreadid);
                  return false;
              }

              m_eServiceState=ePaused;

              return true;
          }

          bool ContinueOperation(void)
          {
              CAutoLockInterlockedIntrinsic cSync(m_Sync);

              if (IsThreadRunning()==false) {
                  DoTraceMessage(FrameworkFatal,"A instancia esta parada Thread %d ID %d-%!WSTR!" ,m_dwThreadid,m_unID,m_strID.c_str() );
                  return false;
              }

              if (m_eServiceState!=ePaused) {
                  return false;
              }

              DoTraceMessage(FrameworkWarn,"Servico recebeu um pedido de Continuar");
              m_eServiceState=eIdle;

              return true;
          }


          eServiceStatus GetServiceState(void) const
          {
              return m_eServiceState;
          }

    private:
        void ExchangeServiceState(const eServiceStatus& Exchange)
        {
            CAutoLockInterlockedIntrinsic cSync(m_Sync);
            m_eServiceState=Exchange;
        }

        void CompareExchangeServiceState(const eServiceStatus& Exchange, const eServiceStatus& Comperand)
        {
            CAutoLockInterlockedIntrinsic cSync(m_Sync);
            if (m_eServiceState==Comperand)	m_eServiceState=Exchange;            
        }

	
		//////////////////////////////////////////////////////////////////////////
		//
		// Startup Thread function 
		//
		//////////////////////////////////////////////////////////////////////////
		DWORD ThreadHandler(void)
		{

            DoTraceMessage(FrameworkDebug,"Base Thread Handler started: %!WSTR!",GetServiceIDString().c_str() );

			MSG msg;
			while (GetMessage(&msg,NULL,0,0)) 
			{
				switch(msg.message) 
				{
				case WM_QUIT:
				case ThreadMessages::unWM_STOP_OPERATION:
					DoTraceMessage(FrameworkDebug,"ThreadHandler Message :: WM_QUIT or WM_STOP_OPERATION");
                    
					return 0;

				case ThreadMessages::unWM_PAUSE_SERVICE:
					DoTraceMessage(FrameworkDebug,"Pause notification Received. ThreadHandler Message :: WM_PAUSE_SERVICE" );
					break;

				case ThreadMessages::unWM_RUN_OPERATION:
					DoTraceMessage(FrameworkDebug,"ThreadHandler Message :: WM_RUN_OPERATION" );
                    
                    ExchangeServiceState(eRunning);

					if ( false == Run() ) {
						DoTraceMessage(FrameworkError,"FAILED RUN, Stoping instance" );
						PostThreadMessage(GetCurrentThreadId(),ThreadMessages::unWM_STOP_OPERATION,0,0);
					}

                    CompareExchangeServiceState(eIdle,eRunning);
					break;



				default:
                    DoTraceMessage(FrameworkWarn,"ThreadHandler Mensagem Desconhecida: %x",msg.message );

					break;
				}
			}

            
			return 0;
		}


        private:
            eServiceStatus                  m_eServiceState;            
            CInterlockedIntrinsicAutoInit   m_Sync;

	};//CLASS


	//////////////////////////////////////////////////////////////////////////
	//
	// Implements the Service state management (flow through)
	//
	//////////////////////////////////////////////////////////////////////////
	template <class _TService> 
    class TServiceStateNoMsgLoop:   public TServiceThreadManager<_TService>
	{
	public:

		  TServiceStateNoMsgLoop()
		  {
			  
		  }

		  virtual ~TServiceStateNoMsgLoop(void)
		  {
			  
		  }

		  

          bool RunOperation(void)
          {
              DoTraceMessage(FrameworkDebug,"RunOperation Called, envio de Thread Message." );

              if (PostThreadMessageEx(m_dwThreadid,ThreadMessages::unWM_RUN_OPERATION,0,0)==FALSE) {
                  DoTraceMessage(FrameworkDebug,"Falhou a enviar a mensagem RunOperation para a Thread %d",m_dwThreadid);
                  return false;
              }

              return true;
          }



          HANDLE StopOperation(bool bSync=false)
          {
              DoTraceMessage(FrameworkDebug,"StopOperation Called on TServiceStateMsgLoop, envio de Thread Message" );
              
              PostThreadMessageEx(m_dwThreadid,ThreadMessages::unWM_STOP_OPERATION,0,0);

              if (bSync==true) WaitForSingleObject(m_hThread,FrameworkRunningConfig::unTIME_TO_THREAD_DEATH);

              return bSync==true?NULL:m_hThread;
          }

          bool PauseOperation(void)
          {
              DoTraceMessage(FrameworkWarn,"Servico recebeu um pedido de Pause, ficará inactivo até novo pedido" );

              if (PostThreadMessageEx(m_dwThreadid,ThreadMessages::unWM_PAUSE_SERVICE,0,0)==FALSE) {
                  DoTraceMessage(FrameworkDebug,"Falhou a enviar a mensagem RunOperation, envio de Thread Message" );
                  return false;
              }

              return true;
          }

          bool ContinueOperation(void)
          {
              DoTraceMessage(FrameworkDebug,"Servico recebeu um pedido de Continue, ira continuar a processar dados" );

              if (PostThreadMessageEx(m_dwThreadid,ThreadMessages::unWM_CONTINUE_SERVICE,0,0)==FALSE) {
                  DoTraceMessage(FrameworkDebug,"Falhou a enviar a mensagem RunOperation, envio de Thread Message" );
                  return false;
              }

              return true;
          }

          eServiceStatus GetServiceState(void) const
          {
              //TODO: GetResponse for this.
              return eUnknown;
          }

	protected:
		//////////////////////////////////////////////////////////////////////////
		//
		// Startup Thread function 
		//
		//////////////////////////////////////////////////////////////////////////
		DWORD ThreadHandler(void)
		{
            DoTraceMessage(FrameworkDebug,"Monitoring Base Thread Handler started: %!WSTR!",GetServiceIDString().GetString() );

            return _TService::Run();       
		}

	};//CLASS

}}; //END Namespace


