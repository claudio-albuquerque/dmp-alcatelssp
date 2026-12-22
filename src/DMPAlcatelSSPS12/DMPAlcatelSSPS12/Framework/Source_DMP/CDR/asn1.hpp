//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : CDR BCD Fields Data Helpers
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
    #pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
    Source_DMP/CDR/CDR_BinaryFields.h
*/

#include "Source_Utils/Memory/Shared_Buffer.h"
#include "Source_DMP/CDR/CDR_BinaryFields.h"


#include "ASN1.hpp.tmh"


namespace FrameworkDMP { namespace CDR { namespace ASN1 {

    #define ASN1ALIGN __declspec(align(1))



    enum ClassTypes
    {
        Universal       = 0,
        Application     = 1,
        ContextSpecific = 2,
        Private         = 3
    };

    enum UniversalTypes
    {
        ReservedBER     = 0,
        Boolean         = 1,
        Integer         = 2,
        Bit_String       = 3,
        Octet_String     = 4,
        Null            = 5,
        OID             = 6,
        ObjDescType     = 7, 
        ExternalType_InstanceOfType = 8,
        Real            = 9,
        Enumerated      = 10,
        EmbeddedPDV     = 11,
        UTF8_String      = 12,
        //13 - 15 Reserved for future editions of this Recommendation | International Standard
        Sequence        = 16,   //Sequence and Sequence-of types
        Set             = 17,   //Set and Set-of types
        String18        = 18,
        String19        = 19,
        String20        = 20,
        String21        = 21,
        String22        = 22,
        Time23          = 23,
        Time24          = 24,
        //UNIVERSAL 35-30 More character string types
        //UNIVERSAL 31-... Reserved for addenda to this Recommendation | International Standard
    };


    struct ASN1ALIGN BigEndianASNSpec
    {
        typedef FrameworkDMP::CDR::Binary::DataHelpers::BigEndian       DataReader;

        struct LengthMap
        {
            uint8_t     Length      : 7;
            uint8_t     LengthType  : 1;
        };

        struct ExtendedTypeMap 
        {
            uint8_t     Value       : 7;
            uint8_t     Continue    : 1;
        };

        struct TypeMap
        {                        
            uint8_t     Type        : 5;
            uint8_t     PC          : 1;
            uint8_t     Class       : 2;
        };

    };

    struct ASN1ALIGN LitleEndianASNSpec
    {
        typedef FrameworkDMP::CDR::Binary::DataHelpers::LittleEndian       DataReader;

        struct LengthMap
        {
            uint8_t     LengthType  : 1;
            uint8_t     Length      : 7;
        };

        struct ExtendedTypeMap 
        {
            uint8_t     Continue    : 1;
            uint8_t     Value       : 7;
        };

        struct TypeMap
        {
            uint8_t     Class       : 2;
            uint8_t     PC          : 1;
            uint8_t     Type        : 5;
        };

    };

    
    
//******************************************************************************
//CLASS     TLV
/*!
\brief      Implements the type, length and value iterator

\note      _TASNSpec - ASN representation [bigendian or littleendian]

\author    claudio.albuquerque
\date      03/10/2007 16:35:29
*/
//******************************************************************************
    template <typename _TASNSpec = BigEndianASNSpec>
    class TLV 
    {
    private:

        typedef typename _TASNSpec::LengthMap           LengthMap;
        typedef typename _TASNSpec::ExtendedTypeMap     ExtendedTypeMap;
        typedef typename _TASNSpec::TypeMap             TypeMap;


