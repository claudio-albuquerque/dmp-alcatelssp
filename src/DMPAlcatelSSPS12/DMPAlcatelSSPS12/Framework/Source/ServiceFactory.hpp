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
    TypeTraits.h
*/


#include "TypeTraits.h"


//TraceLog Message Definition
#include "ServiceFactory.hpp.tmh" 


namespace FrameworkService { namespace Factory {



    using namespace Traits;

    //////////////////////////////////////////////////////////////////////////
    //
    //  Type factory definition for service types
    //
    //////////////////////////////////////////////////////////////////////////
    template <  TCHAR const* tch_id,
                typename Y
    >
    class TTypeFactory
    {
    public:
        static TCHAR const* GetID() 
        {
            return tch_id;
        };

        static typename TTypeTraits<Y>::Ptr CreateType() 
        {
            return new Y();
        };
    };




    
//******************************************************************************
//CLASS     TServiceFactory
/*!
 \brief     Regular service factory for a single type service
 
 \note       _TService: Must Implement the following members
             -   Default Constructor
             -   bool Initialize()
             -   void Finalize()
             _RTRegister: Must be a SingletonPattern<> and implement the following members
             -   RegisterService()
             -   SetSystemThread()
 
 \author    claudio.albuquerque
 \date      06/23/2007 17:03:48
*/
//******************************************************************************
    template <  class _TService,
                TCHAR const* _TtchServiceID, 
                class _RTRegister    
    >
    class TServiceFactory
    {
        typedef typename TTypeTraits<_TService>                     ServiceTypeTraits;

    public:

        static void DeleteSpecificService(DWORD dw_srv_id,typename ServiceTypeTraits::Ptr p_service)
        {
            if (p_service==NULL) return;

            _RTRegister::GetInstance()->UnregisterService(dw_srv_id);

            p_service->Finalize();

            delete p_service;
        }

		static typename ServiceTypeTraits::Ptr CreateSpecificService(uint32_t un_srv_id,const stringT& rstr_id, const stringT& rstr_instance)
        {
            CString strReg;
            strReg.Format(_T("%s\\%s"),rstr_id.c_str(),rstr_instance.c_str());

            _RTRegister::GetInstance()->SetSystemThread(GetCurrentThreadId());

            typename ServiceTypeTraits::Ptr pService=new _TService();

            if (pService==NULL) {
                DoTraceMessage(FrameworkError,"Error could not create Service (CreateSpecificService)" );
                return NULL;
            }

            if (false == pService->Initialize(un_srv_id,rstr_id,rstr_instance,stringT(strReg)) ) {
                DoTraceMessage(FrameworkError,"Error could not initialize create service: %!WSTR! Instance Type: %!WSTR! ", rstr_id.c_str() ,rstr_instance.c_str() );
                RUNTIME_ASSERT(FALSE);
                pService->Finalize();
                delete pService;
                return NULL;            
            }
            
            //Register RunTime information regarding service
            CString strNewID;
            strNewID.Format(_T("%s %s (%s)"),_TtchServiceID,rstr_id.c_str(),rstr_instance.c_str());

			_RTRegister::GetInstance()->RegisterService(un_srv_id,strNewID);

            return pService;
        }
    };


}};