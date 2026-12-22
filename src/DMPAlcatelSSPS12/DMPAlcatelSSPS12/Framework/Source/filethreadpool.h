//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : "Connects" a Thread Pool to a File based Handle Read's
//
// CREATED ON  : 03/08/2007 18:11:28
//******************************************************************************

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
    MemoryPool.h
    policy_memory.h
    ThreadPoolEx.h
*/


#include "policy_memory.h"
#include "MemoryPool.h"
#include "ThreadPoolEx.h"

//TraceLog Message Definition
#include "FileThreadPool.h.tmh"

namespace FrameworkUtils {  namespace Threads { namespace Pool { 


struct FileThreadPoolProcessing 
{

    struct sRequestType {
        BYTE*   pbtMemory;
        HANDLE  hFile;
    };

    typedef sRequestType  RequestType;

};



template<   class Worker,
            class ThreadTraits=DefaultThreadTraits
>
class HandleThreadPool: public CThreadPoolEx <Worker, FileThreadPoolProcessing , ThreadTraits > 
{

private:
    DWORD m_dwBytesPerSector;

    CBYTEVirtualMemPool<BYTE,VMAllocationPolicy<BYTE> >             m_cMemoryPool;



public:
    HandleThreadPool()
    {
        DWORD dwTmp;
        GetDiskFreeSpace(NULL,&dwTmp,&m_dwBytesPerSector,&dwTmp,&dwTmp);
    }

    HandleThreadPool(DWORD dw_read_size): m_dwBytesPerSector(dw_read_size)
    {

    }


    bool ReadFile(const CString& rstr_filepath,const CString& rstr_filename)
    {

        CString strFileName;
        strFileName.Format(_T("%s\\%s"),rstr_filepath,rstr_filename);

        CHandle chFile(CreateFile(strFileName,
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ,
            NULL,
            OPEN_EXISTING,
            FILE_FLAG_SEQUENTIAL_SCAN | FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING,
            NULL)
            );

        if (chFile==INVALID_HANDLE_VALUE) {
            DWORD dwErrorCode = GetLastError();

            DoTraceMessage(FrameworkError,"Erro (%u) ao abrir o ficheiro %!WSTR! ",dwErrorCode,rstr_filename.GetString() );
            RUNTIME_ASSERT(FALSE);
            return false;
        }

        if (AttachCompletionHandle(chFile)==false) {
            DWORD dwErrorCode = GetLastError();
            DoTraceMessage(FrameworkError,"Erro (%u) ao adicionar o ficheiro %!WSTR! ao IOCompletionPort",dwErrorCode,rstr_filename.GetString() );

            return false;
        }
        

        FileThreadPoolProcessing::RequestType requestControler;

        //requestControler.hFile=chFile;
        requestControler.hFile=NULL;
        requestControler.pbtMemory=NULL;

        Worker::RequestType requestWorker;

        requestWorker.pbtData=NULL;
        requestWorker.strFile=rstr_filename;
        requestWorker.strFilePath=rstr_filepath;

        DWORD unFileSize=GetFileSize(chFile,NULL);

        if (unFileSize==0) {          

            QueueRequest(requestWorker,requestControler);
            return true;
        }


        DWORD unReadSize=m_dwBytesPerSector;

        while (unReadSize<unFileSize) {

            unReadSize<<=1;
        }

        CBYTEVirtualMemPool::pairStorageBuffer pairBuffer= m_cMemoryPool.LockPointer(unReadSize);
        BYTE* lpBuffer= pairBuffer.first;
        DoTraceMessage(FrameworkDebug,"Lock Pointer %p Size %u",lpBuffer,unReadSize );

        //FileThreadPoolProcessing::RequestType requestControler;
        requestControler.hFile=NULL;
        requestControler.pbtMemory=lpBuffer;

        //Worker::RequestType requestWorker;
        requestWorker.pbtData=lpBuffer;



        DWORD dwReadData;
        LPOVERLAPPED lpOver=GetOverlapped(requestWorker,requestControler);
        BOOL bRet=::ReadFile(chFile,lpBuffer,unReadSize,&dwReadData,lpOver);
        DWORD dwError=GetLastError();
        if (dwError!=S_OK && dwError!=ERROR_IO_PENDING) {
            BOOL bRetVal=IsBadWritePtr(lpBuffer,unReadSize);            

            DoTraceMessage(FrameworkInfo,"Readind File %!WSTR! Read Size: %u Size: %u BytesPerSector: %u Error: %x",rstr_filename.GetString(),unReadSize,unFileSize,m_dwBytesPerSector,dwError );
            return false;
        }
        

        //chFile.Detach();

        return true;

    }

    inline void AfterProcessing(FileThreadPoolProcessing::RequestType request)
    {
        DoTraceMessage(FrameworkDebug,"AfterProcessing::Closing file and UnLocking Pointer %p",request.pbtMemory );
        
        if (request.hFile!=NULL) CloseHandle(request.hFile);
        if (request.pbtMemory!=NULL) m_cMemoryPool.ReleasePointer(request.pbtMemory);
        
        return;
    }

};




}}};  //End Namespace