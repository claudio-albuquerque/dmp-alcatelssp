#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


#include <atlstr.h>

//Dependencies
#include "policy_threads.h"

//TraceLog Message Definition
//#include "ThreadFixedCStringT.h.tmh" 


namespace ATLExtensions
{
    using namespace ATL;
    using namespace FrameworkUtils::Policy::Threads;


template< class StringType, int t_nChars >
class CThreadFixedStringT :
    private CFixedStringMgr,  // This class must be first, since it needs to be initialized before StringType
    public StringType
{
public:
    CThreadFixedStringT() throw() :
      CFixedStringMgr( &m_data, t_nChars, PerThreadCStringManager::GetCStringManager() ),
          StringType( static_cast< IAtlStringMgr* >( this ) )
      {
      }

      explicit CThreadFixedStringT( __in IAtlStringMgr* pStringMgr ) throw() :
      CFixedStringMgr( &m_data, t_nChars, pStringMgr ),
          StringType( static_cast< IAtlStringMgr* >( this ) )
      {
      }

      CThreadFixedStringT( __in const CThreadFixedStringT< StringType, t_nChars >& str ) :
      CFixedStringMgr( &m_data, t_nChars, PerThreadCStringManager::GetCStringManager() ),
          StringType( str.GetString(), str.GetLength(), static_cast< CFixedStringMgr* >( this ) )
      {
      }

      CThreadFixedStringT( __in const StringType& str ) :
      CFixedStringMgr( &m_data, t_nChars, PerThreadCStringManager::GetCStringManager() ),
          StringType( str.GetString(), str.GetLength(), static_cast< CFixedStringMgr* >( this ) )
      {
      }

      CThreadFixedStringT( __in const typename StringType::XCHAR* psz ) :
      CFixedStringMgr( &m_data, t_nChars, PerThreadCStringManager::GetCStringManager() ),
          StringType( psz, static_cast< CFixedStringMgr* >( this ) )
      {
      }

      CThreadFixedStringT( __in_ecount(nLength) const typename StringType::XCHAR* psz, __in int nLength ) :
      CFixedStringMgr( &m_data, t_nChars, PerThreadCStringManager::GetCStringManager() ),
          StringType( psz, nLength, static_cast< CFixedStringMgr* >( this ) )
      {
      }

      explicit CThreadFixedStringT( __in const typename StringType::YCHAR* psz ) :
      CFixedStringMgr( &m_data, t_nChars, PerThreadCStringManager::GetCStringManager() ),
          StringType( psz, static_cast< CFixedStringMgr* >( this ) )
      {
      }

      explicit CThreadFixedStringT( __in const unsigned char* psz ) :
      CFixedStringMgr( &m_data, t_nChars, PerThreadCStringManager::GetCStringManager() ),
          StringType( psz, static_cast< CFixedStringMgr* >( this ) )
      {
      }

      ~CThreadFixedStringT() throw()
      {
          Empty();
      }

      CThreadFixedStringT< StringType, t_nChars >& operator=( __in const CThreadFixedStringT< StringType, t_nChars >& str )
      {
          StringType::operator=( str );
          return *this;
      }

      CThreadFixedStringT< StringType, t_nChars >& operator=( __in_z const char* psz )
      {
          StringType::operator=( psz );
          return *this;
      }

      CThreadFixedStringT< StringType, t_nChars >& operator=( __in_z const wchar_t* psz )
      {
          StringType::operator=( psz );
          return *this;
      }

      CThreadFixedStringT< StringType, t_nChars >& operator=( __in_z const unsigned char* psz )
      {
          StringType::operator=( psz );
          return *this;
      }

      CThreadFixedStringT< StringType, t_nChars >& operator=( __in const StringType& str )
      {
          StringType::operator=( str );
          return *this;
      }

      // Implementation
protected:
    CStringData m_data;
    typename StringType::XCHAR m_achData[t_nChars+1];
};


}; //End Namespace