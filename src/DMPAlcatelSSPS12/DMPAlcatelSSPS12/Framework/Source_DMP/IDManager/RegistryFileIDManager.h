//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : FileID Manager Config 
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    RegistryMapper.h
*/


#include "./Source_Utils/Registry/RegistryMapper.h"


namespace FrameworkDMP { namespace IDManager {



#define REG_KEY_BD_SP_CONNECTION_STRING			    _T("DBConnectionSP")
#define REG_KEY_BD_MANAGE_LIST                      _T("TypeInstancesManagersIDSPList")
#define REG_KEY_BD_GLOBAL_MANAGER                   _T("GlobalManagerIDSP")

template <class _TRegistryConfig>
class RegistryFileIDManager : public Registry::TRegistryMapper<_TRegistryConfig>
{
public:


    BEGIN_REG_MAP_KEYS(_T("General\\GlobalFileIDManager"))
        ENCRYPTED_REG_VALUE( REG_KEY_BD_SP_CONNECTION_STRING)
        REG_VALUE(REG_KEY_BD_MANAGE_LIST)
        REG_VALUE(REG_KEY_BD_GLOBAL_MANAGER)
    END_REG_MAP_KEYS

public:
    RegistryFileIDManager (void)
    {
    }
    
    ~RegistryFileIDManager(void)
    {

    }
};


}}; //END Namespace