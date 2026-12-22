//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Definition of Database Type
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma once

#pragma warning( push )
#pragma warning( disable : 4100 )


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

#ifndef STLSOFT_STRING_ACCESS_SHIMS
    #pragma message( "Warning: STLSOFT String Access Shims are not defined!" )
#endif

/*! Direct Dependencies:    
    <atldbcli.h>
    <stlsoft/util/true_typedef.hpp>
*/

#include <atldbcli.h>
#include <stlsoft/util/true_typedef.hpp>

//
//  Generic Database Definitions
//
//
//  Warning DB Mapping uses auto ORDINAL ID so it's based on the sequence of declarations
//  of the corresponding structure and insertion into the vector
//
//

namespace FrameworkUtils { namespace OLEDB {

    #define     DB_AUTO_ORDINAL     0

    template <typename _Type,size_t dbTypeSize,typename _Opaque>
    inline DBTYPE GetOleDBType(stlsoft::true_typedef<_Type [dbTypeSize],_Opaque>& ) throw ()
    {        
        static TType refType[dbTypeSize] ;
        return ATL::_GetOleDBType(refType);  
    }

    template <typename _Type,typename _Opaque>
    inline DBTYPE GetOleDBType(stlsoft::true_typedef<_Type,_Opaque>& ) throw ()
    {        
        static _Type m_T;
        return ATL::_GetOleDBType(m_T);  
    }

    template <typename _Type>
    inline DBTYPE GetOleDBType(_Type& ) throw ()
    {        
        static _Type m_T;
        return ATL::_GetOleDBType(m_T);  
    }
    
    
    //******************************************************************************
    //CLASS    DBType
    /*!
    \brief    Class used to represents a mapping between a table and a C++ Class 

    \note      

    \author    claudio.albuquerque
    \date      04/05/2007 11:15:24
    */
    //******************************************************************************
    class DBType 
    {
        template <typename T> class TOLEDBType
        {
        public:

            static inline DBTYPE Get()
            {
                static T m_T;

                return ATL::_GetOleDBType(m_T);    
            }
        };


    public:

        template <class _TStr, typename _TType, size_t _dbTypeSize>
        DBType(const _TStr& strFieldName, uint32_t ordinalID, _TType (&dbType)[_dbTypeSize], DBBYTEOFFSET dataOffset,DBBYTEOFFSET statusOffset=0,DBBYTEOFFSET lengthOffset=0,BYTE nPrecision=0,BYTE nScale=0):
            m_strFieldName(c_str_ptr(strFieldName)),
            m_unOrdinalID(ordinalID),
            m_nLength(sizeof(_TType)*_dbTypeSize ),
            m_nPrecision(nPrecision),
            m_nScale(nScale),
            m_dataOffset(dataOffset),
            m_lengthOffset(lengthOffset),
            m_statusOffset(statusOffset)
        {                      

            m_wType = ATL::_GetOleDBType(dbType);

            return;
        }


        //Remove the const of TType
        template <class _TStr, typename _TType,size_t _dbTypeSize>
        DBType(const _TStr& strFieldName, uint32_t ordinalID,const _TType (&dbType)[_dbTypeSize], DBBYTEOFFSET dataOffset,DBBYTEOFFSET statusOffset=0,DBBYTEOFFSET lengthOffset=0,BYTE nPrecision=0,BYTE nScale=0):
            m_strFieldName(c_str_ptr(strFieldName)),
            m_unOrdinalID(ordinalID),
            m_nLength(sizeof(_TType)*_dbTypeSize ),
            m_nPrecision(nPrecision),
            m_nScale(nScale),
            m_dataOffset(dataOffset),
            m_lengthOffset(lengthOffset),
            m_statusOffset(statusOffset)
        {                      
            
            _TType refType[_dbTypeSize] ;
            
            m_wType = ATL::_GetOleDBType(refType);  
            
            return;
        }

        template <class _TStr, typename _TType>
        DBType(const _TStr& strFieldName, uint32_t ordinalID, _TType dbType, DBBYTEOFFSET dataOffset,DBBYTEOFFSET statusOffset=0,DBBYTEOFFSET lengthOffset=0,BYTE nPrecision=0,BYTE nScale=0):
            m_strFieldName(strFieldName),
            m_unOrdinalID(ordinalID),
            m_wType(GetOleDBType(dbType)),
            m_nLength(sizeof(dbType) ),
            m_nPrecision(nPrecision),
            m_nScale(nScale),
            m_dataOffset(dataOffset),
            m_lengthOffset(lengthOffset),
            m_statusOffset(statusOffset)
        {            
            return;
        }


        ~DBType()
        {
        }

        stringW         GetFieldName()      const       {return m_strFieldName;};
        DBTYPE          GetOrdinal()        const       {return static_cast<DBTYPE> (m_unOrdinalID);};
        DBTYPE          GetDBType()         const       {return m_wType;};
        DBLENGTH        GetDBLength()       const       {return m_nLength;};
        BYTE            GetPrecision()      const       {return m_nPrecision;};
        BYTE            GetScale()          const       {return m_nScale;};
        DBBYTEOFFSET    GetDataOffset()     const       {return m_dataOffset;};
        DBBYTEOFFSET    GetLengthOffset()   const       {return m_lengthOffset;};
        DBBYTEOFFSET    GetStatusOffset()   const       {return m_statusOffset;};

    private:
        // m_strFieldName Debug Purposes Only
        stringW         m_strFieldName;

        DBTYPE          m_wType;
        DBLENGTH        m_nLength;
        BYTE            m_nPrecision;
        BYTE            m_nScale;

        DBBYTEOFFSET    m_dataOffset; 
        DBBYTEOFFSET    m_lengthOffset; 
        DBBYTEOFFSET    m_statusOffset;

        uint32_t        m_unOrdinalID;
    };

    typedef std::vector<DBType>                 vecDBType;
    typedef std::map<stringW, vecDBType>        mapStringW_vecDBType;

}}; //EndNamespace

#pragma warning( pop )