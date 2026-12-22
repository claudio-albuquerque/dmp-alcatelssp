//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Read RAW and ZIP Files into Memory
//
// CREATED ON  : 03/30/2007 0:38:55
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    <atlfile.h>
    ZIPUtil/unzip.h
    FileWorkItem.h
    Source_Wrapper/WRPboost_memory.h
*/

#include <atlfile.h>
#include "ZIPUtil/unzip.h"
#include "FileWorkItem.h"
#include "Source_Wrappers/WRPboost_memory.h"
#include "Source_Utils/ResourceManager/ResourceRelease.h"

#include "FileWorkItemManager.hpp.tmh"



namespace FrameworkDMP { namespace WorkManager {


    class FileWorkItemManager
    {
    public:

        FileWorkItemManager()
        {

        }

        ~FileWorkItemManager()
        {
            //ReleaseWorkItems();
        }



        bool CreateWorkItems(const CString& strDir,const CString& strFile)
        {
            CString strFullFileName;
            strFullFileName.Format(_T("%s\\%s"),strDir,strFile);

            return CreateWorkItems(strFullFileName);
        }

        template <typename _TString>
        bool CreateWorkItems(const _TString& strFullFileName)
        {

            //CREATE_PERFORMANCECOUNTER(ReadCDR);

            CAtlFile cFile;
            HRESULT hr=cFile.Create( c_str_data (strFullFileName),
                GENERIC_READ,
                FILE_SHARE_READ,            
                OPEN_EXISTING,
                FILE_FLAG_SEQUENTIAL_SCAN /*| FILE_FLAG_NO_BUFFERING*/);


            if (FAILED(hr) || cFile==INVALID_HANDLE_VALUE) {
                DoTraceMessage (FrameworkError,"Nao foi possivel abrir o ficheiro %!WSTR! Error: %!WINERROR!", c_str_data (strFullFileName), GetLastError() );
                ATLASSERT(FALSE);
                return false;
            }

            ULONGLONG n64FileSize;
            cFile.GetSize(n64FileSize);

            if ( 0 == n64FileSize ) {
                DoTraceMessage (FrameworkWarn,"O tamanho do ficheiro ultrapassa é de 0 Bytes %!WSTR!", c_str_data (strFullFileName) );

                ReadRAWFile(std::tr1::shared_ptr<BYTE>((BYTE*) NULL), 0, c_str_data(strFullFileName) );
                return true;
            }

            if (n64FileSize>ULONG_MAX) {
                DoTraceMessage (FrameworkError,"Erro o tamanho do ficheiro ultrapassa os 4Gbytes %!WSTR!", c_str_data (strFullFileName) );

                RUNTIME_ASSERT(FALSE);
                return false;
            }
            DWORD unFileSize=(DWORD) n64FileSize;

            BYTE btZIPSignature[2];
            if (cFile.Read(btZIPSignature,sizeof(btZIPSignature))!=S_OK) {
                DoTraceMessage (FrameworkError,"Nao foi possivel ler o cabecalho do ficheiro %!WSTR! Error: %!WINERROR!", c_str_data (strFullFileName), GetLastError() );
                ATLASSERT(FALSE);
                return false;
            }

            CHandle cFileMap (CreateFileMapping(cFile,NULL,PAGE_READONLY,0,0,NULL));

            if (cFileMap==NULL) {
                DoTraceMessage (FrameworkError,"Erro a mapear o ficheiro %!WSTR! Error: %!WINERROR!", c_str_data (strFullFileName), GetLastError() );
                RUNTIME_ASSERT(FALSE);
                return false;
            }

            BYTE* lpFileBuffer=(BYTE*)MapViewOfFile(cFileMap,FILE_MAP_READ,0,0,0);

            if (lpFileBuffer==NULL) {
                DoTraceMessage (FrameworkError,"Erro a aceder ao conteudo do ficheiro %!WSTR! Error: %!WINERROR!", c_str_data (strFullFileName), GetLastError() );
                RUNTIME_ASSERT(FALSE);
                return false;
            }

            std::tr1::shared_ptr<BYTE> pbtBuffer(lpFileBuffer, ResourceRelease::FileMapping(cFileMap.Detach()) );

            if (IsDataZipped(btZIPSignature)==true) {

                DoTraceMessage (FrameworkInfo,"O ficheiro %!WSTR! e' um ficheiro ZIP, procedendo com a descompactacao", c_str_data (strFullFileName) );
                ReadZIPFile(pbtBuffer,(DWORD)unFileSize,c_str_data(strFullFileName) );
                DoTraceMessage (FrameworkInfo,"Descompactacao de ficheiro ZIP terminada");       


            } else {

                DoTraceMessage (FrameworkInfo,"O ficheiro %!WSTR! NAO e' um ficheiro ZIP, procedendo com a leitura", c_str_data (strFullFileName) );
                ReadRAWFile(pbtBuffer,(DWORD)unFileSize,c_str_data(strFullFileName) );
            }

            //LOG_PERFORMANCECOUNTER(_T("Perf Counter CreateWorkItemsFromFile"),ReadCDR);

            return true;
        }



