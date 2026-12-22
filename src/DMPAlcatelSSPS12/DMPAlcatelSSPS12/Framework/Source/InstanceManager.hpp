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
#include "InstanceManager.hpp.tmh"

namespace FrameworkService {  namespace InstanceManager {



	using namespace FrameworkPatterns;
	using namespace Traits;
    using namespace Registry;
    



//******************************************************************************
//CLASS     TMsgManager
/*!
\brief      Static instance manager, implements only functionality regarding the messaging
 
 \note      _TSrvHandler-
            _TBaseSrv   - class that implements the service, it's used to extract the type definitions from TSrvTraits template
            _TRegConfig - registry configuration
 
 \author    claudio.albuquerque
 \date      03/10/2007 16:35:29
*/
//******************************************************************************
    template <	class _TBaseSrv, 
                class _TSrvHandler, 
                class _TSrvFactory,
                class _TRegConfig  
    >
    class __declspec(deprecated("this class is deprecated")) TMsgManager
	{ 
    private:
        
        typedef typename TTypeTraits<_TBaseSrv>                                                             ServiceTypeTraits;

        typedef std::vector<typename  ServiceTypeTraits::Ptr>                                               vecServices;


	public:


        //******************************************************************************
        //FUNCTION  TMsgHandler
        /*!
         \brief     Constructor
         
         \return    None.
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 17:08:31
        */
        //******************************************************************************
        TMsgManager(void)
		{
		}



        //******************************************************************************
        //FUNCTION  ~TMsgHandler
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
        virtual ~TMsgManager(void)
		{
			for (unsigned n=0;n<m_vecServiceList.size();n++)
			{
				ServiceTypeTraits::Ptr pMoni=m_vecServiceList[n];
				_TSrvFactory::DeleteSpecificService(n,pMoni);
			}
			m_vecServiceList.clear();

		}


        //******************************************************************************
        //FUNCTION  Initialize
        /*!
         \brief     Get the instances available configured in the registry
                    Use TRegistryEnumerator to BuildKeyList
         
         \param     ref_set - List of String Instances
         
         \return    bool - true if successful, false otherwise
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 17:11:39
        */
        //******************************************************************************
        bool Initialize(const setCString& ref_set)
		{
			TRegistryEnumerator< _TRegConfig > cRegEnumerator;

			m_mapInstances=cRegEnumerator.BuildKeyList(ref_set);

			if (AnyInstances()==false) {
				return false;
			}


			return true;
		}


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
        bool AnyInstances(void) const
		{
			bool bInstances=true;
			for (mapCString2setCString::const_iterator it=m_mapInstances.begin(), itEnd = m_mapInstances.end(); it != itEnd; ++it)
			{
				bInstances |= !(*it).second.empty();
			}

			return bInstances;
		}




        //******************************************************************************
        //FUNCTION  CreateServices
        /*!
         \brief     Calls _TServiceHandler::CreateSpecificService to create all the Services 
         
         \return    bool - true if successful, false otherwise
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 17:22:02
        */
        //******************************************************************************
        bool CreateServices(void)
		{
			if (m_mapInstances.empty()==true) {
                DoTraceMessage (FrameworkError,"System not initialized properly: Initalize method not called or was not sucessful" );
				return false;
			}

			for (mapCString2setCString::iterator itMap=m_mapInstances.begin(), itMapEnd = m_mapInstances.end(); itMap != itMapEnd ; ++itMap)
			{
				for(setCString::iterator itSet = (*itMap).second.begin(), itSetEnd = (*itMap).second.end() ; itSet != itSetEnd ; ++itSet)
				{

					//Initialize all the diferent services
					ServiceTypeTraits::Ptr pBase = _TSrvFactory::CreateSpecificService((DWORD)m_vecServiceList.size(),(*itMap).first,*itSet);	

					if (pBase==NULL) {
                        DoTraceMessage(FrameworkError, "Error Creating  Base Service: StartSpecificServices" );	
						continue;
					}

					m_vecServiceList.push_back(pBase);

				}
			}

			return true;
		}




