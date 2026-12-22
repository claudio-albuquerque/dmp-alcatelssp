#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ "Last modified on " __TIMESTAMP__ )
#endif

#include <exception>
#include <atlstr.h>

namespace FrameworkUtils { namespace Exceptions {

//////////////////////////////////////////////////////////////////////////
//
// TSException class - Simple Exception, non derived
//
//////////////////////////////////////////////////////////////////////////
template <typename T> 
class TSException {
private:
	T m_T;

public:
    TSException (T r_T) : m_T(r_T)
	{};

	~TSException () {};

	T& GetException() {return m_T;};
};

//////////////////////////////////////////////////////////////////////////
//
// TException class - Exception class, derived usually from std::exception
//
//////////////////////////////////////////////////////////////////////////
template <typename T, typename E, class D=std::exception> 
class TException: public D {
private:
	T m_T;
	E m_E;
public:
	TException(T r_T, E r_E) : m_T(r_T),m_E(r_E)
	{};

	~TException() {};

	T& GetException() {return m_T;};
	E& GetExceptionCode() {return m_E;};
};


typedef TException<CString,HRESULT>     TCOMException;
typedef TException<CString,DWORD>       TWin32Exception; 

}}