        typedef Binary::UFld_Sz1 <FrameworkDMP::CDR::Policy::NoValidation,typename _TASNSpec::DataReader>           UFld_Sz1;
        typedef Binary::UFld_Sz2 <FrameworkDMP::CDR::Policy::NoValidation,typename _TASNSpec::DataReader>           UFld_Sz2;
        typedef Binary::Fld_Sz3  <FrameworkDMP::CDR::Policy::NoValidation,typename _TASNSpec::DataReader>           UFld_Sz3;
        typedef Binary::UFld_Sz4 <FrameworkDMP::CDR::Policy::NoValidation,typename _TASNSpec::DataReader>           UFld_Sz4;
        typedef Binary::Fld_Sz5  <FrameworkDMP::CDR::Policy::NoValidation,typename _TASNSpec::DataReader>           UFld_Sz5;
        typedef Binary::Fld_Sz6  <FrameworkDMP::CDR::Policy::NoValidation,typename _TASNSpec::DataReader>           UFld_Sz6;
        typedef Binary::Fld_Sz7  <FrameworkDMP::CDR::Policy::NoValidation,typename _TASNSpec::DataReader>           UFld_Sz7;
        typedef Binary::UFld_Sz8 <FrameworkDMP::CDR::Policy::NoValidation,typename _TASNSpec::DataReader>           UFld_Sz8;
        
        
    public:
        
        enum eTypeClass {Universal = 0, Application = 1, ContextSpecific = 2, Private = 3 };

        typedef Exceptions::TException<stringT,void>             TLVException;

    public:        
        TLV(BYTE* base_pointer, size_t buffer_size, size_t buffer_offset = 0 ):
            m_pTBase(reinterpret_cast<TypeMap*> (base_pointer + buffer_offset)),            
            m_unBufferSize(buffer_size - buffer_offset),
            m_pLBase(reinterpret_cast<LengthMap*> (m_pTBase + sizeof(TypeMap) + ByteSizeOfExtendedType()) ),
            m_unOffset(0),
            m_bInvalid(false)
            
        {

            if (NULL == m_pTBase || NULL == m_pLBase) {
                throw(TLVException(stringT(_T("Base pointers is assigned to NULL"))));
            }
        }

        TLV(const TLV& copy_value): 
            m_pTBase(copy_value.m_pTBase),
            m_pLBase(copy_value.m_pLBase),
            m_unOffset(copy_value.m_unOffset),
            m_bInvalid(copy_value.m_bInvalid),
            m_unBufferSize(copy_value.m_unBufferSize)
        {

            if (NULL == m_pTBase || NULL == m_pLBase) {
                throw(TLVException(stringT(_T("Base pointers is assigned to NULL"))));
            }
        }

        uint32_t get_type_value() const
        {            
            if (0x1F != m_pTBase->Type) {

                return m_pTBase->Type;
            } 

            uint32_t unSizeOfType = ByteSizeOfExtendedType();

            if (unSizeOfType > sizeof(uint32_t) ) {
                throw (TLVException(_T("Size Of Type Excededs Bounds")));
            }

            ExtendedTypeMap *pTypeMap = reinterpret_cast<ExtendedTypeMap*> (m_pTBase + 1);

            uint32_t unRetval(0);
            for (uint32_t unCounter = 0; unCounter < unSizeOfType ; ++unCounter, ++pTypeMap)
            {
                unRetval |= pTypeMap->Value;

                if (unCounter + 1 < unSizeOfType) {
                    unRetval <<= 7;
                }
            }


            return unRetval;
        }


        bool get_pc() const
        {
            return m_pTBase->PC == 0 ? false : true ;
        }

        eTypeClass get_class() const
        {
            return (eTypeClass) m_pTBase->Class;
        }

        bool is_eof() const
        {
            return m_bInvalid;
        }

        //
        // Will move to the next logic TLV
        //
        TLV operator++(int)
        {
            TLV RetVal (*this);
            
            JumpNextTLV();

            return RetVal;

        }

        //
        // Will move to the next logic TLV
        //
        TLV operator++()
        {
            JumpNextTLV();

            return *this;
        }



        void skip_next_datablock()
        {
            // ignore if this a primitive or constructed type
            JumpNextTLV(false);
        }

        intptr_t get_base_pointer() const 
        {
            return m_pTBase;
        }

        intptr_t get_pointer_to_data() const 
        {
            return reinterpret_cast<intptr_t> (m_pTBase + get_tlv_size() );
        }

        size_t get_offset() const
        {
            return m_unOffset;
        }