        //******************************************************************************
        //FUNCTION  StartMessageLoop
        /*!
        \brief     Waits for a message to arrive dispaching it to _TServiceHandler::MessageEvent
                    for decoding
          
         \return    bool - true if successful, false otherwise
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 17:26:07
        */
        //******************************************************************************
        bool StartMessageLoop(void)
		{
			if (m_mapInstances.empty()==true) {
                DoTraceMessage(FrameworkError,"System not initialized properly: Initalize method not called or was not sucessful");
				return false;
			}

			RunTimeGlobals::GetInstance().SetSystemInitialized();
			bool bContinueLoop=true;

			//Init thread message queue
			MSG msg;
			PeekMessage(&msg,NULL,0,0,PM_NOREMOVE);

			while (bContinueLoop) {

				DWORD dwWaitRet=MsgWaitForMultipleObjectsEx(0,NULL,INFINITE,QS_ALLPOSTMESSAGE,MWMO_INPUTAVAILABLE);

				if (dwWaitRet==WAIT_OBJECT_0)
				{

					const vecServices &vecTmpServices=m_vecServiceList;

					GetMessage(&msg,NULL,0,0);

					bool bRetVal=false;

					if (_TSrvHandler::MessageEvent<_TBaseSrv>(vecTmpServices,msg,bRetVal)==true) {
						return bRetVal;
					}

					continue;
				}

                DoTraceMessage (FrameworkFatal, "MsgWaitForMultipleObjectsEx did not return a valid value: Exiting message/event loop" );

				return true;
			} //while    

			return true;
		}



	private:

