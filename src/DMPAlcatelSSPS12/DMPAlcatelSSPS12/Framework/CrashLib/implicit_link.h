/* /////////////////////////////////////////////////////////////////////////////
* File:    ./Framework/CrashLib/implicit_link.h
*
* Purpose: Implicit linking for the CrashLib API
*
* Based on the implicit_link file from stlsoft recls
*
* ////////////////////////////////////////////////////////////////////////// */


/** \file ./Framework/CrashLib/implicit_link.h
*
* \brief [C, C++] Implicit linking for the CrashLib API.
*/

#pragma once 

/* /////////////////////////////////////////////////////////////////////////////
* Version information
*/

#ifndef CRASHLIB_DOCUMENTATION_SKIP_SECTION
# define CRASHLIB_VER_MAJOR      1
# define CRASHLIB_VER_MINOR      0
# define CRASHLIB_VER_REVISION   0
# define CRASHLIB_VER_EDIT       1
#endif /* !CRASHLIB_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////////
* Implicit linking
*/

#if defined(WIN32) || \
    defined(_WIN32)

# if defined(__BORLANDC__) || \
    /* defined(__DMC__) || */ \
    defined(__INTEL_COMPILER) || \
    defined(__MWERKS__) || \
    defined(_MSC_VER)
#  define CRASHLIB_IMPLICIT_LINK_SUPPORT
# endif /* compiler */

#if defined(CRASHLIB_IMPLICIT_LINK_SUPPORT) && \
    defined(CRASHLIB_NO_IMPLICIT_LINK)
# undef CRASHLIB_IMPLICIT_LINK_SUPPORT
#endif /* CRASHLIB_IMPLICIT_LINK_SUPPORT && CRASHLIB_NO_IMPLICIT_LINK */

# if defined(CRASHLIB_IMPLICIT_LINK_SUPPORT)


#  if defined(__INTEL_COMPILER)
#   if (__INTEL_COMPILER == 600)
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "icl6"
#   elif (__INTEL_COMPILER == 700)
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "icl7"
#   elif (__INTEL_COMPILER == 800)
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "icl8"
#   else /* ? __INTEL_COMPILER */
#    error Unrecognised value of __INTEL_COMPILER
#   endif /* __INTEL_COMPILER */


#  elif defined(_MSC_VER)
#   if _MSC_VER == 1000
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "vc4"
#   elif _MSC_VER == 1020
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "vc42"
#   elif _MSC_VER == 1100
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "vc5"
#   elif _MSC_VER == 1200
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "vc6"
#   elif _MSC_VER == 1300
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "vc7"
#   elif _MSC_VER == 1310
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "vc71"
#   elif _MSC_VER == 1400
#    define CRASHLIB_IMPL_LINK_COMPILER_NAME           "vc8"
#   else /* ? _MSC_VER */
#    error Unrecognised value of _MSC_VER
#   endif /* _MSC_VER */

#  else /* ? compiler */
#   error Unrecognised compiler
#  endif /* compiler */


# if defined(__MT__) || \
    defined(_REENTRANT) || \
    defined(_MT)
#  if defined(_DLL) || \
    defined(__DLL)
#   define CRASHLIB_IMPL_LINK_THREADING_TYPE           ".dll"
#  else /* ? dll */
#   define CRASHLIB_IMPL_LINK_THREADING_TYPE           ".mt"
#  endif /* dll */
# else /* ? mt */
#   define CRASHLIB_IMPL_LINK_THREADING_TYPE           ""
# endif /* mt */


# if !defined(NDEBUG) && \
    defined(_DEBUG)
#  define CRASHLIB_IMPL_LINK_DEBUG_TYPE                ".debug"
# else /* ? debug */
#  define CRASHLIB_IMPL_LINK_DEBUG_TYPE                ""
# endif /* debug */

#  define CRASHLIB_IMPL_LINK_LIBRARY_BASENAME_s_(x)    #x
#  define CRASHLIB_IMPL_LINK_LIBRARY_BASENAME_s(x)     CRASHLIB_IMPL_LINK_LIBRARY_BASENAME_s_(x)
#  define CRASHLIB_IMPL_LINK_LIBRARY_BASENAME          "./Framework/CrashLib/CrashLib." CRASHLIB_IMPL_LINK_LIBRARY_BASENAME_s(CRASHLIB_VER_MAJOR) "."

#  define CRASHLIB_IMPL_LINK_LIBRARY_NAME              CRASHLIB_IMPL_LINK_LIBRARY_BASENAME CRASHLIB_IMPL_LINK_COMPILER_NAME CRASHLIB_IMPL_LINK_THREADING_TYPE CRASHLIB_IMPL_LINK_DEBUG_TYPE ".lib"

#  pragma message("lib: " CRASHLIB_IMPL_LINK_LIBRARY_NAME)

#  pragma comment(lib, CRASHLIB_IMPL_LINK_LIBRARY_NAME)

# endif /* CRASHLIB_IMPLICIT_LINK_SUPPORT */

#endif /* Win32 */

/* ////////////////////////////////////////////////////////////////////////// */

