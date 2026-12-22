

//******************************************************************************
// SRC-MODULE  : Framework Utils
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Patterns Implementation - File Functor
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:        
    <functional>
*/
#include <functional>

#include "filename_functors.hpp.tmh"

namespace FrameworkUtils { namespace Filename {


    //******************************************************************************
    //CLASS    CheckExtension
    /*!
    \brief     Functor that Checks if FileName has a specific extension

    \note      

    \author    claudio.albuquerque
    \date      03/10/2007 18:59:56
    */
    //******************************************************************************
    class CheckExtension : public std::unary_function<TCHAR const*,bool>
    {
    private:
        typedef std::unary_function<TCHAR const*,bool>    baseClass;

    public:
        CheckExtension(const TCHAR* ptch):
            m_szExtensionString(ptch),
            m_ExtensionStringLength(_tcslen(ptch))
          {
          }

          baseClass::result_type operator()(baseClass::argument_type szFileName) const        
          {
              CString strFileName(szFileName);                      


              if ( strFileName.Right( (int) m_ExtensionStringLength).CompareNoCase(m_szExtensionString) == 0 )               
              {
                  return true;
              }

              return false;

          }

    private:
        size_t                  m_ExtensionStringLength;
        const TCHAR*            m_szExtensionString;

    };

    //******************************************************************************
    //CLASS    CheckExtensions
    /*!
    \brief     Functor that Checks if FileName has a specific extensions

    \note      

    \author    claudio.albuquerque
    \date      03/10/2007 18:59:56
    */
    //******************************************************************************
    class CheckExtensions : public std::unary_function<TCHAR const*,bool>
    {
    private:
        typedef std::unary_function<TCHAR const*,bool>    baseClass;

    public:
          CheckExtensions(const TCHAR* first_extension, const TCHAR* second_extension ):
            m_szFirstExtString(first_extension),
            m_FirstExtStringLength(_tcslen(first_extension)),
            m_szSecondExtString(second_extension),
            m_SecondExtStringLength(_tcslen(second_extension))
          {
          }

          baseClass::result_type operator()(baseClass::argument_type szFileName) const        
          {
              CString strFileName(szFileName);                      

              if (strFileName.Right( (int) m_FirstExtStringLength).CompareNoCase(m_szFirstExtString) == 0 ||
                  strFileName.Right( (int) m_SecondExtStringLength).CompareNoCase(m_szSecondExtString) == 0 )
              {
                  return true;
              }

              return false;
          }

    private:
        size_t                  m_FirstExtStringLength;
        const TCHAR*            m_szFirstExtString;
        size_t                  m_SecondExtStringLength;
        const TCHAR*            m_szSecondExtString;

    };

    //******************************************************************************
    //CLASS    AppendPrefix
    /*!
    \brief     Functor that Appends a Prefix to a file name

    \note      

    \author    claudio.albuquerque
    \date      03/10/2007 18:59:56
    */
    //******************************************************************************
    class AppendPrefix : public std::unary_function< std::pair<stringT,stringT> ,bool>
    {
    private:
        typedef std::pair<stringT,stringT>                                  parameter;
        typedef std::unary_function<parameter,bool>                         baseClass;

    public:
        AppendPrefix()
        {
        }

        baseClass::result_type operator()(parameter& szfileName_szprefix) const
        {
            return operator()(szfileName_szprefix.first, szfileName_szprefix.second);
        }

        baseClass::result_type operator()(stringT& szfileName, const stringT& szprefix) const
        {

            size_t Index = szfileName.rfind(_T('\\'));
            if (stringT::npos == Index) {
                Index = szfileName.rfind(_T('/'));
                if (stringT::npos == Index)   Index = 0;
            }

            if (-1 == szfileName.find(szprefix, Index) ) {
                szfileName.insert(Index+1,szprefix);

                return true;
            }

            return false;

        }
    };

}}; //End Namespace