        //
        // Returns: 
        //      _UI64_MAX for Indefinitive Length else the Value of Length
        // 
        uint64_t get_length() const
        {
            using namespace FrameworkDMP::CDR;

            //Indefinitive Length
            if (1 == m_pLBase->LengthType && 0 == m_pLBase->Length) {
                return _UI64_MAX;
            }

            //Short Length
            if (0 == m_pLBase->LengthType) {
                return m_pLBase->Length;
            }

            //Long Length
            //if (1 == m_pLBase->LengthType) {

            void *pFollowingBytes = m_pLBase + sizeof(LengthMap);
            uint64_t unRetVal;
            //
            // Implement support for max size of int64
            //
            switch (ByteSizeOfExtendedLength()) 
            {
            case 0:
                return 0;

            case 1:
                {
                    UFld_Sz1 *pValue = reinterpret_cast<UFld_Sz1*> (pFollowingBytes);

                    uint8_t value;
                    pValue->Get(value);
                    
                    unRetVal = value;
                    break;
                }


            case 2:
                {
                    UFld_Sz2 *pValue = reinterpret_cast<UFld_Sz2*> (pFollowingBytes);

                    uint16_t value;
                    pValue->Get(value);

                    unRetVal = value;
                    break;
                }                    


            case 3:
                {
                    UFld_Sz3 *pValue = reinterpret_cast<UFld_Sz3*> (pFollowingBytes);

                    uint32_t value;
                    pValue->Get(value);

                    unRetVal = value;
                    break;
                }         

            case 4:
                {
                    UFld_Sz4 *pValue = reinterpret_cast<UFld_Sz4*> (pFollowingBytes);

                    uint32_t value;
                    pValue->Get(value);

                    unRetVal = value;
                    break;
                }       
            case 5:
                {
                    UFld_Sz5 *pValue = reinterpret_cast<UFld_Sz5*> (pFollowingBytes);

                    uint64_t value;
                    pValue->Get(value);

                    unRetVal = value;
                    break;
                }       

            case 6:
                {
                    UFld_Sz6 *pValue = reinterpret_cast<UFld_Sz6*> (pFollowingBytes);

                    uint64_t value;
                    pValue->Get(value);

                    unRetVal = value;
                    break;
                }       

            case 7:
                {
                    UFld_Sz7 *pValue = reinterpret_cast<UFld_Sz7*> (pFollowingBytes);

                    uint64_t value;
                    pValue->Get(value);

                    unRetVal = value;
                    break;
                }       
            case 8:
                {
                    UFld_Sz8 *pValue = reinterpret_cast<UFld_Sz8*> (pFollowingBytes);

                    uint64_t value;
                    pValue->Get(value);

                    unRetVal = value;
                    break;
                }       
           
            default:
                throw(TLVException(_T("Length Size in ASN excededs SizeOf(uint64_t)")));                
            }

            return unRetVal;
        }




        uint32_t get_tlv_size() const
        {
            return sizeof(TypeMap) + sizeof(LengthMap) + ByteSizeOfExtendedType() + ((uint32_t) ByteSizeOfExtendedLength());
        }

    private:

        void        JumpNextTLV()
        {
            JumpNextTLV( get_pc() );
        }

        void        JumpNextTLV(bool is_constructed)
        {
            size_t          unOffset = 0;
            TypeMap*        pTBase   = NULL;            

            if ( true == InvalidBufferIndex(get_tlv_size()) ) {
                RUNTIME_ASSERT(FALSE);
                return;
            }

            if (true == is_constructed) {
                
                pTBase = reinterpret_cast<TypeMap*> ( m_pTBase + get_tlv_size() );
                unOffset += get_tlv_size();
            } else {

                pTBase = reinterpret_cast<TypeMap*> ( m_pTBase + get_tlv_size() + get_length() );
                unOffset += get_tlv_size() + (size_t) get_length();
            }

            m_unOffset += unOffset;
            m_pTBase = pTBase;
            m_pLBase = reinterpret_cast<LengthMap*> ( pTBase + sizeof(TypeMap) + ByteSizeOfExtendedType());
            
        }

