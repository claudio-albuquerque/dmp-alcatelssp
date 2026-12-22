//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : BLOB Cache Helpers
//
// CREATED ON  : 03/09/2007 11:50:36
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
*/
#include <atlcom.h>
#include <atlcache.h>


namespace ATLExtensions {


template <class TAllocator>
class TMemoryCacheClient :
    public CComObjectRootEx<CComMultiThreadModel>,
    public IMemoryCacheClient
{
public:
    BEGIN_COM_MAP(TMemoryCacheClient<TAllocator>)
        COM_INTERFACE_ENTRY(IMemoryCacheClient)
    END_COM_MAP()

    STDMETHODIMP Free(const void *pvData)
    {
        ATLTRACE("Freeing: %s\n", *(LPCSTR*) pvData);
        //::HeapFree(::GetProcessHeap(), 0, *(void**)pvData);
        
        TAllocator::deallocate((TAllocator::pointer)*(void**)pvData);
        
        return S_OK;
    }
};


template <class T, class TAllocator=Policy::Memory::CRTAllocationPolicy<T>, class MemoryCacheClient=TMemoryCacheClient<TAllocator> >
class TBlobCache:  public IServiceProvider
{

protected:

    typedef CWorkerThread<> extWorkerType;

    extWorkerType m_WorkerThread;

    CDllCache<extWorkerType, CNoDllCachePeer/*CDllCachePeer*/ > m_DllCache;
   

    // blob cache support
    CBlobCache< extWorkerType > m_BlobCache;

    //data cache support
    CComObjectStackEx<CDataSourceCache<> > m_dsCache;

        
    CComObjectStackEx<MemoryCacheClient> m_MCC;

public:
    ULONG STDMETHODCALLTYPE AddRef()
    {
        return 1;
    }

    ULONG STDMETHODCALLTYPE Release()
    {
        return 1;
    }


    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void **ppv)
    {
        if (!ppv)
            return E_POINTER;

        if (InlineIsEqualGUID(riid, __uuidof(IUnknown)) ||
            InlineIsEqualGUID(riid, __uuidof(IServiceProvider)))
        {
            *ppv = static_cast<IServiceProvider*>(this);
            AddRef();
            return S_OK;
        }

        return E_NOINTERFACE;
    }

    DWORD Initialize()
    {
        if (S_OK != m_WorkerThread.Initialize())
        {
            return IDS_ATLSRV_CRITICAL_WORKERINITFAILED;
        }

        if (FAILED(m_DllCache.Initialize(&m_WorkerThread, ATL_DLL_CACHE_TIMEOUT)))
        {
            m_WorkerThread.Shutdown();

            return (IDS_ATLSRV_CRITICAL_DLLCACHEFAILED);
        }

        if (S_OK != m_BlobCache.Initialize(static_cast<IServiceProvider*>(this), &m_WorkerThread))
        {
            ATLTRACE("Blob cache service failed to initialize\n");
            m_WorkerThread.Shutdown();
            m_DllCache.Uninitialize();

            return IDS_ATLSRV_CRITICAL_BLOBCACHEFAILED;
        }

        return TRUE;
    }

    HRESULT STDMETHODCALLTYPE QueryService(REFGUID guidService,
        REFIID riid, void** ppvObject)
    {
        if (InlineIsEqualGUID(guidService, IID_IMemoryCache))
            return m_BlobCache.QueryInterface(riid, ppvObject);

        if (InlineIsEqualGUID(guidService, IID_IMemoryCacheStats))
            return m_BlobCache.QueryInterface(riid, ppvObject);

        if (InlineIsEqualGUID(guidService, IID_IMemoryCacheControl))
            return m_BlobCache.QueryInterface(riid, ppvObject);

        if (InlineIsEqualGUID(guidService, IID_IMemoryCacheClient))
            return m_MCC.QueryInterface(riid, ppvObject);

        if (InlineIsEqualGUID(guidService, __uuidof(IDllCache)))
            return m_DllCache.QueryInterface(riid, ppvObject);

        if (InlineIsEqualGUID(guidService, __uuidof(IDataSourceCache)))
        {
            *ppvObject = (void *)&m_dsCache;
            m_dsCache.AddRef();
            return S_OK;
        }

        return E_FAIL;//baseISAPI::QueryService(guidService, riid, ppvObject);
    }

    template <class ComInterface>
    HRESULT QueryService(ComInterface** ppInterface)
    {
        return this->QueryService(__uuidof(ComInterface),__uuidof(ComInterface), (void**)ppInterface);
    }

};


}; //END NAMESPACE