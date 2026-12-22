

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
    <atltime.h>
    "DataConversion.hpp"
*/

#include <functional>
#include <atltime.h>
#include "Source/DataConversion.hpp"

#include "file_functors.hpp.tmh"

namespace FrameworkUtils { namespace  File {



    //******************************************************************************
    //CLASS    RemoveExtension
    /*!
    \brief     Functor that Removes the final extension

    \note      

    \author    claudio.albuquerque
    \date      03/10/2007 18:59:56
    */
    //******************************************************************************
    class RemoveExtension : public std::unary_function<TCHAR const*,void>
    {
    private:
        typedef std::unary_function<TCHAR const*,void>          baseClass;


        const TCHAR* m_szExtensionString;
    public:
        RemoveExtension(const TCHAR* ptch):
          m_szExtensionString(ptch)
          {
          }

          baseClass::result_type operator()(baseClass::argument_type szFileName) const        
          {
              CString strNewFileName(szFileName);                      
              CString strOrigFileName(szFileName);            

              //strNewFileName.Delete((int)(strOrigFileName.GetLength()-_tcslen(IN_PROCESSING_ADD_EXTENSION)),(int)_tcslen(IN_PROCESSING_ADD_EXTENSION));
              strNewFileName.Delete((int)(strOrigFileName.GetLength()-_tcslen(m_szExtensionString)),(int)_tcslen(m_szExtensionString));

              if (MoveFile(strOrigFileName,strNewFileName)==FALSE) {
                  DoTraceMessage(LogError,"A renomeacao do ficheiro (%!WSTR!) falhou [(MS) - %!WINERROR!]",strOrigFileName, GetLastError()); 
              } else {
                  DoTraceMessage(LogDebug,"Ficheiro renomeado com sucesso"); 
              }

          }

    };



    //******************************************************************************
    //CLASS    ConcatExtension
    /*!
    \brief     Functor that concatenates the final extension

    \note      

    \author    claudio.albuquerque
    \date      03/10/2007 18:59:56
    */
    //******************************************************************************
    template<class T>
    class ConcatExtension : public std::unary_function<TCHAR const*,void>
    {
    private:
        typedef typename std::unary_function<TCHAR const*,void>         baseClass;

    public:
        ConcatExtension(const TCHAR* concat_extension, const TCHAR* exclude_extension, T& ref_store, const uint32_t un_max_files=INFINITE):
          m_szConcatExt(concat_extension),
              m_ConcatExtLength(_tcslen(concat_extension)),
              m_szExcludeExt(exclude_extension),
              m_ExcludeExtLength(_tcslen(exclude_extension)),
              m_refContainer(ref_store),
              m_unMaxNumberOfFiles(un_max_files)
          {
              RUNTIME_ASSERT(concat_extension != NULL);
          }



          ConcatExtension(const TCHAR* concat_extension, T& ref_store, const uint32_t un_max_files=INFINITE):
          m_szConcatExt(concat_extension),
              m_ConcatExtLength(_tcslen(concat_extension)),
              m_szExcludeExt(NULL),
              m_ExcludeExtLength(0),
              m_refContainer(ref_store),
              m_unMaxNumberOfFiles(un_max_files)
          {
              RUNTIME_ASSERT(concat_extension == NULL);
          }


          baseClass::result_type operator()(const baseClass::argument_type szFileName) const
          {
              if (m_unMaxNumberOfFiles == 0) return;

              CString strFileName(szFileName);

              if ( /*strFileName.Right( (int) m_ConcatExtLength).CompareNoCase(m_szConcatExt) == 0 || */
                  (NULL != m_szExcludeExt && strFileName.Right( (int) (m_ExcludeExtLength)).CompareNoCase(m_szExcludeExt)==0) )               
              {
                  return;
              }

              CString strNewFileName(strFileName);
              strNewFileName+=m_szConcatExt;


              if (MoveFile(strFileName,strNewFileName)==FALSE) {
                  DoTraceMessage(LogError,"A renomeacao do ficheiro (%!WSTR!) falhou [(MS) - %!WINERROR!]",strFileName, GetLastError()); 
                  return;
              } 

              DoTraceMessage(LogDebug,"Ficheiro renomeado com sucesso"); 

              m_refContainer.push_back(strNewFileName);

              m_unMaxNumberOfFiles--;

          }

    private:

        const TCHAR*            m_szConcatExt;
        size_t                  m_ConcatExtLength;

        const TCHAR*            m_szExcludeExt;
        size_t                  m_ExcludeExtLength;

        T&                      m_refContainer;
        mutable uint32_t        m_unMaxNumberOfFiles;

    };


    //******************************************************************************
    //CLASS    ConcatExtension <Specialization for void>
    /*!
    \brief     Functor that concatenates the final extension

    \note      

    \author    claudio.albuquerque
    \date      03/10/2007 18:59:56
    */
    //******************************************************************************
    template<>
    class ConcatExtension<void> : public std::unary_function<TCHAR const*,void>
    {
    private:
        typedef std::unary_function<TCHAR const*,void>           baseClass;


        const TCHAR*        m_szConcatExt;
        size_t              m_ConcatExtLength;

        const TCHAR*        m_szExcludeExt;
        size_t              m_ExcludeExtLength;

        mutable uint32_t    m_unMaxNumberOfFiles;