        uint32_t        ByteSizeOfExtendedType() const
        {

            if ( true == InvalidBufferIndex < sizeof(TypeMap) >() ) {                
                return 0;
            }
                                
            if (0x1F != m_pTBase->Type) {
                return 0;
            }
            
            ExtendedTypeMap *pTypeMap = reinterpret_cast<ExtendedTypeMap*> (m_pTBase + sizeof(TypeMap));
            uint32_t unCounter(1);
            
            while( pTypeMap->Continue == 1 ) 
            {              
                ++unCounter;
                ++pTypeMap;
            };

            return unCounter;
        }
        
        uint64_t        ByteSizeOfExtendedLength() const
        {

            // Infinitive & Short Length
            if ((0 == m_pLBase->LengthType && 0 == m_pLBase->Length) || 0 == m_pLBase->LengthType ){
                return 0;
            }

            //Long Length [ if (1 == m_pLBase->LengthType) ]
            return m_pLBase->Length * sizeof(uint8_t);            
        }

        template < size_t   check_size>
        bool           InvalidBufferIndex() const
        {
            if (m_unBufferSize <= (m_unOffset + check_size) ) {

                return (m_bInvalid = true);
            }

            return false;
        }
        
        bool           InvalidBufferIndex(size_t   check_size = 0) const
        {
            if (m_unBufferSize <= (m_unOffset + check_size) ) {
    
                m_bInvalid = true;
                return true;
            }

            return false;
        }

    private:
        mutable bool            m_bInvalid;
        size_t                  m_unBufferSize;
        size_t                  m_unOffset;
        TypeMap*                m_pTBase;
        LengthMap*              m_pLBase;       
    };





//******************************************************************************
//CLASS     DecoderEngine
/*!
\brief      Implements a generic decoding engine

\note      _TCDR     - CDR class that implements the decode function [decode (tlv, cdr_table)]
           _TTable   - Table class that implements the required structured required by the CDR class
           _TASNSpec - ASN representation [bigendian or littleendian]

\author    claudio.albuquerque
\date      03/10/2007 16:35:29
*/
//******************************************************************************
    template <  class _TCDR, 
                class _TTable, 
                class _TASNSpec = ASN1::BigEndianASNSpec>
    struct DecoderEngine
    {


        void Decode(const uint32_t un_cdr_type, FrameworkUtils::Memory::shared_buffer<BYTE>& buffer) 
        {
            if (0 == buffer.get_size() || NULL == buffer.get()) {
                RUNTIME_ASSERT(FALSE);
                return;
            }
            
            std::tr1::shared_ptr<BYTE> pTableCDRBuffer ( (BYTE*) new _TTable() );
            _TTable* pTable = (_TTable*) pTableCDRBuffer.get();


            ASN1::TLV<_TASNSpec> cTLV ( buffer.get(),buffer.get_size() );

            cTLV++;
            while (buffer.get_size() > cTLV.get_offset() && cTLV.is_eof() == false) { 
                _TCDR::decode( cTLV , pTable->cCDR );
                cTLV++;
            }

            buffer.set ( pTableCDRBuffer, sizeof(_TTable));            
        }
    };


//******************************************************************************
//CLASS     NOTImplemented
/*!
\brief      Implements a generic decoding engine

\note      _TCDR     - CDR class that implements the decode function [decode (tlv, cdr_table)]
           _TTable   - Table class that implements the required structured required by the CDR class
           _TASNSpec - ASN representation [bigendian or littleendian]

\author    claudio.albuquerque
\date      03/10/2007 16:35:29
*/
//******************************************************************************
    class NOTImplemented
    {
    public:       

        template<class _TLV>
        static void decode(const _TLV& tlv, TCHAR* variavel_name)
        {
        
            DoTraceMessage(LogInfo,"Not Implemented %!WSTR!", variavel_name); 

            RUNTIME_ASSERT(FALSE);
            return;
        }

    };

    typedef NOTImplemented      NOTImplementedSET;




}}}; //END Namespace