//******************************************************************************
// SRC-MODULE  : Framework DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : File List Config Interpreter
//
// CREATED ON  : 03/10/2007 18:43:29
//******************************************************************************


#pragma once

/*! Direct Dependencies:        
    <functional>
    <vector>
    "Source_Wrappers/WRPwinstl_findfile_sequence.h"
*/

#include <functional>
#include <vector>

#include "Source_Wrappers/WRPwinstl_findfile_sequence.h"

#include "FileListHelpers.hpp.tmh"

namespace FrameworkDMP { namespace  Config {


    class DecodeComposedStringList:  public std::unary_function<vecStringT,vecpairStringT>
    {

    private:
        typedef unary_function<vecStringT,vecpairStringT>    baseClass;

        const TCHAR*    m_ptchTokenizeChar;

    public:
        

        DecodeComposedStringList(const TCHAR* tokenize_char): m_ptchTokenizeChar(tokenize_char)
        {}

    
        baseClass::result_type operator()(const baseClass::argument_type& vec_source_dirs_prefix) const
        {
            vecpairStringT              vecSourceDirs2Prefix;

            for (baseClass::argument_type::const_iterator itDir = vec_source_dirs_prefix.begin(), itDirEnd = vec_source_dirs_prefix.end(); itDir!=itDirEnd; ++itDir)
            {
                int nTokenPos(0);
                CString strTmp((*itDir).c_str());
                
                pairStringT container;

                container.first = (strTmp.Tokenize(m_ptchTokenizeChar,nTokenPos)).Trim();
 
                container.second = (strTmp.Tokenize(m_ptchTokenizeChar,nTokenPos)).Trim();

                vecSourceDirs2Prefix.push_back(container);
            }

            return vecSourceDirs2Prefix;
        }

    };

    
    template <  typename  _TDecoderFunctor,
                size_t    _TDirIndex = 0>
    class FileListManager
    {
    public:

        //template <size_t _TDirIndex>
        class decoder_shim_imp 
        {
        public:
            template <typename _TType> 
            static typename _TType::const_reference get_directory(const typename _TType& data)
            {
                return data[_TDirIndex];
            }
        };

        typedef typename _TDecoderFunctor                   decoder;
        typedef typename decoder_shim_imp                   decoder_shim;
        typedef typename _TDecoderFunctor::result_type      decoder_result_type;

    private:
        typedef std::vector<decoder_result_type>                 dir_file_lst;
        
    public:

        template<typename _TParam>
        FileListManager(const _TParam& param ): m_DecodeFunctor(param)
        {
        }

        
        decoder_result_type BuildFileList (const vecStringT& source_dirs, const stringT& file_mask, DWORD dwMaxFilesPerDir)
        {
            using FrameworkUtils::Filename::CheckExtensions;
            using namespace FrameworkRunningConfig::DMP::Files;     //Allow for simpler use of szIN_PROCESSING_ADD_EXTENSION

            dir_file_lst                       cDirsFileList;

            unsigned int                       unSearchCount(0);
            CheckExtensions                    cExcludedExtensions(szIN_PROCESSING_ADD_EXTENSION, szPROCESSED_ADD_EXTENSION);

            //! Expected that filename will be on position [0] and rename item on position [1]
            decoder_result_type                SourceDirs = m_DecodeFunctor(source_dirs);

            for (decoder_result_type::const_iterator itDir=SourceDirs.begin(), itDirEnd = SourceDirs.end(); itDir != itDirEnd; ++itDir)    
            {

                winstl::findfile_sequence_w  seqInprocFiles ( c_str_data( decoder_shim::get_directory((*itDir)) ), file_mask.c_str(), winstl::findfile_sequence_w::files);

                DoTraceMessage(LogInfo,"Procura: %!WSTR! Directoria: %!WSTR!", file_mask.c_str(), c_str_data( decoder_shim::get_directory((*itDir)) ));
                
                cDirsFileList.push_back(decoder_result_type());
                
                decoder_result_type&  refDirList = cDirsFileList[unSearchCount];

                unsigned int unFileCount(0);

                for (winstl::findfile_sequence_w::const_iterator it = seqInprocFiles.begin(), itEnd = seqInprocFiles.end(); 
                    it != itEnd && unFileCount < dwMaxFilesPerDir ; ++it)
                {
                    if ( false == cExcludedExtensions(*it) )    {

                        decoder_result_type::value_type vecItems( (*itDir).size() + 1 );

                        vecItems[0] = stringT( (*it) );

                        if (vecItems.size() > 1 ) {
                            std::copy((*itDir).begin(), (*itDir).end(), ++(vecItems.begin()) );
                        }                       

                        refDirList.push_back(vecItems);

                        ++unFileCount;
                    }
                }

                ++unSearchCount;
            }

            //
            // Fair Distribuition
            //
            std::vector < decoder_result_type::const_iterator > vecWhere;
            std::vector < decoder_result_type::const_iterator > vecEnd;
            unsigned int FileLstCount(0);

            for (dir_file_lst::const_iterator itDirLst = cDirsFileList.begin(), itDirLstEnd = cDirsFileList.end(); itDirLst!=itDirLstEnd; ++itDirLst, ++FileLstCount)
            {
                vecWhere.push_back( (*itDirLst).begin() );
                vecEnd.push_back( (*itDirLst).end() );        
            }


            decoder_result_type                     return_value;

            while(vecWhere != vecEnd || 0 != dwMaxFilesPerDir--)
            {
                for (unsigned int FileLstIndex=0; FileLstIndex != FileLstCount; ++FileLstIndex )
                {
                    if (vecWhere[FileLstIndex] != vecEnd[FileLstIndex]) {
                        return_value.push_back( *vecWhere[FileLstIndex]);
                        ++vecWhere[FileLstIndex];
                    }
                }

            } 

            return  return_value;
        }    