		mapCString2setCString				                    m_mapInstances;
        vecServices                                             m_vecServiceList;

	};




//******************************************************************************
//CLASS     TMsgTimerHandler
/*!
\brief      Static instance manager, implements only functionality regarding the messaging
 
 \note      _TSrvHandler-
            _TBaseSrv   - class that implements the service, it's used to extract the type definitions from TSrvTraits template
            _TRegConfig - registry configuration
 
 \author    claudio.albuquerque
 \date      03/10/2007 16:35:29
*/
//******************************************************************************
    template <	class _TBaseSrv, 
                class _TSrvHandler, 
                class _TSrvFactory,
                class _TRegConfig                
    >
    class __declspec(deprecated("TMsgTimerManager is deprecated, please use new service builder")) TMsgTimerManager: 
        public TAsyncNotifier < TStaticMultiMonitoringNotifier < TRegistryMonitoring<_TRegConfig> > >
	{
    private:

        typedef TAsyncNotifier< TStaticMultiMonitoringNotifier< TRegistryMonitoring<_TRegConfig> > >        baseClass;
        
        typedef typename TTypeTraits<_TBaseSrv>                                                             ServiceTypeTraits;
        
        typedef std::vector<typename  ServiceTypeTraits::Ptr>                                               vecServices;
        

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
        TMsgTimerManager()
		{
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
		virtual ~TMsgTimerManager()
		{
			for (unsigned int unIndex=0; unIndex<m_vecServiceList.size(); ++unIndex)
			{
				ServiceTypeTraits::Ptr pMoni=m_vecServiceList[unIndex];
				_TSrvFactory::DeleteSpecificService(unIndex,pMoni);
			}
			m_vecServiceList.clear();

			for (unsigned int unIndex=0; unIndex<m_vecHandleTimer.size(); ++unIndex)
			{
				CloseHandle(m_vecHandleTimer[unIndex]);
			}
			m_vecHandleTimer.clear();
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
        bool Initialize(const setCString& ref_set)
		{

			TRegistryEnumerator< _TRegConfig > cRegEnumerator;

			
			setStringT setParam;
			for (setCString::const_iterator it = ref_set.begin(), itEnd = ref_set.end(); it != itEnd ; ++it)
			{
				setParam.insert(stringT(*it));
			}
			mapStringT2setStringT retval = cRegEnumerator.BuildKeyList(setParam);


			m_mapInstances.clear();
			for (mapStringT2setStringT::const_iterator it = retval.begin(), itEnd = retval.end(); it != itEnd ; ++it)
			{
				setCString setSecondParam; 
				for (	setStringT::const_iterator itInternal = (*it).second.begin(), itInternalEnd = (*it).second.end();
						itInternal  != itInternalEnd ;
						++itInternal)
				{
					setSecondParam.insert((*itInternal).c_str());
				}
				m_mapInstances.insert(mapCString2setCString::value_type((*it).first.c_str(),setSecondParam));
			}


			if (AnyInstances()==false) {
				return false;
			}


			return true;
		}

	

        //******************************************************************************
        //FUNCTION  CreateServices
        /*!
        \brief     Calls _TServiceHandler::CreateSpecificService to create all the Services 
                   Calls InitializeTimer to initialize timer related with service  

        \return    bool - true if successful, false otherwise

        \note      None

        \author    claudio.albuquerque
        \date      03/10/2007 17:22:02
        */
        //******************************************************************************
        bool CreateServices(mapCString2CString& rmap_id2schedulerkey )
		{
			if (m_mapInstances.empty()==true) {
                DoTraceMessage(FrameworkError,"System not initialized properly: Initalize method not called or was not sucessful" );
				return false;
			}


			for (mapCString2setCString::iterator itMap=m_mapInstances.begin(), itMapEnd = m_mapInstances.end(); itMap != itMapEnd; ++itMap)
			{
				for(setCString::iterator itSet=(*itMap).second.begin() , itSetEnd = (*itMap).second.end() ; itSet != itSetEnd ; ++itSet)
				{

					mapCString2CString::iterator itSchedKey=rmap_id2schedulerkey.find((*itMap).first);
					if (itSchedKey==rmap_id2schedulerkey.end()) {
						return false;
					}

					if (InitializeTimer((*itMap).first,*itSet,(*itSchedKey).second)!=true) {
						continue;
					}

					//Initialize all the diferent services
                    // TODO: Finalize stringT conversion
					ServiceTypeTraits::Ptr pBase=_TSrvFactory::CreateSpecificService((uint32_t)m_vecServiceList.size(),stringT((*itMap).first),stringT(*itSet) );

					if (pBase==NULL) {
                        DoTraceMessage(FrameworkError,"Error Creating  Base Service: StartSpecificServices" );	
					}

					m_vecServiceList.push_back(pBase);

				}
			}

			m_mapID2SchedulerKey=rmap_id2schedulerkey;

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
                DoTraceMessage(FrameworkError,"System not initialized properly: Initalize method not called or was not sucessful" );
				return false;
			}
			if (m_vecHandleTimer.empty()==true) {
                DoTraceMessage(FrameworkError,"Services were not created properly: CreateServices method not called or was not sucessful" );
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

                    if (m_vecServiceList[dwWaitRet-WAIT_OBJECT_0]!=NULL) {
                        _TSrvHandler::RunEvent<_TBaseSrv> (m_vecServiceList[dwWaitRet-WAIT_OBJECT_0]);
                    } else {
                        DoTraceMessage(FrameworkError,"Service: StartSpecificServices" );	
                    }
					

					continue;
				}

				if (dwWaitRet==WAIT_OBJECT_0+m_vecHandleTimer.size())
				{

					const vecServices &vecTmpServices=m_vecServiceList;

					GetMessage(&msg,NULL,0,0);

					switch(msg.message) 
					{
					case ThreadMessages::unWM_TIMER_CHANGED:
						RestartSystem();
						break;
					default:
						{
							bool bRetVal=false;

							if (_TSrvHandler::MessageEvent<_TBaseSrv> (vecTmpServices,msg,bRetVal)==true) {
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
			for (mapCString2setCString::const_iterator it = m_mapInstances.begin() , itEnd = m_mapInstances.end(); it != itEnd; ++it)
			{
				bInstances|= !(*it).second.empty();
			}

			return bInstances;
		}



        //******************************************************************************
        //FUNCTION  InitializeTimer
        /*!
         \brief     Returns true if instances are available/configured in the registry false otherwise
         
         \param     rstr_id -       Instance ID
         \param     rstr_instance - Instance Name
         \param     rstr_schedkey - registry schedule key
         
         \return    bool - true if successful, false otherwise
         
         \note      None
         
         \author    claudio.albuquerque
         \date      03/10/2007 18:04:45
        */
        //******************************************************************************
        bool InitializeTimer(const CString& rstr_id,const CString& rstr_instance, const CString& rstr_schedkey)
		{
			DWORD dwSchedulerTime;
			CString strInstKey;
			LARGE_INTEGER   lnInitTime;


			CRegKey cReg;

			strInstKey.Format(_T("%s\\%s\\%s"),_TRegConfig::GetBaseRegistryKey(),rstr_id,rstr_instance);


			if (cReg.Open(_TRegConfig::GetBaseKey(),strInstKey,KEY_READ)!=ERROR_SUCCESS) {
				RUNTIME_ASSERT(FALSE);
                DoTraceMessage(FrameworkError,"Erro a abrir a key do SchedulerTime da configuracao: A temporizacao do tempo de pooling à base de dados dos subscribers é zero, que significa Thread Inactiva" );
				dwSchedulerTime=0;
			}

			if (cReg.QueryDWORDValue(rstr_schedkey,dwSchedulerTime)!=ERROR_SUCCESS)
			{
				RUNTIME_ASSERT(FALSE);
                DoTraceMessage(FrameworkError,"Erro a ler SchedulerTime da configuracao: A temporizacao do tempo de pooling à base de dados dos subscribers é zero, que significa Thread Inactiva" );
				dwSchedulerTime=0;
			}



			HANDLE hTimer=CreateWaitableTimer(NULL,FALSE,NULL);
			if (hTimer==NULL) {
				DoTraceMessage(FrameworkError,"Could not CreateWaitableTimer");
				return false;
			}

			m_vecHandleTimer.push_back(hTimer);

			if (dwSchedulerTime!=0) {
                const int nTimerUnits=10000000;
                lnInitTime.QuadPart= -((LONGLONG)(dwSchedulerTime*nTimerUnits));

				SetWaitableTimer(hTimer,&lnInitTime,(dwSchedulerTime*1000),NULL,NULL,TRUE);
			}

			return true;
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
			DWORD dwCounter=0;
			//BUG: dwCounter wasn't incremented, verify if its correct.

			for (mapCString2setCString::iterator itMap=m_mapInstances.begin() , itMapEnd = m_mapInstances.end(); itMap != itMapEnd; ++itMap)
			{
				for(setCString::iterator itSet=(*itMap).second.begin() , itSetEnd = (*itMap).second.end(); itSet != itSetEnd ; ++itSet, ++dwCounter)
				{
					mapCString2CString::iterator itSchedKey=m_mapID2SchedulerKey.find((*itMap).first);

					if (itSchedKey==m_mapID2SchedulerKey.end()) {
						break;
					}

					DWORD dwSchedulerTime;
					CString strInstKey;


					strInstKey.Format(_T("%s\\%s\\%s"),_TRegConfig::GetBaseRegistryKey(),(*itMap).first,(*itSet));

					CRegKey cReg;
					if (cReg.Open(_TRegConfig::GetBaseKey(),strInstKey,KEY_READ)!=ERROR_SUCCESS) {
						RUNTIME_ASSERT(FALSE);
                        DoTraceMessage(FrameworkError,"Erro a abrir a key do SchedulerTime da configuracao: A temporizacao do tempo de pooling à base de dados dos subscribers é zero, que significa Thread Inactiva" );
					}

					if (cReg.QueryDWORDValue((*itSchedKey).second,dwSchedulerTime)!=ERROR_SUCCESS)
					{
						RUNTIME_ASSERT(FALSE);
                        DoTraceMessage(FrameworkError,"Erro a ler SchedulerTime da configuracao: A temporizacao do tempo de pooling à base de dados dos subscribers é zero, que significa Thread Inactiva" );
						dwSchedulerTime=0;
					}


					const int nTimerUnits=10000000;
					lnInitTime.QuadPart= -((LONGLONG)(dwSchedulerTime*nTimerUnits));

					if (dwSchedulerTime!=0) {
						SetWaitableTimer(m_vecHandleTimer[dwCounter],&lnInitTime,(dwSchedulerTime*1000),NULL,NULL,TRUE);
					} else {
						CancelWaitableTimer(m_vecHandleTimer[dwCounter]);
					}
				}
			}


		}




	private:

		mapCString2setCString				                    m_mapInstances;
		mapCString2CString					                    m_mapID2SchedulerKey;
		vecHANDLE					                            m_vecHandleTimer;
        vecServices                                             m_vecServiceList;
	};



}}; //namespace