//******************************************************************************
// SRC-MODULE  : Framework
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Implementation of OLEDB Fast Rowset Mappings Macros
//
// CREATED ON  : 04/03/2007 13:04:28
//******************************************************************************

#pragma once


#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif

/*! Direct Dependencies:        
*/

//#include "./Source/DBType.h"


//
//  Generic Database Definitions
//
//
//  Warning DB Mapping uses auto ORDINAL ID so it's based on the sequence of declarations
//  of the corresponding structure and insertion into the vector
//
//

#define FIELD_NAME_BUILDER( _VAR )          CString ( _T("::") _T(#_VAR) )
#define FIELD_NAME_CONCAT(_VAR, ...)        CString (_VAR) + __VA_ARGS__

//! Starts a Database Type Mapping inside a class. 
#define BEGIN_DB_MAPPING(_NAME)                     public: \
                                                    typedef _NAME _classtype; \
                                                    template <class _DBType> void BuildDBMapping(std::vector<_DBType>& vecDBTypes) const \
                                                    { uint32_t unOrdinal(1); size_t stOffset(0); const TCHAR strBaseClass[] = _T(#_NAME);

#define END_DB_MAPPING                          }

//! Starts a Database Type Mapping inside a class. This mapping is intended to be used on a class that will be aggregated by another class
#define BEGIN_SUB_DB_MAPPING(_NAME)                 public: \
                                                    typedef _NAME _classtype; \
                                                    template <class _DBType> void BuildDBMapping(const TCHAR *pClass, std::vector<_DBType>& vecDBTypes, uint32_t& unOrdinal, size_t stOffset) const \
                                                    { CString strBaseClass ( pClass ); strBaseClass+= _T("::") _T(#_NAME);

#define END_SUB_DB_MAPPING                      }


//! Type Maps the variable inside a class, and pushes the result into a vector.
#define COLUMN_DB_MAP(_VAR)                     vecDBTypes.push_back( _DBType( FIELD_NAME_CONCAT( strBaseClass, FIELD_NAME_BUILDER(_VAR) ) , unOrdinal, _VAR, (DBBYTEOFFSET) stOffset + offsetof(_classtype, _VAR)) ); ++unOrdinal;

//! Type Maps the variable and its status object inside a class, and pushes the results into a vector.
#define COLUMN_DB_MAP_EX(VAR,STATS)             vecDBTypes.push_back(_DBType( FIELD_NAME_CONCAT(strBaseClass,FIELD_NAME_BUILDER(VAR)) , unOrdinal, VAR,stOffset + offsetof(_classtype, VAR),stOffset + offsetof(_classtype, STATS) ) ); ++unOrdinal;

//! Calls the Sub Mapping routine on a class so it can Type Map the variables inside it into a vector.
#define GET_SUB_DB_MAPPING(_VAR)                 _VAR.BuildDBMapping ( FIELD_NAME_CONCAT(strBaseClass,FIELD_NAME_BUILDER(_VAR)), vecDBTypes, unOrdinal, stOffset+offsetof(_classtype, _VAR) );

//! Calls the Sub Mapping routine on a base class so it can Type Map the variables inside it into a vector.
#define GET_BASECLASS_SUB_DB_MAPPING(_TYPE)      _TYPE::BuildDBMapping (FIELD_NAME_CONCAT(strBaseClass,FIELD_NAME_BUILDER(_TYPE)), vecDBTypes, unOrdinal, stOffset);

//! In case a Sub Mapping routine exists it calls GET_SUB_DB_MAPPING if it does not exist it calls COLUMN_DB_MAP.
#define AUTOSEL_COLUMN_DB_MAP(_VAR,_TYPE)       __if_exists(_TYPE::BuildDBMapping) {GET_SUB_DB_MAPPING(_VAR)} __if_not_exists(_TYPE::BuildDBMapping) {COLUMN_DB_MAP(_VAR)}
#define AUTOSEL_COLUMN_DB_MAP_EX(_VAR,_TYPE, _STATS)       __if_exists(_TYPE::BuildDBMapping) {GET_SUB_DB_MAPPING(_VAR)} __if_not_exists(_TYPE::BuildDBMapping) {COLUMN_DB_MAP_EX(_VAR,_STATS)}



