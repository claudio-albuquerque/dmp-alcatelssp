
//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : IDManager Definition
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif



namespace FrameworkDMP { namespace IDManager {



    struct IIDManager
    {
        static const TCHAR      GLOBAL_MANAGER[];

        virtual sint64_t   GetNextID(const stringT& inst_type) = 0;
    };    

    const TCHAR __declspec(selectany) IIDManager::GLOBAL_MANAGER[] = {_T("FileIDGlobalManager")};

}}; 