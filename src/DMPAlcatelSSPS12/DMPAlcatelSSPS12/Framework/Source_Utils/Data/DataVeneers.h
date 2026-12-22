//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Venners Over Simple Data
//
// CREATED ON  : 03/30/2007 0:38:55
//******************************************************************************


#pragma  once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:
        <stdexcept>
        <stlsoft/conversion/explicit_cast.hpp>
*/

#include <stdexcept>
#include <stlsoft/conversion/explicit_cast.hpp>

namespace FrameworkUtils { namespace DataVenners { 

//******************************************************************************
//CLASS    TArray<>
/*!
\brief     Venner over simple C++ Array

\note      

\author    claudio.albuquerque
\date      04/05/2007 11:19:24
*/
//******************************************************************************
template <typename _TData>
class TArray
{
protected:
    _TData     *m_pData;
    size_t      m_unSize;
    size_t      m_unIndex;    

public:
    template <size_t size>
    TArray(_TData (&arData)[size]):      
        m_pData(arData),
        m_unSize(size),
        m_unIndex(0)
      {
        return;
      }

    template <size_t size>
    TArray(_TData (&arData)[size],size_t un_base_index):
        m_pData(arData),
        m_unSize(size),
        m_unIndex(0)
    {
        if (un_base_index > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("Base Index for TArray Venner out of range");
        }

        m_pData = &arData[un_base_index];
        m_unSize -= un_base_index;

        return;
    }

    TArray(const TArray<_TData> &ref):
        m_pData(ref.m_pData),
        m_unSize(ref.m_unSize),
        m_unIndex(ref.m_unIndex)
    {
        return;
    }

    TArray(const TArray<_TData> &ref, size_t un_base_index):
        m_pData(ref.m_pData),
        m_unSize(ref.m_unSize),
        m_unIndex(ref.m_unIndex)
    {
        if (un_base_index > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("Base Index for TArray Venner out of range");
        }

        m_pData = &m_pData[un_base_index];
        m_unSize -= un_base_index;

        return;
    }
    
    virtual ~TArray()      
    {
        return;
    }

    template <size_t unSize>   
    TArray<_TData>& operator=(_TData (&arData)[unSize])
    {        
        if (unSize > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TArray Venner out of range");
        }

        m_unIndex=unSize;
        memcpy(m_pData,arData,unSize*sizeof(_TData));
        
        return *this;
    }

    TArray<_TData>& operator=(const _TData& tData)
    {
        if ( 1 > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TArray Venner out of range, array is empty");
        }

        m_pData[0]=tData;
        m_unIndex=1;

        return *this;
    }


    template <size_t unSize>   
    TArray<_TData>& operator+=(const _TData (&arData)[unSize])
    {
        if (m_unIndex+unSize > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TArray Venner out of range");
        }

        memcpy(m_pData+m_unIndex,arData,unSize*sizeof(_TData));
        m_unIndex+=unSize;

        return *this;
    }   

    TArray<_TData>& operator+=(const _TData& tData)
    {
        if (m_unIndex >= m_unSize) {            
            throw std::out_of_range("TArray Venner out of range");
        }
        
        m_pData[m_unIndex]=tData;
        m_unIndex++;        

        return *this;
    }



    _TData& operator[](size_t Index) const
    {
        if ( Index > m_unSize) {            
            throw std::out_of_range("TArray Venner out of range");
        }

        return m_pData[Index];
    }


    size_t size() const
    {
        return m_unSize;
    }

    void set_index(size_t index)
    {
        if (index > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("Base Index for TArray Venner out of range");
        }

        m_unIndex = index;
    }

    template <const size_t arSize>
    bool StartsWith(_TData (&arData)[arSize])
    {
        if ( m_unSize < arSize  ) return false;

        return memcmp(m_pData,arData, arSize ) ==0 ? true : false;
    }



};        

//******************************************************************************
//CLASS    TStringArray
/*!
\brief     Venner over simple C++ String, supports CString classes

\note      Todo: Implement access to String classes through type tunnelling + access shims

\author    claudio.albuquerque
\date      04/05/2007 11:19:24
*/
//******************************************************************************
 template <class _TData, bool _TAttach = false>
 class TStringArray: public TArray<_TData>
 {   
 public:
     typedef TStringArray<_TData, _TAttach>     class_type;
    typedef TArray<_TData>                      base_class;

 public:
     template <size_t size>
     TStringArray(_TData (&arData)[size]):
        TArray(arData) 
     {
     }

    template <size_t size>
    TStringArray(_TData (&arData)[size], size_t initial_index):
        TArray(arData,initial_index)
    {     
    }

    template <bool _TConstAttach>
    TStringArray(const TStringArray<_TData,_TConstAttach>& ref, size_t initial_index):
        TArray(ref,initial_index)
    {        
    }

    template <bool _TConstAttach>
    TStringArray(const TStringArray<_TData,_TConstAttach>& ref):
        TArray(ref)
    {        
    }

