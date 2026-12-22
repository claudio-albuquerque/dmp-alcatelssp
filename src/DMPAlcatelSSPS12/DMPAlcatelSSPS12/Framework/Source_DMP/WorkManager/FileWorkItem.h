//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.1
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Definition of the FileWorkItem 
//               Update to work with shared_ptr<>
//
// CREATED ON  : 03/30/2007 0:38:55
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    <vector>
    <boost/tr1/memory.hpp>
*/

#include <vector>
#include "Source_Utils/Memory/shared_buffer.h"


namespace FrameworkDMP { namespace WorkManager {

    using namespace FrameworkUtils;

    struct FileWorkItem 
    {
        Memory::shared_buffer<BYTE> cBuffer;

        stringT                 strFileName;
    };

    typedef std::vector<FileWorkItem>           vecFileWorkItems;


    inline stringT get_filename(const FileWorkItem& ref) 
    {
        return ref.strFileName;
    }

    inline stringT get_filename(const FileWorkItem* p_wkr) 
    {
        return get_filename(*p_wkr);
    }
    
    inline Memory::shared_buffer<BYTE> get_buffer(const FileWorkItem& ref) 
    {
        return ref.cBuffer;
    }

    inline Memory::shared_buffer<BYTE> get_buffer(const FileWorkItem* p_wkr) 
    {
        return get_buffer(*p_wkr);
    }
    
   
    inline void set_buffer(FileWorkItem& ref, const Memory::shared_buffer<BYTE>& buffer) 
    {
        ref.cBuffer = buffer;
    }

    inline void set_buffer(FileWorkItem* p_wkr, const Memory::shared_buffer<BYTE>& buffer) 
    {
        set_buffer(*p_wkr,buffer);
    }


//     inline uint32_t get_buffersize(const FileWorkItem& ref) 
//     {
//         return ref.unBufferSize;
//     }
// 
//     inline uint32_t get_buffersize(const FileWorkItem* p_wkr) 
//     {
//         return get_buffersize(*p_wkr);
//     }

}};