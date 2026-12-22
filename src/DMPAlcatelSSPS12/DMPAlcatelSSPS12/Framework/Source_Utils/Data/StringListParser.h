
#pragma once

//******************************************************************************
// SRC-MODULE  : Framework DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : String Lists Data Parsers
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


#include <vector>
#include <functional>

namespace FrameworkUtils { namespace  Data { namespace Parser {





    typedef     vecStringT                                      Tokens;

    typedef     std::vector<Tokens>                             TokenList;

    enum        TokenItems {First=0, Second=1, Third=2, Forth=3};

    template <size_t _TNumberOfTokens>
    class StringList:  public std::unary_function<vecStringT,TokenList >
    {
    private:
        typedef unary_function<vecStringT,TokenList>    baseClass;

        const TCHAR*    m_ptchTokenizeChar;

    public:

        StringList(const TCHAR* tokenize_char): m_ptchTokenizeChar(tokenize_char)
        {}


        baseClass::result_type operator()(const baseClass::argument_type& string_list) const
        {
            TokenList              RetVal;

            for (baseClass::argument_type::const_iterator itDir = string_list.begin(), itDirEnd = string_list.end(); itDir!=itDirEnd; ++itDir)
            {
                int nTokenPos(0);
                CString strTmp((*itDir).c_str());
                vecStringT Tokens;


                for (size_t unIndex = 0; unIndex < _TNumberOfTokens; ++unIndex) 
                {
                    Tokens.push_back ( stringT ((strTmp.Tokenize(m_ptchTokenizeChar,nTokenPos)).Trim()) );
                }
                
                RetVal.push_back(Tokens);
            }

            return RetVal;
        }

    };


}}};