        const vecFileWorkItems& GetFileWorkItemList() const
        {
            return m_vecSFiles;
        }

        void ClearFileWorkItemList()
        {
            m_vecSFiles.clear();
        }



    private:

        bool IsDataZipped(BYTE* pRequest) 
        {
            if (*pRequest=='P' && (*(pRequest+1))=='K') {
                return true;
            }

            return false;
        }


        void ReadZIPFile(std::tr1::shared_ptr<BYTE>& pbt_data, DWORD un_data_size,const stringT& str_full_file_name)
        {
            //LARGE_INTEGER   lPerfCounterGlobalStart,lPerfCounterGlobalEnd;    
            //QueryPerformanceCounter(&lPerfCounterGlobalStart);    

            ZIPUtil::HZIP hzip=ZIPUtil::OpenZip(pbt_data.get(), un_data_size,0);        

            ZIPUtil::ZIPENTRY zipInfo;

            ZIPUtil::GetZipItem(hzip,-1,&zipInfo);

            int nZipMaxEntries=zipInfo.index;

            for (int nItemsIndex=0; nItemsIndex < nZipMaxEntries; ++nItemsIndex)
            {       
                if (zipInfo.attr & FILE_ATTRIBUTE_DIRECTORY)    continue;

                ZIPUtil::GetZipItem(hzip,nItemsIndex,&zipInfo);

                FileWorkItem sWorkItem;

                set_buffer(sWorkItem, Memory::shared_buffer<BYTE>(std::tr1::shared_ptr<BYTE> (new BYTE[zipInfo.unc_size]),zipInfo.unc_size) );                    

                sWorkItem.strFileName = str_full_file_name;
                sWorkItem.strFileName += _T(" [");
                sWorkItem.strFileName += zipInfo.name;
                sWorkItem.strFileName += _T(" ]");               

                ZIPUtil::UnzipItem(hzip,nItemsIndex , sWorkItem.cBuffer.get(), zipInfo.unc_size);        

                m_vecSFiles.push_back(sWorkItem);


            } //for ends

            CloseZip(hzip);

            //QueryPerformanceCounter(&lPerfCounterGlobalEnd);  

        }


        void ReadRAWFile(std::tr1::shared_ptr<BYTE>& pbt_data, DWORD un_data_size,const stringT& str_full_file_name)
        {

            FileWorkItem   sWorkItem;

            set_buffer(sWorkItem, Memory::shared_buffer<BYTE>(pbt_data,un_data_size) );
            
            sWorkItem.strFileName  = str_full_file_name;

            m_vecSFiles.push_back(sWorkItem);

        }


    private:

        vecFileWorkItems                                m_vecSFiles;


    };

    //////////////////////////////////////////////////////////////////////////


}}; //END Namespace