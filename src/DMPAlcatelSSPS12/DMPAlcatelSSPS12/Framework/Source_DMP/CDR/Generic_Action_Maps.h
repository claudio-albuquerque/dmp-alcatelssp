
// On purpose
// #pragma  once


#ifndef DUAL_TYPE_DEFINITION_INCLUDED
    #error include "Source/Patterns_Types.h" is missing
#endif

#ifndef TYPE_INITIALIZER_INCLUDED
    #error include "Source/Type_Initializer.h" is missing
#endif


#if defined(DEFENITIONS) && (defined(DBMAPPING) || defined(SEQUENCIAL_DECODE) || defined(CONDITIONAL_DECODE) )
    #error Multiple Defintions Exist
#endif
#if defined(DBMAPPING) && (defined(DEFENITIONS) || defined(SEQUENCIAL_DECODE) || defined(CONDITIONAL_DECODE) )
    #error Multiple Defintions Exist
#endif
#if defined(SEQUENCIAL_DECODE) && (defined(DBMAPPING) || defined(DEFENITIONS) || defined(CONDITIONAL_DECODE) )
    #error Multiple Defintions Exist
#endif
#if defined(CONDITIONAL_DECODE) && (defined(DBMAPPING) || defined(SEQUENCIAL_DECODE) || defined(DEFENITIONS) )
    #error Multiple Defintions Exist
#endif



#undef BEGIN_MAP
#undef ACTION_MAP
#undef ACTION_MAP_EX
#undef SHARED_ACTION_MAP
#undef SHARED_ACTION_MAP_EX
#undef NOTIMPL_ACTION_MAP
#undef NOTIMPL_ACTION_MAP_EX
#undef END_MAP


#ifndef STRUCT_DATA_ALIGN
    #define STRUCT_DATA_ALIGN   __declspec(align(1))
#endif

#ifdef DEFENITIONS

#pragma message( "Generating Code for  DEFENITIONS" )

#define BEGIN_MAP(X)                                                                        template <int _TUseType> struct STRUCT_DATA_ALIGN X: public type_initializer  { typedef type_initializer  base_class; X();

    #define ACTION_MAP(SEL,TYPE,VARIAVEL, TRANSFORMACTION, DBMAPACTION)                     typename FrameworkPatterns::Types::DualTypeMap< _TUseType,  TYPE, TYPE::db_value_type >::value_type   VARIAVEL;
    #define ACTION_MAP_EX(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)            typename FrameworkPatterns::Types::DualTypeMap< _TUseType,  TYPEA, TYPEB >::value_type                VARIAVEL;

    #define SHARED_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define SHARED_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   

    #define NOTIMPL_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define NOTIMPL_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   

   
    #define END_MAP()                                                                       };

#endif




#ifdef DEFENITIONS_CONSTRUCTOR

#pragma message( "Generating Code for CONSTRUCTOR DEFENITIONS" )

    #define BEGIN_MAP(X)                                                                        template <int _TUseType> X<_TUseType>::X() { 

    #define ACTION_MAP(SEL,TYPE,VARIAVEL, TRANSFORMACTION, DBMAPACTION)                         base_class::init (VARIAVEL);
    #define ACTION_MAP_EX(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)                base_class::init (VARIAVEL);

    #define SHARED_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define SHARED_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   

    #define NOTIMPL_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define NOTIMPL_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   

   
    #define END_MAP()                                                                           };

#endif



#ifdef MAKE_FIRST_DEFENITIONS

#pragma message( "Generating Code for FIRST DEFENITIONS" )

    #define BEGIN_MAP(_NAME)                                                                struct STRUCT_DATA_ALIGN DB_ _NAME {

    #define ACTION_MAP(SEL,TYPE,VARIAVEL, TRANSFORMACTION, DBMAPACTION)                     TYPE                    VARIAVEL;
    #define ACTION_MAP_EX(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)            TYPE                    VARIAVEL;
    
    #define SHARED_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define SHARED_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   

    #define NOTIMPL_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define NOTIMPL_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)  

    #define ACTION_MAP_WITHSTATUS(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)      TYPE                    VARIAVEL;

    #define END_MAP()                                                                       };

#endif


#ifdef MAKE_SECOND_DEFENITIONS

#pragma message( "Generating Code for SECOND DEFENITIONS" )
    
    #define BEGIN_MAP(_NAME)                                                                struct STRUCT_DATA_ALIGN CDR_ _NAME {

    #define ACTION_MAP_EX(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)            TYPEB                   VARIAVEL;
    #define ACTION_MAP(SEL,TYPE,VARIAVEL, TRANSFORMACTION, DBMAPACTION)                     TYPE::db_value_type     VARIAVEL;
    
    #define ACTION_MAP_WITHSTATUS(SEL,TYPE,VARIAVEL, TRANSFORMACTION, DBMAPACTION)            TYPE::db_value_type      VARIAVEL;  TYPE::status_value_type   VARIAVEL_Status;
    #define ACTION_MAP_WITHSTATUS_EX(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)   TYPEB::db_value_type     VARIAVEL;  TYPEB::status_value_type  VARIAVEL_Status;

    #define SHARED_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define SHARED_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   

    #define NOTIMPL_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define NOTIMPL_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)  

    #define END_MAP()                                                                       };

