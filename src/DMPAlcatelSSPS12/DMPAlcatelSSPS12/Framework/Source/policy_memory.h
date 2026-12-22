
#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


namespace FrameworkUtils { namespace Policies { namespace Memory {



    
template <typename T>
struct AllocationPolicy
{
    typedef T value_type;

    typedef value_type *pointer;
    typedef value_type &reference;
    typedef const value_type *const_pointer;
    typedef const value_type &const_reference;

    typedef size_t      size_type;
    typedef ptrdiff_t   difference_type;

};

template <typename StorageType>
struct CRTAllocationPolicy:public AllocationPolicy<StorageType>
{
    typedef AllocationPolicy<StorageType>   baseClass;

    static baseClass::pointer allocate(DWORD dw_size=1)
    {
        return new StorageType[dw_size];
    }

    static void deallocate(baseClass::pointer p)
    {
        delete p;
    }
};

template <typename StorageType>
struct VMAllocationPolicy:public AllocationPolicy<StorageType>
{
    typedef AllocationPolicy<StorageType>   baseClass;

    static baseClass::pointer allocate(DWORD dw_size=1)
    {
        LPVOID lp=VirtualAlloc(NULL,sizeof(StorageType)*dw_size,MEM_COMMIT,PAGE_READWRITE); 
        RUNTIME_ASSERT(lp!=NULL);
        return (StorageType*)(lp);
    }

    static void deallocate(baseClass::pointer pt)
    {
        VirtualFree (pt,0,MEM_RELEASE);
    }
};





}}}