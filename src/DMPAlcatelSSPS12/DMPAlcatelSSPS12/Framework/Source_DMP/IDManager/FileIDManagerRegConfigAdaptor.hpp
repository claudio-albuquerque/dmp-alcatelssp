//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Database Cache Config Shims Implementation
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#pragma warning( push )
#pragma warning( disable : 4290 )   //C++ exception specification ignored except to indicate a function is not __declspec(nothrow)

/*! Direct Dependencies:
    RegistryFileIDManager.h
    ./Source/TException.h
*/


#include "RegistryFileIDManager.h"
#include "./Source/TException.h"




#include "FileIDManagerRegConfigAdaptor.hpp.tmh"


namespace FrameworkDMP { namespace IDManager {


//******************************************************************************
//CLASS     FileIDManagerRegConfigAdaptor
/*!
\brief     Global FileID Manager Registry Configuration Adaptor

\note      

\author    claudio.albuquerque
\date      04/04/2007 16:08:58
*/
//******************************************************************************

    __declspec(selectany) extern const wchar_t       szStandard_Connection_String[]		            =   {L"DBConnectionSP"};
    __declspec(selectany) extern const wchar_t       szStandard_FileID_Stored_Procedure[]		    =   {L"GetMaxIDSP"};

    template <  class _TRegistry,
                const wchar_t*  _TSP_REG_KEY = szStandard_FileID_Stored_Procedure,
                const wchar_t*  _TDB_REG_KEY = szStandard_Connection_String>                
    class FileIDManagerRegConfigAdaptor
    {
    public:
          typedef vecpairStringT                storedproc_value_type;

          class storedproc_items_shim;

    public:

          FileIDManagerRegConfigAdaptor():
            m_pReg(NULL)
          {
          }

          ~FileIDManagerRegConfigAdaptor()
          {        
          }

          bool Initialize (const _TRegistry& adapted_registry, const stringT& instance_type )
          {

              m_pReg = &adapted_registry;
              m_strInstanceType = instance_type;

              return true;
          }

          stringT get_DatabaseConnection() const throw(Exceptions::TExitException) 
          {
              stringT retVal;

              if ( false == get_DatabaseConnection(retVal)) {
                  throw Exceptions::TExitException();
              }

              return retVal;
          }

          bool get_DatabaseConnection(stringT& db_connection_string) const
          {
              if (m_pReg->GetValue(_TDB_REG_KEY,db_connection_string)==false) {
                  DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!", _TDB_REG_KEY);
                  return false;
              }

              return true;
          }

          storedproc_value_type get_InstancesStoredProcedures() const throw(Exceptions::TExitException)
          {
              storedproc_value_type retVal;

              if ( false == get_InstancesStoredProcedures(retVal)) {
                  throw Exceptions::TExitException();
              }

              return retVal;

          }

          bool get_InstancesStoredProcedures(storedproc_value_type& stored_procedure ) const 
          {
              stringT strSP;

              if (m_pReg->GetValue(_TSP_REG_KEY,strSP)==false) {
                  DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!",_TSP_REG_KEY );
                  return false;
              }

              stored_procedure.push_back(storedproc_value_type::value_type(m_strInstanceType,strSP));

              return true;

          }

    
    public:
        class storedproc_items_shim
        {
            typedef FrameworkUtils::Data::Parser::TokenItems        token_items;        
        public:


            static typename const storedproc_value_type::value_type::second_type& get_StoredProcedure(storedproc_value_type::const_reference data) 
            {
                return data.second;
            }

            static typename const storedproc_value_type::value_type::first_type&  get_InstanceType(storedproc_value_type::const_reference data)
            {
                return data.first;
            }
        };


    protected:
        const   _TRegistry      *m_pReg;
        stringT                 m_strInstanceType;
    };

    


}}; //END Namespace

#pragma warning( pop )