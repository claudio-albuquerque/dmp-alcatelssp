//******************************************************************************
// SRC-MODULE  : WRPboost_memory.h
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Wrapps the boost/tr1/memory.hpp.
//
// CREATED ON  : 03/01/2007 15:14:33
//******************************************************************************

#pragma once

#pragma warning( push )
    #include <boost/tr1/memory.hpp>
#pragma warning( pop)


/*

Sample Code:

//NULL Byte Pointer
std::tr1::shared_ptr<BYTE>((BYTE*) NULL);

//Byte Pointer with a specific Resource Release functor
std::tr1::shared_ptr<BYTE> pbtBuffer(lpFileBuffer, ResourceRelease::FileMapping(hFileMap) );




*/