    public:
        ConcatExtension(const TCHAR* concat_extension, const TCHAR* exclude_extension, const uint32_t un_max_files=INFINITE):
          m_szConcatExt(concat_extension),
              m_ConcatExtLength(_tcslen(concat_extension)),
              m_szExcludeExt(exclude_extension),
              m_ExcludeExtLength(_tcslen(exclude_extension)),
              m_unMaxNumberOfFiles(un_max_files)
          {
              RUNTIME_ASSERT(concat_extension == NULL);
          }


          ConcatExtension(const TCHAR* concat_extension, const uint32_t un_max_files=INFINITE):
          m_szConcatExt(concat_extension),
              m_ConcatExtLength(_tcslen(concat_extension)),
              m_szExcludeExt(NULL),
              m_ExcludeExtLength(0),
              m_unMaxNumberOfFiles(un_max_files)
          {
              RUNTIME_ASSERT(concat_extension == NULL);
          }


          baseClass::result_type operator()(const baseClass::argument_type szFileName) const
          {
              if (m_unMaxNumberOfFiles == 0) return;

              CString strFileName(szFileName);

              if ( /*strFileName.Right( (int) m_ConcatExtLength-1).CompareNoCase(m_szConcatExt) == 0 || */
                  (m_szExcludeExt!=NULL && strFileName.Right( (int) (m_ExcludeExtLength-1)).CompareNoCase(m_szExcludeExt)==0) )               
              {
                  return;
              }

              CString strNewFileName(strFileName);
              strNewFileName+=m_szConcatExt;

              if (MoveFile(strFileName,strNewFileName)==FALSE) {
                  DoTraceMessage(LogError,"A renomeacao do ficheiro (%!WSTR!) falhou [(MS) - %!WINERROR!]",strFileName, GetLastError()); 
              } else {
                  DoTraceMessage(LogDebug,"Ficheiro renomeado com sucesso"); 
              }

              m_unMaxNumberOfFiles--;
          }
    };



    //******************************************************************************
    //CLASS    RenameFile
    /*!
    \brief     Functor that Renames a file name

    \note      

    \author    claudio.albuquerque
    \date      03/10/2007 18:59:56
    */
    //******************************************************************************
    class RenameFile : public std::unary_function< std::pair<stringT,stringT> ,bool>
    {
    private:
        typedef std::pair<stringT,stringT>                                  parameter;
        typedef std::unary_function<parameter,bool>                         baseClass;

    public:
        RenameFile()
        {
        }

        
        baseClass::result_type operator()(parameter& szfileName_szprefix) const
        {
            return operator()(szfileName_szprefix.first, szfileName_szprefix.second);
        }
        
        baseClass::result_type operator()(const stringT& szfileName, const stringT& sznewfilename) const
        {

            if (MoveFile(szfileName.c_str(),sznewfilename.c_str())==FALSE) {
                DoTraceMessage(LogError,"A renomeacao do ficheiro (%!WSTR!) falhou [(MS) - %!WINERROR!]",szfileName.c_str(), GetLastError()); 
                return false;
            } 

            DoTraceMessage(LogDebug,"Ficheiro renomeado com sucesso"); 

            return true;
        }

    };


    //******************************************************************************
    //CLASS    RenameFile
    /*!
    \brief     Functor that Renames a file name

    \note      

    \author    claudio.albuquerque
    \date      03/10/2007 18:59:56
    */
    //******************************************************************************
    class FileMove : public std::unary_function< std::pair<stringT,stringT> ,bool>
    {
    private:
        typedef std::pair<stringT,stringT>                                  parameter;
        typedef std::unary_function<parameter,bool>                         baseClass;

        stringT     m_strDestDir;
        bool        m_bRetryWithRenameFile;

    public:
        
        FileMove(const stringT& str_dest_dir = _T(""), bool b_retry_with_addext_to_time_value = false ):
            m_strDestDir(str_dest_dir),   
            m_bRetryWithRenameFile(b_retry_with_addext_to_time_value)
        {
        }

        baseClass::result_type operator()(stringT& str_file_name) const
        {
            if (false == m_strDestDir.empty()) {
                return false;
            }
            return operator()(str_file_name, m_strDestDir);
        }

        baseClass::result_type operator()(const stringT& str_file_name, const stringT& str_dest_dir) const
        {
            stringT::size_type pos = str_file_name.find_last_of(_T("\\/"));
            
            if ( stringT::npos == pos) {
                pos = 0;
            }
            
            stringT strDestFileDir  = str_dest_dir + str_file_name.substr(pos + 1,str_file_name.length() - pos );

            if ( TRUE == MoveFileEx(str_file_name.c_str(),strDestFileDir.c_str(),MOVEFILE_COPY_ALLOWED) ) {
                return true;
            }


            DoTraceMessage(LogError,"O Move do ficheiro %!WSTR! para %!WSTR! falhou [(MS) - %!WINERROR!]",str_file_name.c_str(),strDestFileDir.c_str(), GetLastError()); 

            if ( false == m_bRetryWithRenameFile) {
                return false;
            }

            CTime cCurTime = CTime::GetCurrentTime();
            cCurTime.Format(ConversionShims::CConverter::NoSpecialChars_Standard_DateTime_Format);
            strDestFileDir += cCurTime.Format(ConversionShims::CConverter::NoSpecialChars_Standard_DateTime_Format).GetString();


            if ( TRUE == MoveFileEx(str_file_name.c_str(),strDestFileDir.c_str(),MOVEFILE_COPY_ALLOWED) ) {
                return true;
            }

            DoTraceMessage(LogError,"O Move do ficheiro %!WSTR! para %!WSTR! falhou [(MS) - %!WINERROR!]",str_file_name.c_str(),strDestFileDir.c_str(), GetLastError()); 

            return true;
        }

    };




}};