    private:
        decoder                                 m_DecodeFunctor;
    };
    
/*
    
    
        void BuildFileList (const vecCString& source_dirs, const CString& file_mask, DWORD dwMaxFilesPerDir, vecpairCStrings& ref_file_list)
        {
            using FrameworkUtils::File::CheckExtensions;
            using namespace FrameworkRunningConfig::DMP::Files;     //Allow for simpler use of szIN_PROCESSING_ADD_EXTENSION
    
            typedef vector<vecpairCStrings>      vecvecpairCStrings; 
    
            vecvecpairCStrings  DirsFileList;
            unsigned int        unSearchCount(0);
            CheckExtensions     cExcludedExtensions(szIN_PROCESSING_ADD_EXTENSION, szPROCESSED_ADD_EXTENSION);
    
            vecpairCStrings     vecSourceDirs2Prefix = DecodeFileDirs(source_dirs);      
    
            for (vecpairCStrings::const_iterator itDir=vecSourceDirs2Prefix.begin(), itDirEnd = vecSourceDirs2Prefix.end(); itDir!=itDirEnd; ++itDir)    
            {        
    
                winstl::findfile_sequence_w  seqInprocFiles((*itDir).first, file_mask, winstl::findfile_sequence_w::files);
    
                DoTraceMessage(LogInfo,"Procura: %!WSTR! Directoria: %!WSTR!", file_mask, (*itDir).first);
                DirsFileList.push_back(vecpairCStrings());
    
                vecpairCStrings&  refDirList = DirsFileList[unSearchCount];
                unsigned int unFileCount(0);
    
                for (winstl::findfile_sequence_w::const_iterator it = seqInprocFiles.begin(), itEnd = seqInprocFiles.end(); 
                    it != itEnd && unFileCount < dwMaxFilesPerDir ; 
                    ++it)
                {
                    if ( false == cExcludedExtensions(*it) )    {
                        refDirList.push_back( std::make_pair (CString (*it),(*itDir).second) );
                        ++unFileCount;
                    }
                }
    
                ++unSearchCount;
            }
    
    
            vector < vecpairCStrings::const_iterator > vecWhere;
            vector < vecpairCStrings::const_iterator > vecEnd;
            unsigned int FileLstCount(0);
    
            for (vecvecpairCStrings::const_iterator itDirLst = DirsFileList.begin(), itDirLstEnd = DirsFileList.end(); itDirLst!=itDirLstEnd; ++itDirLst, ++FileLstCount)
            {
                vecWhere.push_back( (*itDirLst).begin() );
                vecEnd.push_back( (*itDirLst).end() );        
            }
    
    
            while(vecWhere != vecEnd || 0 != dwMaxFilesPerDir--)
            {
                for (unsigned int FileLstIndex=0; FileLstIndex != FileLstCount; ++FileLstIndex )
                {
                    if (vecWhere[FileLstIndex] != vecEnd[FileLstIndex]) {
                        ref_file_list.push_back( *vecWhere[FileLstIndex]);
                        ++vecWhere[FileLstIndex];
                    }
                }
    
            } 
    
        }
        
        */
    

}};