#endif

#ifdef DBMAPPING

#pragma message( "Generating Code for  DBMAPPING" )

    #define BEGIN_MAP(_X)                                                                   BEGIN_SUB_DB_MAPPING(_X)

    #define ACTION_MAP(_SEL,_TYPE,_VARIAVEL, _TRANSFORMACTION, _DBMAPACTION)                _DBMAPACTION(_VARIAVEL, _TYPE::db_value_type)
    #define ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)      _DBMAPACTION(_VARIAVEL,_TYPEB)

    #define SHARED_ACTION_MAP(SEL,TYPE,VARIAVEL, TRANSFORMACTION, DBMAPACTION)              /*_DBMAPACTION(_VARIAVEL, _TYPE::db_value_type)*/
    #define SHARED_ACTION_MAP_EX(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)     /*_DBMAPACTION(_VARIAVEL,_TYPEB)*/

    #define NOTIMPL_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define NOTIMPL_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   

    #define ACTION_MAP_WITHSTATUS(SEL,TYPE,VARIAVEL, TRANSFORMACTION, DBMAPACTION)            _DBMAPACTION(_VARIAVEL, _TYPE::db_value_type, VARIAVEL_Status)
    #define ACTION_MAP_WITHSTATUS_EX(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)   _DBMAPACTION(_VARIAVEL,_TYPEB, VARIAVEL_Status)
    
    #define END_MAP()                                                                         END_SUB_DB_MAPPING()


#endif

#ifdef SEQUENCIAL_DECODE

#pragma message( "Generating Code for  SEQUENCIAL_DECODE" ) 
    #define BEGIN_MAP(_X)                                                                       static void decode(  _X<FirstType>& CDR, _X<SecondType>&  DBTable)

    #define ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)                     _TRANSFORMACTION(CDR._VARIAVEL, DBTable._VARIAVEL)
    #define ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)          _TRANSFORMACTION(CDR._VARIAVEL, DBTable._VARIAVEL)

    #define SHARED_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)              _TRANSFORMACTION(CDR._VARIAVEL, DBTable._VARIAVEL)
    #define SHARED_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)   _TRANSFORMACTION(CDR._VARIAVEL, DBTable._VARIAVEL)

    #define NOTIMPL_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              
    #define NOTIMPL_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   

    #define ACTION_MAP_WITHSTATUS(SEL,TYPE,VARIAVEL, TRANSFORMACTION, DBMAPACTION)              _TRANSFORMACTION(CDR._VARIAVEL, DBTable._VARIAVEL, )
    #define ACTION_MAP_WITHSTATUS_EX(SEL,TYPEA,TYPEB,VARIAVEL,TRANSFORMACTION, DBMAPACTION)     _DBMAPACTION(_VARIAVEL,_TYPEB, VARIAVEL_Status)

    #define END_MAP()                                                                           };


#endif

#ifdef CONDITIONAL_DECODE

#pragma message( "Generating Code for  CONDITIONAL_DECODE" )

    #define DECODE_HANDLER(_SEL,_TYPE,_TLV,_VARIAVEL)                                           case _SEL: _TYPE::decode(_TLV,_VARIAVEL); break;

    #define BEGIN_MAP(_X)                                                                       template <class _TTLV> static void decode(_TTLV& tlv, _X<SecondType>& DBTable ) { switch(tlv.get_type_value()) {

    #define ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)                     _TRANSFORMACTION(_SEL, _TYPE,tlv, DBTable._VARIAVEL)
    #define ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)          _TRANSFORMACTION(_SEL, _TYPEA,tlv, DBTable._VARIAVEL)

    #define SHARED_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)              _TRANSFORMACTION(_SEL, _TYPE,tlv, DBTable._VARIAVEL)
    #define SHARED_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION, _DBMAPACTION)   _TRANSFORMACTION(_SEL, _TYPEA,tlv, DBTable._VARIAVEL)

    #define NOTIMPL_ACTION_MAP(_SEL,_TYPE,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)              _TRANSFORMACTION(_SEL, _TYPE,tlv,  _T(#_VARIAVEL) )
    #define NOTIMPL_ACTION_MAP_EX(_SEL,_TYPEA,_TYPEB,_VARIAVEL,_TRANSFORMACTION,_DBMAPACTION)   _TRANSFORMACTION(_SEL, _TYPEA,tlv, _T(#_VARIAVEL) )

#define END_MAP()                                                                               default: ASN1::NOTImplemented::decode( tlv, _T("Switch Default")); break; }  };

#endif