    virtual ~TStringArray()      
    {
        if ( _TAttach == false )    TArray::operator+=( _T('\0') );
    }


     template <class _TData, bool _TFuncAttach >
    class_type& operator=(TStringArray<_TData,_TFuncAttach > const& rstr)
    {
        size_t unSize = rstr.length();

        if ( unSize > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TStringArray Venner not enough size to hold string");
    }

        memcpy(m_pData,rstr.c_str(),unSize*sizeof(_TData));
        m_unIndex=unSize;

        return *this;
    }

    template <class _TString>
    class_type& operator=(const _TString& rstr)
    {
        USING_STRING_ACCESS_SHIMS;

        size_t unSize = c_str_len(rstr);

        if ( unSize > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TStringArray Venner not enough size to hold string");
        }

        memcpy(m_pData,c_str_ptr(rstr),unSize*sizeof(_TData));
        m_unIndex=unSize;

        return *this;
    }

    // Bring the base classes defintions
    using base_class::operator+=;
   
    class_type& operator+=(const _TData* pData)
    {
        return append(pData);
    }


    template <class _TString>
    class_type& append(const _TString& rstr)
    {
        USING_STRING_ACCESS_SHIMS;

        size_t LenOfString = c_str_len(rstr);

        if ( LenOfString + m_unIndex > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TStringArray Venner out of range");
        }

        memcpy(m_pData+m_unIndex, c_str_ptr(rstr), LenOfString*sizeof(_TData) );
        
        m_unIndex+=LenOfString;

        return *this;
    }
    
    class_type& append(const _TData* pData1)
    {
        size_t LenOfString = _tcslen (pData1) ;
    
        if ( LenOfString + m_unIndex > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TStringArray Venner out of range");
        }

        _tcscpy_s(m_pData + m_unIndex, m_unSize-m_unIndex, pData1);

        m_unIndex+=LenOfString;

        return *this;
    }

    

    template <bool _TConstAttach>
    class_type& append(const TStringArray<_TData,_TConstAttach>& StringArray, uint32_t source_copy_index = 0)
    {
        size_t LenOfString =  StringArray.length();

        if ( LenOfString + m_unIndex > m_unSize) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TStringArray Venner out of range");
        }

        _tcscpy_s(m_pData + m_unIndex, m_unSize-m_unIndex, &StringArray[source_copy_index]);

        m_unIndex+=LenOfString;

        return *this;
    }



    class_type& append(const _TData* pData1, const _TData *pData2 )
    {
        size_t StringLen1 = _tcslen (pData1) ;
        size_t StringLen2 = _tcslen (pData2) ;

        if ( ( StringLen1 + StringLen2 + m_unIndex) > m_unSize ) {
            RUNTIME_ASSERT(FALSE);
            throw std::out_of_range("TStringArray Venner out of range");
        }

        _tcscpy_s(m_pData + m_unIndex, m_unSize-m_unIndex, pData1);
        _tcscpy_s(m_pData + m_unIndex + StringLen1, m_unSize-m_unIndex-StringLen1, pData2 );

        m_unIndex += StringLen1+StringLen2;

        return *this;
    }

    template <size_t ElemTypeSize>    
    bool StartsWith(const TCHAR (&arText)[ElemTypeSize])
    {
        if ( m_unSize < ElemTypeSize-1 ) {
            
            return false;
        }

        return memcmp(m_pData,arText, ( sizeof(TCHAR) * (ElemTypeSize-1) ) ) == 0 ? true : false;
    }

    bool StartsWith(const TCHAR* pstrText)
    {
        if (pstrText == NULL) {
            RUNTIME_ASSERT(FALSE);
            return false;
        }

        size_t StringLen = _tcslen(pstrText);

        if ( m_unSize  < StringLen-1 ) {

            return false;
        }

        return memcmp(m_pData,pstrText, ( sizeof(TCHAR) * (StringLen-1) ) ) == 0 ? true : false;
    }
// 
//     int compare(
//         size_type _Pos1, 
//         size_type _Num1,
//         const basic_string& _Str
//         )
//     {
// 
//     }
    //! Method to be compatible with the CString class
    size_t GetLength() const
    {
        return length();
    }

    
    size_t length() const
    {
        return _tcslen(m_pData);
    }

    _TData* c_str() const
    {
        return m_pData;
    }
 };


 //******************************************************************************
 //CLASS    TStringArray Access Shims 
 /*!
 \brief     Access Shims for TStringArray 

 \note      c_str_len(), c_str_ptr()

 \author    claudio.albuquerque
 \date      04/05/2007 11:19:24
 */
 //******************************************************************************
 template <class _TData, bool _TAttach >
 inline size_t c_str_len(TStringArray<_TData,_TAttach> const& s)
 {
     return s.length();
 }

 template <class _TData, bool _TAttach >
 inline _TData* c_str_ptr(TStringArray<_TData,_TAttach> const& s)
 {
     return s.c_str();
 }



}}; //END Namespace