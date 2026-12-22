
//******************************************************************************
// SRC-MODULE  : Framework - Utils
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Resource Release Functors
//
// CREATED ON  : 03/30/2007 0:38:55
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
*/



namespace FrameworkUtils  { namespace ResourceRelease {


    class FileMapping
    {
    private:
        HANDLE m_hFile;

    public:
        FileMapping(HANDLE h_file) : m_hFile(h_file)
        {}

        void operator()(BYTE *res)
        {            
            UnmapViewOfFile(res);

            CloseHandle(m_hFile);
        }
    };



}}; //End namespace