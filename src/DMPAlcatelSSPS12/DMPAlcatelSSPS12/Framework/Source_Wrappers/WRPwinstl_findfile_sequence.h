//******************************************************************************
// SRC-MODULE  : WRPwinstl_findfile_sequence.h
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Wrapps the stlsoft/winstl findfile_sequence.h, automaticaly "cleaning" the warnings
//
// CREATED ON  : 03/01/2007 15:14:33
//******************************************************************************



#pragma warning( push )
#pragma warning( disable : 4267 4996)
    #include <winstl/filesystem/findfile_sequence.hpp>
#pragma warning( pop)


/*

Sample Code:


void list_sub_directories(wchar_t const *dir)
{
    typedef winstl::findfile_sequence_w find_seq_t;

    find_seq_t  files(dir, L"*.*", find_seq_t::files);

    std::for_each(files.begin(), files.end(), dump_file);
}

void dump_file(wchar_t const *file)
{
    wprintf(L"%s\n", file);
}


*/