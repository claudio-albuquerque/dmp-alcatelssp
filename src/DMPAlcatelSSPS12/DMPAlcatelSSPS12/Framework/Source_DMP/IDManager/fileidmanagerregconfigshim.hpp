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
    #pragma message( "Defining DIRECTORIES_TOKENIZE_CHAR ';' as tokenizing char " )
#endif

#pragma warning( push )
#pragma warning( disable : 4290 )   //C++ exception specification ignored except to indicate a function is not __declspec(nothrow)
#pragma warning( disable : 4482 )   //nonstandard extension used: enum 'FrameworkUtils::Data::Parser::TokenItems' used in qualified name

/*! Direct Dependencies:
    RegistryFileIDManager.h
    Source/TException.h
    Source_Utils/Data/Parser/StringLists.h
*/

#include "Source_Utils/Data/StringListParser.h"

#include "RegistryFileIDManager.h"
#include "Source/TException.h"



#define     DIRECTORIES_TOKENIZE_CHAR                   L";"


#include "FileIDManagerRegConfigShim.hpp.tmh"

namespace FrameworkDMP { namespace IDManager {



//******************************************************************************
//CLASS     FileIDManagerRegConfigShim
/*!
 \brief     Global FileID Manager Registry Configuration Shim
 
 \note      
 
 \author    claudio.albuquerque
 \date      04/04/2007 16:08:58
*/
//******************************************************************************
template <class _TRegistryConfig>
class FileIDManagerRegConfigShim
{

public:
    typedef FrameworkUtils::Data::Parser::TokenList         storedproc_value_type;
    
    class storedproc_items_shim;

public:
    FileIDManagerRegConfigShim()
    {
        m_cReg.Initialize();
    }

    ~FileIDManagerRegConfigShim()
    {        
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
        if (m_cReg.GetValue(REG_KEY_BD_SP_CONNECTION_STRING,db_connection_string)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!", REG_KEY_BD_SP_CONNECTION_STRING);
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

    bool get_InstancesStoredProcedures(storedproc_value_type& stored_procedures ) const 
    {

        vecStringT vecSPList;

        if (m_cReg.GetValue(REG_KEY_BD_MANAGE_LIST,vecSPList)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!",REG_KEY_BD_MANAGE_LIST );
            return false;
        }
        
         
        using Data::Parser::StringList;

        StringList<2>  cDecodeFileLst (DIRECTORIES_TOKENIZE_CHAR);

        stored_procedures = cDecodeFileLst(vecSPList);

        return true;
    }


    stringT get_GlobalStoredProcedure() const throw(Exceptions::TExitException)
    {
        stringT retVal;

        if ( false == get_GlobalStoredProcedure(retVal)) {
            throw Exceptions::TExitException();
        }

        return retVal;
    }

    bool get_GlobalStoredProcedure(stringT& stored_procedures ) const 
    {

        if (m_cReg.GetValue(REG_KEY_BD_GLOBAL_MANAGER,stored_procedures)==false) {
            DoTraceMessage(FrameworkError, "Erro ao ler do registry o valor %!WSTR!",REG_KEY_BD_GLOBAL_MANAGER );
            return false;
        }

        return true;
    }

public:
    class storedproc_items_shim
    {
        typedef FrameworkUtils::Data::Parser::TokenItems        token_items;        
    public:
        

        static typename storedproc_value_type::value_type::const_reference get_StoredProcedure(storedproc_value_type::const_reference data) 
        {
            return data[token_items::Second];
        }

        static typename storedproc_value_type::value_type::const_reference  get_InstanceType(storedproc_value_type::const_reference data)
        {
            return data[token_items::First];
        }
    };


protected:
    RegistryFileIDManager<_TRegistryConfig>  m_cReg;
};



}}; //END Namespace

#pragma warning( pop )