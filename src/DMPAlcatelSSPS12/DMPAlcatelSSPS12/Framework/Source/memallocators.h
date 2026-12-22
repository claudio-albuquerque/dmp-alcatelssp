

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif



//Dependencies
#include "Policy_Threads.h"

//TraceLog Message Definition
#include "MemAllocators.h.tmh"

namespace FrameworkUtils { namespace Memory { namespace Allocator {



//////////////////////////////////////////////////////////////////////////
//
// Heap Allocator Abstraction
//
//////////////////////////////////////////////////////////////////////////
template <
    class TObject,
    class THeap,
    DWORD dwFlags=HEAP_GENERATE_EXCEPTIONS
>
struct Heap
{
    static void* Alloc(size_t size)             
    {
        return HeapAlloc(THeap::GetHeap(), dwFlags, size);
    }

    static void  Free(void* p)                  
    {
        return HeapFree(THeap::GetHeap(), dwFlags, p); 
    }

    static void* Realloc(void* p,size_t size)   
    {
        return HeapReAlloc(THeap::GetHeap(), dwFlags, p, size);
    } 

    static int   HeapMin(void)                  {return 0;}
};


//
// Per Thread Heap Allocator Abstraction
//
typedef Heap<FrameworkUtils::Policy::Threads::PerThreadHeap>    PerThreadHeapAllocator;

//////////////////////////////////////////////////////////////////////////
//
// COM Allocator Abstraction
//
//////////////////////////////////////////////////////////////////////////
struct COM
{
    static void* Alloc(size_t size)             
    {
        return CoTaskMemAlloc(size);
    }

    static void  Free(void* p)                  
    {
        return CoTaskMemFree(p); 
    }

    static void* Realloc(void* p,size_t size)   
    {
        return CoTaskMemRealloc(p,size);
    } 

    static int   HeapMin(void)                  {return 0;}
};

//////////////////////////////////////////////////////////////////////////
//
// Virtual Allocator Abstraction
//
//////////////////////////////////////////////////////////////////////////
struct Virtual
{
    static void* Alloc(size_t size)             
    {
        return VirtualAlloc(NULL,size,MEM_COMMIT,PAGE_READWRITE);
    }

    static void  Free(void* p)                  
    {
        return VirtualFree (p,0,MEM_RELEASE); 
    }

    static void* Realloc(void* p,size_t size)   
    {
        Free(p);
        return Alloc(size);
    } 

    static int   HeapMin(void)                  {return 0;}
};

}}}; //END Namespace