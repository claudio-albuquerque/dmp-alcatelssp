//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : 
//
// CREATED ON  : 03/10/2007 17:24:40
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
        <vector>
        <map>
        ConstFramework.hpp
        FrameworkCommonTypes.h
        PatternsImp.h
        RegistryEnumerator.h
        TypeTraits.h
*/

#include <vector>
#include <map>

//Dependencies
#include "ConstFramework.hpp"
#include "FrameworkCommonTypes.h"
#include "TypeTraits.h"
#include "PatternsImp.h"

#include "Source_Utils/Registry/RegistryEnumerator.h"

//TraceLog Message Definition
#include "ServiceManager.hpp.tmh"

namespace FrameworkService {  namespace InstanceManager {



	using namespace FrameworkPatterns;
	using namespace Traits;
    using namespace Registry;
    






//******************************************************************************
//CLASS     ServiceManager
/*!
\brief      Static instance manager, implements only functionality regarding the messaging
 
 \note      _TSrvHandler-
            _TBaseSrv   - class that implements the service, it's used to extract the type definitions from TSrvTraits template
            _TRegConfig - registry configuration
 
 \author    claudio.albuquerque
 \date      03/10/2007 16:35:29
*/
//******************************************************************************
    template <	class _TBaseSrvInterface,
                class _TSrvTypesInterface,
                class _TRegConfig,                
                class _TSrvHandler = Shims::TServiceHandler                
    >
	class ServiceManager: 
        public TAsyncNotifier < TStaticMultiMonitoringNotifier < TRegistryMonitoring<_TRegConfig> > >
	{
    private:

        typedef TAsyncNotifier< TStaticMultiMonitoringNotifier< TRegistryMonitoring<_TRegConfig> > >        baseClass;
               
        typedef typename    _TSrvTypesInterface                                                             service_types;

	public: 

        typedef typename _TBaseSrvInterface                                                                 service_base;

        typedef typename TTypeTraits<_TBaseSrvInterface>                                                    service_traits;

        typedef std::vector<typename  service_traits::Ptr>                                                  service_container;

        typedef typename TTypeTraits<_TSrvTypesInterface>                                                   service_type_traits;

        typedef std::vector<typename service_type_traits::Ptr>                                              service_type_container;

    private:
        typedef std::map<typename service_container::const_iterator, typename  service_type_container::const_iterator>         map_instance2definitions;

    public:

        //******************************************************************************
        //FUNCTION  TMsgTimerManager
        /*!
         \brief     
         
         \return    None.
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 17:31:43
        */
        //******************************************************************************
        ServiceManager()
		{
            CONCEPT_MUST_IMPLEMENT(service_types::CreateService)
            CONCEPT_MUST_IMPLEMENT(service_types::DeleteService);
            CONCEPT_MUST_IMPLEMENT(service_types::getSchedulerKey);
            CONCEPT_MUST_IMPLEMENT(service_types::getInstanceType);            

		}


        //******************************************************************************
        //FUNCTION  ~TMsgTimerManager
        /*!
        \brief     Destructor

        \return    None 

        \note      Destroy all services 
                    - Call DeleteSpecificService
                    - Call Finalize 

        \author    claudio.albuquerque
        \date      03/10/2007 17:09:12
        */
        //******************************************************************************
		virtual ~ServiceManager()
		{
            for (unsigned int unIndex=0; unIndex<m_vecHandleTimer.size(); ++unIndex)
            {
                CloseHandle(m_vecHandleTimer[unIndex]);
            }
            m_vecHandleTimer.clear();

            for (map_instance2definitions::const_iterator it = m_mapInstance2Definition.begin(), itEnd = m_mapInstance2Definition.end(); it != itEnd; ++it) {

                service_traits::Ptr pMoni = *(*it).first;
                uint32_t            unMoniIndex = 0;

                for (uint32_t unIndex=0; unIndex < m_vecServices.size(); ++unIndex)
                {
                    if ( pMoni == m_vecServices[unIndex]) {
                        unMoniIndex = unIndex;
                    }
                }
                
                (*(*it).second)->DeleteService(unMoniIndex,pMoni);
                
            }

            m_vecServices.clear();
            m_mapInstance2Definition.clear();

		}



        //******************************************************************************
        //FUNCTION  Initialize
        /*!
         \brief     Get the instances available configured in the registry
         
         \param     ref_set - List of String Instances
         
         \return    bool - true if successful, false otherwise
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 17:47:53
        */
        //******************************************************************************
        bool Initialize(const service_type_container& service_types)
		{

            setStringT setInstanceTypes;
            
            for (service_type_container::const_iterator it = service_types.begin(), itEnd = service_types.end(); it!=itEnd; ++it) {                
                setInstanceTypes.insert( (*it)->getInstanceType().c_str() );
            }

			typedef TRegistryEnumerator< _TRegConfig > RegEnumerator;

            m_mapInstances = RegEnumerator::BuildKeyList(setInstanceTypes);

			if (false == AnyInstances() ) {
                DoTraceMessage(FrameworkError,"There is no instances to create, returning false" );
				return false;
			}

            m_vecServicesTypes = service_types;
			
            return true;
		}

	

        //******************************************************************************
        //FUNCTION  CreateServices
        /*!
        \brief     Calls creates all the services declared in container passed on Initialize function.
                   Calls InitializeTimer to initialize timer related with service.

        \return    bool - true if successful, false otherwise

        \note      None

        \author    claudio.albuquerque
        \date      03/10/2007 17:22:02
        */
        //******************************************************************************        
        bool CreateServices()
		{
            
            if ( true == m_vecServicesTypes.empty() ) {
                DoTraceMessage(FrameworkError,"System not initialized properly: Instance Type vector is empty" );
                return false;
            }

			if ( true == m_mapInstances.empty() ) {
                DoTraceMessage(FrameworkError,"System not initialized properly: Initialize method not called or was not successful" );
				return false;
			}


			for (mapStringT2setStringT::iterator itMap=m_mapInstances.begin(), itMapEnd = m_mapInstances.end(); itMap != itMapEnd; ++itMap) {

                Functor::equals<stringT> EqualSrvType(stringT( (*itMap).first));
                service_type_container::const_iterator itSrvTraits = m_vecServicesTypes.begin();

                for (service_type_container::const_iterator itEnd = m_vecServicesTypes.end(); itSrvTraits != itEnd; ++itSrvTraits ) {
                
                    if (true == EqualSrvType((*itSrvTraits)->getInstanceType() ) ) {
                        break;
                    }
                        
                }

                if (itSrvTraits == m_vecServicesTypes.end()) {
                    DoTraceMessage(FrameworkError,"Could not find service type %!WSTR! defined in registry", (*itMap).first.c_str() );	
                    continue;	
                }

                service_type_traits::Ptr pServiceTraits = (*itSrvTraits);

				
                for(setStringT::const_iterator itSet=(*itMap).second.begin(), itSetEnd = (*itMap).second.end() ; itSet != itSetEnd ; ++itSet) {

					DWORD dwSchedulerTime = 0;


                    if (0 != c_str_len ( pServiceTraits->getSchedulerKey() ) ) {
                        dwSchedulerTime = GetSchedulerValue( (*itMap).first, *itSet, pServiceTraits->getSchedulerKey() );
                    }

					if (true != InitializeTimer(dwSchedulerTime)) {
						continue;
					}

					service_traits::Ptr pBase = pServiceTraits->CreateService((uint32_t)m_vecServices.size(),(*itMap).first,*itSet );

					if (NULL == pBase) {
                        DoTraceMessage(FrameworkError,"Error Creating  Base Service: StartSpecificServices" );	
					}

					m_vecServices.push_back(pBase);
				}

                m_mapID2SchedulerKey.insert(mapStringT2StringT::value_type(pServiceTraits->getInstanceType(),pServiceTraits->getSchedulerKey()));
			}

			return true;
		}



        //******************************************************************************
        //FUNCTION  StartMessageLoop
        /*!
        \brief     Waits for a message to arrive dispaching it to _TServiceHandler::MessageEvent for decoding
                   Sets the monitoring of key changes handling the notification message

        \return    bool - true if successful, false otherwise

        \note      None

        \author    claudio.albuquerque
        \date      03/10/2007 17:26:07
        */
        //******************************************************************************

		bool StartMessageLoop()
		{
			if (m_mapInstances.empty()==true) {
                DoTraceMessage(FrameworkError,"System not initialized properly: Initialize method not called or was not successful" );
				return false;
			}
			if (m_vecHandleTimer.empty()==true) {
                DoTraceMessage(FrameworkError,"Services were not created properly: CreateServices method not called or was not successful" );
				return false;
			}

            RunTimeGlobals::GetInstance()->SetSystemThread(GetCurrentThreadId());
			RunTimeGlobals::GetInstance()->SetSystemInitialized();

			//Monitor all base key changes
            TAsyncNotifierHelper<baseClass> cAsyncNotifier(static_cast<baseClass*> (this));
          
			bool bContinueLoop=true;

			//Init thread message queue
			MSG msg;
			PeekMessage(&msg,NULL,0,0,PM_NOREMOVE);

			while (bContinueLoop) {

				DWORD dwWaitRet=MsgWaitForMultipleObjectsEx((DWORD)m_vecHandleTimer.size(),&m_vecHandleTimer[0],INFINITE,QS_ALLPOSTMESSAGE,MWMO_INPUTAVAILABLE);


				if ( (WAIT_OBJECT_0 <= dwWaitRet) && (dwWaitRet <= (WAIT_OBJECT_0+m_vecHandleTimer.size()-1)))	{

                    if (m_vecServices[dwWaitRet-WAIT_OBJECT_0]!=NULL) {
                        _TSrvHandler::RunEvent<service_base> (m_vecServices[dwWaitRet-WAIT_OBJECT_0]);
                    } else {
                        DoTraceMessage(FrameworkError,"Service: StartSpecificServices" );	
                    }
					

					continue;
				}

				if (dwWaitRet==WAIT_OBJECT_0+m_vecHandleTimer.size())
				{

					const service_container &vecTmpServices=m_vecServices;

					GetMessage(&msg,NULL,0,0);

					switch(msg.message) 
					{
					case ThreadMessages::unWM_TIMER_CHANGED:
						RestartSystem();
						break;
					default:
						{
							bool bRetVal=false;

							if (_TSrvHandler::MessageEvent<service_base> (vecTmpServices,msg,bRetVal)==true) {
								return bRetVal;
							}

							break;
						}
					} 
					continue;
				}

                DoTraceMessage(FrameworkError,"MsgWaitForMultipleObjectsEx did not return a valid value: Exiting message/event loop" );

				return true;
			} //while    

			return true;
		}




	private: 
        //******************************************************************************
        //FUNCTION  AnyInstances
        /*!
        \brief     Checks if there are any instances configured in the registry

        \return    Returns true if instances are available/configured in the registry false otherwise

        \note      None

        \author    claudio.albuquerque
        \date      03/10/2007 17:16:50
        */
        //******************************************************************************
		bool AnyInstances() const 
		{
			bool bInstances=true;
			for (mapStringT2setStringT::const_iterator it = m_mapInstances.begin() , itEnd = m_mapInstances.end(); it != itEnd; ++it)
			{
				bInstances|= !(*it).second.empty();
			}

			return bInstances;
		}



        //******************************************************************************
        //FUNCTION  InitializeTimer
        /*!
         \brief     Returns true if instances are available/configured in the registry false otherwise
         
         \param     dw_scheduler_time -       scheduler time        
         
         \return    bool - true if successful, false otherwise
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 18:04:45
        */
        //******************************************************************************
        bool InitializeTimer(DWORD dw_scheduler_time)
		{
			LARGE_INTEGER   lnInitTime;


			HANDLE hTimer=CreateWaitableTimer(NULL,FALSE,NULL);
			if (hTimer==NULL) {
				DoTraceMessage(FrameworkError,"Could not CreateWaitableTimer");
				return false;
			}

			m_vecHandleTimer.push_back(hTimer);

			if (0 != dw_scheduler_time) {
                const int nTimerUnits=10000000;
                lnInitTime.QuadPart= -((LONGLONG)(dw_scheduler_time*nTimerUnits));

				SetWaitableTimer(hTimer,&lnInitTime,(dw_scheduler_time*1000),NULL,NULL,TRUE);
			}

			return true;
		}


        
        DWORD GetSchedulerValue(const stringT& rstr_id,const stringT& rstr_instance, const stringT& rstr_schedkey) const
        {
            DWORD dwSchedulerTime;
            CString strInstKey;
            CRegKey cReg;

            strInstKey.Format(_T("%s\\%s\\%s"),_TRegConfig::GetBaseRegistryKey(),rstr_id.c_str(),rstr_instance.c_str());


            if (ERROR_SUCCESS != cReg.Open(_TRegConfig::GetBaseKey(),strInstKey,KEY_READ)) {
                RUNTIME_ASSERT(FALSE);
                DoTraceMessage(FrameworkError,"Thread Inactiva - Erro a abrir a key do SchedulerTime da configuracao: A temporizacao do tempo de pooling à base de dados é zero" );
                dwSchedulerTime=0;
            } else {

                if (ERROR_SUCCESS != cReg.QueryDWORDValue(rstr_schedkey.c_str(),dwSchedulerTime))
                {
                    RUNTIME_ASSERT(FALSE);
                    DoTraceMessage(FrameworkError,"Thread Inactiva - Erro a ler SchedulerTime da configuracao: A temporizacao do tempo de pooling à base de dados é zero" );
                    dwSchedulerTime=0;
                }
            }

            return dwSchedulerTime;
        }


		

        //******************************************************************************
        //FUNCTION  RestartSystem
        /*!
         \brief     Reloads and resets the system schdules
         
         \return    None.
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 18:07:11
        */
        //******************************************************************************
        void RestartSystem()
		{
			LARGE_INTEGER   lnInitTime;
            lnInitTime.QuadPart = 0;
			DWORD dwCounter=0;

			for (mapStringT2setStringT::iterator itMap=m_mapInstances.begin() , itMapEnd = m_mapInstances.end(); itMap != itMapEnd; ++itMap)
			{
				for(setStringT::iterator itSet=(*itMap).second.begin() , itSetEnd = (*itMap).second.end(); itSet != itSetEnd ; ++itSet, ++dwCounter)
				{
                    mapStringT2StringT::iterator itSchedKey = m_mapID2SchedulerKey.find((*itMap).first);

					if (itSchedKey == m_mapID2SchedulerKey.end()) {
						continue;
					}

                    CString strInstKey;
                    DWORD dwSchedulerTime = GetSchedulerValue( (*itMap).first, *itSet, (*itSchedKey).second );
                        
					if ( 0 != dwSchedulerTime ) {
						SetWaitableTimer(m_vecHandleTimer[dwCounter],&lnInitTime,(dwSchedulerTime*1000),NULL,NULL,TRUE);
					}
				}
			}
		}




	private:

		mapStringT2setStringT				                    m_mapInstances;
		mapStringT2StringT					                    m_mapID2SchedulerKey;
		vecHANDLE					                            m_vecHandleTimer;
        service_container                                       m_vecServices;
        service_type_container                                  m_vecServicesTypes;
        map_instance2definitions                                m_mapInstance2Definition;
	};



}}; //namespace