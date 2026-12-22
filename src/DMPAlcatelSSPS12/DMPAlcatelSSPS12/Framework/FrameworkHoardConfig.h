
//////////////////////////////////////////////////////////////////////////
//
//
//
// USE_HOARD_LIB                        - Linkagem com a Hoard Memory Manager directamente
//                                      Links directly with the libhoard DLL. This approach is simple, but only suitable for small applications, 
//                                      since it will not affect malloc calls in any other DLL you might load.  
//
//

#define USE_HOARD       1

#pragma message ("          ")
#pragma message ("HOARD: Note that you must compile your program with the /MD flag")
#pragma message ("          ")

#ifdef USE_HOARD_LIB
    #include "Hoard/LibHoard.h"
#endif
