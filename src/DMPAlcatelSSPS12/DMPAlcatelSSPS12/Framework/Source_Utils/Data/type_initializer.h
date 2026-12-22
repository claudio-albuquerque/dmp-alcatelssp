//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Provide a generic interface to allow for a init of any data type
//
// CREATED ON  : 03/30/2007 0:38:55
//******************************************************************************

#pragma once


#define TYPE_INITIALIZER_INCLUDED


class type_initializer
{
public:
    type_initializer() {};

    ~type_initializer() {};
       

    inline void init(uint8_t& data)
    {
        data = 0;
    }

    inline void init(wchar_t& data)
    {
        data = L'\0';
    }


    inline void init(uint16_t& data)
    {
        data = 0;
    }

    inline void init(uint32_t& data)
    {
        data = 0;
    }

    inline void init(uint64_t& data)
    {
        data = 0;
    }

    inline void init(sint8_t& data)
    {
        data = 0;
    }

    inline void init(sint16_t& data)
    {
        data = 0;
    }

    inline void init(sint32_t& data)
    {
        data = 0;
    }

    inline void init(sint64_t& data)
    {
        data = 0;
    }

    template <size_t _Tsize>
    static void init(TCHAR (&arData)[_Tsize])
    {
        if (_Tsize == 0) return;

        arData[0] = _T('\0');
    }

    static void init(DBTIMESTAMP& data)
    {
        data.year = 1900;
        data.month = 1;
        data.day = 1;
        data.hour = 0;
        data.minute = 0;
        data.second = 0;
        data.fraction = 0;
    }

    static void init(float& data)
    {
        data = 0.0;
    }

    static void init(double& data)
    {
        data = 0.0;
    }

    template <typename _TData>
    static void init(_TData& data)
    {     
        memset (&data,0,sizeof(_TData));
    }
    





};