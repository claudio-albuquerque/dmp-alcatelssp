    
#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif

/*

NOTE THAT YOU MUST COMPILE YOUR PROGRAM WITH THE /MD FLAG.



Using LibHoard 

This stanza should be in the first part of a header file included by all of your code. It ensures that Hoard loads 
before any other library (you will need libhoard.lib in your path). When you execute your program, as long as libhoard.dll 
is in your path, your program will run with Hoard instead of the system allocator. 

Links directly with the libhoard DLL. This approach is simple, but only suitable for small applications, 
since it will not affect malloc calls in any other DLL you might load. To use this option, you should put the following into 
your source code as the very first lines: 

*/
#ifdef DEFINE_HOARD_STL

template <typename T>
struct  HDlist {
    typedef std::list<T, malloc_alloc> Type;
};


#endif

#if defined (USE_WINHOARD) & defined (USE_WINHARD)
    #pragma message ("          ")
    #error ("WINHOARD and WINHARD are both defined. Only one should be defined.")
#endif

#ifdef USE_WINHOARD

    #ifndef _DLL
        #pragma message ("          ")
        #error ("WINHOARD: Note that you must compile your program with the /MD flag")
    #endif
    
    #if defined(_WIN64)
        #pragma message("lib: ./Framework/Hoard/winhoard64.lib")
        #pragma comment(lib, "./Framework/Hoard/winhoard64.lib")
    #else
        #pragma message("lib: ./Framework/Hoard/winhoard32.lib")
        #pragma comment(lib, "./Framework/Hoard/winhoard32.lib")
    #endif
#endif

#ifdef USE_WINHARD

    #ifndef _DLL
        #pragma message ("          ")
        #error ("WINHARD: Note that you must compile your program with the /MD flag")
    #endif
    
    #pragma message("lib: ./Framework/Hoard/winhard.lib")
    #pragma comment(lib, "./Framework/Hoard/winhard.lib")

#endif

/*
Using WinHoard 

The first and best method is to use winhoard. Winhoard replaces malloc/new calls from your program and any DLLs it might use 
(leaving HeapAlloc calls intact). 

To use the Winhoard version, link your executable with usewinhoard.obj and winhoard.lib, and then use winhoard.dll: 

cl /Ox /MD myprogram.cpp usewinhoard.obj winhoard.lib
*/