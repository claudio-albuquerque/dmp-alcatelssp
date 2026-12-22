/* /////////////////////////////////////////////////////////////////////////////
* File:    ./Framework/TraceLogger/implicit_link.h
*
* Purpose: Implicit linking for the TraceLogger API
*
* Based on the implicit_link file from stlsoft recls
*
* ////////////////////////////////////////////////////////////////////////// */


/** \file ./Framework/TraceLogger/implicit_link.h
*
* \brief [C, C++] Implicit linking for the TraceLogger API.
*/

#pragma once 

/* /////////////////////////////////////////////////////////////////////////////
* Version information
*/

#ifndef TRACELOGGER_DOCUMENTATION_SKIP_SECTION
# define TRACELOGGER_VER_MAJOR      1
# define TRACELOGGER_VER_MINOR      0
# define TRACELOGGER_VER_REVISION   0
# define TRACELOGGER_VER_EDIT       1
#endif /* !TRACELOGGER_DOCUMENTATION_SKIP_SECTION */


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
#  define TRACELOGGER_IMPLICIT_LINK_SUPPORT
# endif /* compiler */

#if defined(TRACELOGGER_IMPLICIT_LINK_SUPPORT) && \
    defined(TRACELOGGER_NO_IMPLICIT_LINK)
# undef TRACELOGGER_IMPLICIT_LINK_SUPPORT
#endif /* TRACELOGGER_IMPLICIT_LINK_SUPPORT && TRACELOGGER_NO_IMPLICIT_LINK */

# if defined(TRACELOGGER_IMPLICIT_LINK_SUPPORT)


#  if defined(__INTEL_COMPILER)
#   if (__INTEL_COMPILER == 600)
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "icl6"
#   elif (__INTEL_COMPILER == 700)
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "icl7"
#   elif (__INTEL_COMPILER == 800)
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "icl8"
#   else /* ? __INTEL_COMPILER */
#    error Unrecognised value of __INTEL_COMPILER
#   endif /* __INTEL_COMPILER */


#  elif defined(_MSC_VER)
#   if _MSC_VER == 1000
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "vc4"
#   elif _MSC_VER == 1020
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "vc42"
#   elif _MSC_VER == 1100
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "vc5"
#   elif _MSC_VER == 1200
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "vc6"
#   elif _MSC_VER == 1300
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "vc7"
#   elif _MSC_VER == 1310
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "vc71"
#   elif _MSC_VER == 1400
#    define TRACELOGGER_IMPL_LINK_COMPILER_NAME           "vc8"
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
#   define TRACELOGGER_IMPL_LINK_THREADING_TYPE           ".dll"
#  else /* ? dll */
#   define TRACELOGGER_IMPL_LINK_THREADING_TYPE           ".mt"
#  endif /* dll */
# else /* ? mt */
#   define TRACELOGGER_IMPL_LINK_THREADING_TYPE           ""
# endif /* mt */


# if !defined(NDEBUG) && \
    defined(_DEBUG)
#  define TRACELOGGER_IMPL_LINK_DEBUG_TYPE                ".debug"
# else /* ? debug */
#  define TRACELOGGER_IMPL_LINK_DEBUG_TYPE                ""
# endif /* debug */

#  define TRACELOGGER_IMPL_LINK_LIBRARY_BASENAME_s_(x)    #x
#  define TRACELOGGER_IMPL_LINK_LIBRARY_BASENAME_s(x)     TRACELOGGER_IMPL_LINK_LIBRARY_BASENAME_s_(x)
#  define TRACELOGGER_IMPL_LINK_LIBRARY_BASENAME          "./Framework/TraceLogger/tracelogger." TRACELOGGER_IMPL_LINK_LIBRARY_BASENAME_s(TRACELOGGER_VER_MAJOR) "."

#  define TRACELOGGER_IMPL_LINK_LIBRARY_NAME              TRACELOGGER_IMPL_LINK_LIBRARY_BASENAME TRACELOGGER_IMPL_LINK_COMPILER_NAME TRACELOGGER_IMPL_LINK_THREADING_TYPE TRACELOGGER_IMPL_LINK_DEBUG_TYPE ".lib"

#  pragma message("lib: " TRACELOGGER_IMPL_LINK_LIBRARY_NAME)

#  pragma comment(lib, TRACELOGGER_IMPL_LINK_LIBRARY_NAME)

# endif /* TRACELOGGER_IMPLICIT_LINK_SUPPORT */

#endif /* Win32 */

/* ////////////////////////////////////////////////////////////////////////// */

