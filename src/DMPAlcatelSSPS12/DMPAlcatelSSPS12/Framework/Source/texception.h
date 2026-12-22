

#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#include <exception>
#include <atlstr.h>
#include <eh.h>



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
    TSException (T r_T): 
        m_T(r_T)
	{};

    TSException(const TSException& ref): 
        m_T(ref.m_T)
    {};

	~TSException () {};

	T& GetException() {return m_T;};
};

//////////////////////////////////////////////////////////////////////////
//
// TException class - Exception class, derived usually from std::exception
//
//////////////////////////////////////////////////////////////////////////
template <typename T, typename E> 
class TException: public std::exception {
private:
	T m_T;
	E m_E;
public:
    
	TException(T r_T, E r_E): 
        m_T(r_T),
        m_E(r_E)
	{};

    TException(const TException& ref): 
        m_T(ref.m_T),
        m_E(ref.m_E)
    {};

	~TException() {};

	T& GetException() {return m_T;};
	E& GetExceptionCode() {return m_E;};

    // To allow usage of what virtual method T must be a class and implement operator
    const char *what( ) const
    {               
        return "TException";
    }

};

template <typename T> 
class TException<T,void>: public std::exception {
private:
    T m_T;

public:
    TException(T r_T) : m_T(r_T)
    {};

    TException(const TException& ref): 
        m_T(ref.m_T)
    {};

    ~TException() {};

    T& GetException() {return m_T;};

    // To allow usage of what virtual method T must be a class and implement operator
    const char *what( ) const
    {               
        return "TException<void>";
    }

};

class TExitException: public std::exception 
{

public:
    TExitException()
    {};

    ~TExitException() 
    {};
    

    // To allow usage of what virtual method T must be a class and implement operator
    const char *what( ) const
    {               
        return "Exit Exception";
    }

};


typedef TException<DWORD,EXCEPTION_POINTERS>        TSEHException; 

typedef TException<CString,HRESULT>                 TCOMException;
typedef TException<CString,DWORD>                   TWin32Exception; 




class SEHExceptionsHandler
{
public:
    SEHExceptionsHandler()
        :m_pPreviousHandler(SetSEHExceptionsHandler(SEH_TransformationFunction))
    {
        
    }

    ~SEHExceptionsHandler()
    {
        SetSEHExceptionsHandler(m_pPreviousHandler);
    }

private:
    static void SEH_TransformationFunction( unsigned int u, EXCEPTION_POINTERS* pExp )
    {    
        throw TSEHException(u,*pExp);
    }


    _se_translator_function SetSEHExceptionsHandler( _se_translator_function seh_handler )
    {
        return _set_se_translator( seh_handler);    
    }

private:
    _se_translator_function    m_pPreviousHandler;

};

}}

