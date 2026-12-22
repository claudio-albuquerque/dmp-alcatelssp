//******************************************************************************
// SRC-MODULE  : Framework - DMP
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : CDR BCD Fields
//
// CREATED ON  : 04/03/2007 12:14:36
//******************************************************************************

#pragma once

#ifdef PRINT_FILE_DETAILS_ON_COMPILATION
#pragma message( "Compiling " __FILE__ " Last modified on " __TIMESTAMP__ )
#endif


/*! Direct Dependencies:
CDR_BinaryDataHelpers.h
*/


#include "CDR_GenericPolicies.h"
#include "CDR_BinaryDataHelpers.h"
#include <stlsoft/util/true_typedef.hpp>
#include <stlsoft/util/printf_traits.hpp>

#pragma pack (push) 
#pragma pack (1)


namespace FrameworkDMP { namespace CDR { namespace Binary { 


    
    template <  typename _TValueType,
                typename _TDBValueType,                   
                class    _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class    _TDataReader = DataHelpers::LittleEndian
    >
    class Fld_Generic
    {
    public:
        typedef             _TValueType                             value_type;
        typedef             _TDBValueType                           db_value_type;
        typedef typename    _TValidData::status_value_type          status_value_type;
    public:
        Fld_Generic()  {}

        //
        // Operator Overload that reads the value into db_value [using Get(db_value_type) method]
        //
        void operator >> (db_value_type& db_value) const throw()
        {
            Get(db_value);
        }

        //
        // Operator Overload that reads the value into db_value [using Get(value_type) method]
        //
        void operator >> (value_type& value) const throw()
        {
            Get(value);
        }

        //
        // Return the value [using Get() method]
        //
        value_type Get() const throw()
        {
            value_type tmp;

            Get(tmp);

            return tmp;
        }

        //
        // Read the value into ref and read/set the read_status using definitions in the _TValidData<status_value_type> specialization
        //
        void    Get(db_value_type& ref, status_value_type& read_status) const throw()
        {   
            if ( _TValidData::Valid(Value) == true) {
                ref = _TDataReader::BuildNumber (Value);
                read_status = _TValidData<status_value_type>::ValidNumber::Value
            } else {
                ref = _TValidData::InvalidNumberValue;
                read_status = _TValidData<status_value_type>::InvalidNumber::Value
            }           
        };
        
        //
        // Read the value into ref 
        //
        void    Get(db_value_type& ref) const throw()
        {   
            if ( _TValidData::Valid(Value) == true) {
                ref = _TDataReader::BuildNumber (Value);
            } else {
                ref = _TValidData::InvalidNumber<void>::Value;
            }           
        };

        //
        // Read the value into ref 
        //
        void    Get(value_type& ref) const throw()
        {   
            if ( _TValidData::Valid(Value) == true) {
                ref = _TDataReader::BuildNumber (Value);
            } else {
                ref = _TValidData::InvalidNumber<void>::Value;
            }           
        };

        //
        // Operator Overload that reads the value into a string class [ using Get() method ]
        //
        template<class _TString>
        void operator >> (_TString& rstr) const throw()
        {   
            Get(rstr);
        }

        //
        // Reads the value into rstr, rstr must be a String Class that implements operator+=        
        //
        template<class _TString>
        void    Get(_TString& rstr) const throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

            if ( _TValidData::Valid(Value) == true) {
                rstr += (_TDataReader::BuildChar(Value >> 4));
                rstr += (_TDataReader::BuildChar(Value & 0xf));
            }          

        };

        //
        // Reads the value into rstr, rstr must be a String Class that implements operator+=
        // and read/set the read_status using definitions in the _TValidData<status_value_type> specialization
        //
        template <typename _TString>
        void    Get(_TString& rstr, status_value_type& read_status) const throw()
        {   
            STATIC_ASSERT_NOT_CLASS(_TString);

            if ( _TValidData::Valid(Value) == true) {
                rstr+= (_TDataReader::BuildChar(Value));
                read_status = _TValidData::ValidNumber<status_value_type>::Value;
            } else {
                rstr+= _TValidData::InvalidNumber<_TString>::Value;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value
            }           
        };

    private:       
        value_type    Value;

    };    


    template <  typename _TValueType,                                
                class _TValidData,
                class _TDataReader
    >
    class Fld_Generic <_TValueType,_TValueType, _TDataReader, _TValidData> 
    {
    public:
        typedef             _TValueType                             value_type;
        typedef             _TValueType                             db_value_type;
        typedef typename    _TValidData::status_value_type          status_value_type;
    public:
        Fld_Generic()  {}

        //
        // Operator Overload that reads the value into db_value [using Get(db_value_type) method]
        //
        void operator >> (db_value_type& db_value) const throw()
        {
            Get(db_value);
        }

        //
        // Return the value [using Get(db_value_type) method]
        //
        value_type Get() const throw()
        {
            value_type tmp;

            Get(tmp);

            return tmp;
        }

        //
        // Read the value into ref and read/set the read_status using definitions in the _TValidData<status_value_type> specialization
        //
        void    Get(db_value_type& ref, status_value_type& read_status) const throw()
        {   
            if ( _TValidData::Valid(Value) == true) {
                ref = _TDataReader::BuildNumber (Value);
                read_status = _TValidData<status_value_type>::ValidNumber::Value
            } else {
                ref = _TValidData::InvalidNumberValue;
                read_status = _TValidData<status_value_type>::InvalidNumber::Value
            }           
        };

        //
        // Read the value into ref 
        //
        void    Get(db_value_type& ref) const throw()
        {   
            if ( _TValidData::Valid(Value) == true) {
                ref = _TDataReader::BuildNumber (Value);
            } else {
                ref = _TValidData::InvalidNumber<void>::Value;
            }           
        };

        //
        // Operator Overload that reads the value into a String Class
        //
        template<class _TString>
        void operator >> (_TString& rstr) const throw()
        {   
            Get(rstr);
        }

        //
        // Reads the value into rstr, rstr must be a String Class that implements operator+=
        //
        template<class _TString>
        void    Get(_TString& rstr) const throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

            TCHAR szTempBuffer[(sizeof(_TValueType) + 2) * 2];

            if ( _TValidData::Valid(Value) == true) {

                _itot_s (Value, szTempBuffer, 10);
                rstr += szTempBuffer;

//                 rstr += (_TDataReader::BuildChar(Value >> 4));
//                 rstr += (_TDataReader::BuildChar(Value & 0xf));
            }
//             else {
//                 rstr += _TValidData::InvalidNumber<_TString>::Value;
//             }           

        };

        //
        // Reads the value into rstr, rstr must be a String Class that implements operator+=
        // and read/set the read_status using definitions in the _TValidData<status_value_type> specialization
        //
        template <typename _TString>
        void    Get(_TString& rstr, status_value_type& read_status) const throw()
        {   
            STATIC_ASSERT_NOT_CLASS(_TString);

            if ( _TValidData::Valid(Value) == true) {
                rstr+= (_TDataReader::BuildChar(Value));
                read_status = _TValidData::ValidNumber<status_value_type>::Value;
            } else {
                rstr+= _TValidData::InvalidNumber<_TString>::Value;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value
            }           
        };

    
    private:       
        value_type    Value;

    };





    //******************************************************************************
    //CLASS     UFld_Sz1
    /*!
    \brief     1 Byte Unsigned Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader = DataHelpers::LittleEndian
    >
    class UFld_Sz1: public Fld_Generic<uint8_t,uint8_t, _TDataReader, _TValidData>
    {
    public:
        UFld_Sz1()  { STATIC_ASSERT( sizeof (UFld_Sz1)==1, SIZEOF_CDR_UFld_Sz1_IS_WRONG) }

    };







    //******************************************************************************
    //CLASS     SFld_Sz1
    /*!
    \brief     1 Byte Signed Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader = DataHelpers::LittleEndian
    >
    class SFld_Sz1: public Fld_Generic<sint8_t, uint8_t, _TValidData,_TDataReader>
    {

    public:
        SFld_Sz1()  { STATIC_ASSERT( sizeof (SFld_Sz1)==1, SIZEOF_CDR_SFld_Sz1_IS_WRONG) }

    };


    //******************************************************************************
    //CLASS    UFld_Sz2
    /*!
    \brief     2 Bytes Unsigned Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader = DataHelpers::LittleEndian
    >
    class UFld_Sz2: public Fld_Generic< uint16_t, sint32_t, _TValidData,_TDataReader>
    {

    public:
        UFld_Sz2()  { STATIC_ASSERT( sizeof (UFld_Sz2)==2, SIZEOF_CDR_UFld_Sz2_IS_WRONG) }

    };


    //******************************************************************************
    //CLASS    SFld_Sz2
    /*!
    \brief     2 Bytes Signed Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader = DataHelpers::LittleEndian
    >
    class SFld_Sz2: public Fld_Generic< sint16_t, /*sint16_t,*/ _TValidData,_TDataReader>
    {

    public:
        SFld_Sz2()  { STATIC_ASSERT( sizeof (SFld_Sz2)==2, SIZEOF_CDR_SFld_Sz2_IS_WRONG) }


    };



    //******************************************************************************
    //CLASS    Fld_Sz3
    /*!
    \brief     3 Bytes Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader = DataHelpers::LittleEndian
    >
    class Fld_Sz3
    {
    public:
        typedef     sint32_t                                db_value_type;
        typedef     uint32_t                                value_type;
        typedef typename _TValidData::status_value_type     status_value_type;

    public:
        Fld_Sz3()  { STATIC_ASSERT( sizeof (Fld_Sz3)==3, SIZEOF_CDR_UFld_Sz3_IS_WRONG) }


        void    Get(db_value_type& db_value) throw()
        {
            uint32_t tempVal;

            Get(tempVal);

            db_value = (sint32_t) (tempVal);            
        }

        void operator >> (db_value_type& db_value)
        {   
            Get(db_value);
        }

        void operator >> (value_type& db_value)
        {   
            Get(db_value);
        }

        void    Get(value_type& ref) throw()
        {   
            if ( _TValidData::Valid(unValue[2],unValue[1],unValue[0]) == true) {
                ref = _TDataReader::BuildNumber (unValue[2],unValue[1],unValue[0]);
            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            }                  
        };


        void    Get(db_value_type& db_value, status_value_type& read_status) throw()
        {
            uint32_t tempVal;

            Get(tempVal, read_status);

            db_value = (sint32_t) (tempVal);   
        }

        void    Get(value_type& ref, status_value_type& read_status) throw()
        {   
            if ( _TValidData::Valid(unValue[2],unValue[1],unValue[0]) == true) {
                ref = _TDataReader::BuildNumber (unValue[2],unValue[1],unValue[0]);
                read_status = _TValidData::ValidNumber<status_value_type>::Value
            } else {
                ref = _TValidData::InvalidNumberValue;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value
            }           
        };


        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            if (_TValidData::Valid(unValue)==true) rstr+=(_TDataReader::BuildChar(unValue));
        };

    private:

        uint8_t    unValue[3];

    };

    //******************************************************************************
    //CLASS    UFld_Sz4
    /*!
    \brief     4 Bytes Unsigned Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader = DataHelpers::LittleEndian
                >
    class UFld_Sz4: public Fld_Generic< uint32_t, sint64_t, _TValidData,_TDataReader>
    {

    public:
        UFld_Sz4() { STATIC_ASSERT( sizeof (UFld_Sz4)==4, SIZEOF_CDR_UFld_Sz4_IS_WRONG) }

    };

    //******************************************************************************
    //CLASS    SFld_Sz4
    /*!
    \brief     4 Bytes Signed Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader = DataHelpers::LittleEndian
    >
    class SFld_Sz4: public Fld_Generic< sint32_t, /*sint32_t,*/ _TValidData,_TDataReader>
    {

    public:
        SFld_Sz4() { STATIC_ASSERT( sizeof (SFld_Sz4)==4, SIZEOF_CDR_SFld_Sz4_IS_WRONG) }

    };

    
    //******************************************************************************
    //CLASS    Fld_Sz5
    /*!
    \brief     5 Bytes Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::LittleEndian
    >
    class Fld_Sz5
    {
    public:
        typedef     sint64_t                                db_value_type;
        typedef     uint64_t                                value_type;
        typedef typename _TValidData::status_value_type     status_value_type;

    public:
        Fld_Sz5()  { STATIC_ASSERT( sizeof (Fld_Sz5)==5, SIZEOF_CDR_Fld_Sz5_IS_WRONG) }

        void    Get(db_value_type& db_value) throw()
        {
            uint64_t tempVal;

            Get(tempVal);

            db_value = (sint64_t) (tempVal);            
        }

        void operator >> (db_value_type& db_value)
        {   
            Get(db_value);
        }

        void operator >> (value_type& db_value)
        {   
            Get(db_value);
        }

        void    Get(value_type& ref) throw()
        {   
            if ( _TValidData::Valid(unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]) == true) {
                ref = _TDataReader::BuildNumber (unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]);
            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            }                  
        };

        void    Get(db_value_type& db_value, status_value_type& read_status) throw()
        {
            uint32_t tempVal;

            Get(tempVal, read_status);

            db_value = (sint64_t) (tempVal);   
        }


        void    Get(value_type& ref, status_value_type& read_status) throw()
        {   
            if ( _TValidData::Valid(unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]) == true) {
                ref = _TDataReader::BuildNumber (unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]);
                read_status = _TValidData::ValidNumber<status_value_type>::Value
            } else {
                ref = _TValidData::InvalidNumber<value_type>::Value;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value
            }           
        };


        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            if (_TValidData::Valid(unValue)==true) rstr+=(_TDataReader::BuildChar(unValue));
        };

    private:

        uint8_t    unValue[5];

    };
    //******************************************************************************
    //CLASS    Fld_Sz6
    /*!
    \brief     6 Bytes Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::LittleEndian
    >
    class Fld_Sz6
    {
    public:
        typedef     sint64_t                                db_value_type;
        typedef     uint64_t                                value_type;
        typedef typename _TValidData::status_value_type     status_value_type;

    public:
        Fld_Sz6()  { STATIC_ASSERT( sizeof (Fld_Sz6)==6, SIZEOF_CDR_Fld_Sz6_IS_WRONG) }

        void    Get(db_value_type& db_value) throw()
        {
            uint64_t tempVal;

            Get(tempVal);

            db_value = (sint64_t) (tempVal);            
        }

        void operator >> (db_value_type& db_value)
        {   
            Get(db_value);
        }

        void operator >> (value_type& db_value)
        {   
            Get(db_value);
        }

        void    Get(value_type& ref) throw()
        {   
            if ( _TValidData::Valid(unValue[5], unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]) == true) {
                ref = _TDataReader::BuildNumber (unValue[5], unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]);
            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            }                  
        };


        void    Get(db_value_type& db_value, status_value_type& read_status) throw()
        {
            uint32_t tempVal;

            Get(tempVal, read_status);

            db_value = (sint64_t) (tempVal);   
        }

        void    Get(value_type& ref, status_value_type& read_status) throw()
        {   
            if ( _TValidData::Valid(unValue[5], unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]) == true) {
                ref = _TDataReader::BuildNumber (unValue[5], unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]);
                read_status = _TValidData::ValidNumber<status_value_type>::Value
            } else {
                ref = _TValidData::InvalidNumber<value_type>::Value;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value
            }           
        };


        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            if (_TValidData::Valid(unValue)==true) rstr+=(_TDataReader::BuildChar(unValue));
        };

    private:

        uint8_t    unValue[6];

    };

    //******************************************************************************
    //CLASS    Fld_Sz7
    /*!
    \brief     7 Bytes Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::LittleEndian
    >
    class Fld_Sz7
    {
    public:
        typedef     sint64_t                                db_value_type;
        typedef     uint64_t                                value_type;
        typedef typename _TValidData::status_value_type     status_value_type;

    public:
        Fld_Sz7()  { STATIC_ASSERT( sizeof (Fld_Sz7)==7, SIZEOF_CDR_Fld_Sz7_IS_WRONG) }

        void    Get(db_value_type& db_value) throw()
        {
            uint64_t tempVal;

            Get(tempVal);

            db_value = (sint64_t) (tempVal);            
        }

        void operator >> (db_value_type& db_value)
        {   
            Get(db_value);
        }

        void operator >> (value_type& db_value)
        {   
            Get(db_value);
        }

        void    Get(value_type& ref) throw()
        {   
            if ( _TValidData::Valid(unValue[6],unValue[5], unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]) == true) {
                ref = _TDataReader::BuildNumber (unValue[6],unValue[5], unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]);
            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            }                  
        };



        void    Get(db_value_type& db_value, status_value_type& read_status) throw()
        {
            uint32_t tempVal;

            Get(tempVal, read_status);

            db_value = (sint64_t) (tempVal);   
        }

        void    Get(value_type& ref, status_value_type& read_status) throw()
        {   
            if ( _TValidData::Valid(unValue[6],unValue[5], unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]) == true) {
                ref = _TDataReader::BuildNumber (unValue[6],unValue[5], unValue[4],unValue[3],unValue[2],unValue[1],unValue[0]);
                read_status = _TValidData::ValidNumber<status_value_type>::Value
            } else {
                ref = _TValidData::InvalidNumber<value_type>::Value;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value
            }           
        };


        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            if (_TValidData::Valid(unValue)==true) rstr+=(_TDataReader::BuildChar(unValue));
        };

    private:

        uint8_t    unValue[7];

    };
    //******************************************************************************
    //CLASS    UFld_Sz8
    /*!
    \brief     8 Bytes Unsigned Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::LittleEndian
    >
    class UFld_Sz8
    {
    public:
        typedef             uint64_t                           value_type;
        typedef             TCHAR                              db_value_type[stlsoft::printf_traits<value_type>::size];
        typedef typename    _TValidData::status_value_type     status_value_type;

    public:

        UFld_Sz8()    {STATIC_ASSERT( sizeof (UFld_Sz8)==8, SIZEOF_CDR_UFld_Sz8_IS_WRONG) }

        void    Get(value_type& ref ) throw()
        {   
            if ( _TValidData::Valid(unValue) == true) {

                ref=_TDataReader::BuildNumber(unValue);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            } 

        };


        void operator >> (value_type& ref) throw()
        {
            Get(ref);
        }

        template<typename _TString>
        void operator >> (_TString& rstr) throw()
        {
            Get(rstr);
        }

        template <typename _TString>
        void    Get(_TString& rstr, status_value_type& read_status) throw()
        {   
            STATIC_ASSERT_NOT_CLASS(_TString);

            if ( _TValidData::Valid(Value) == true) {
                rstr+=(_TDataReader::BuildChar(Value));
                read_status = _TValidData::ValidNumber<status_value_type>::Value;
            } else {
                ref = _TValidData::InvalidNumber<_TString>::Value;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value
            }           
        };


        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            if ( _TValidData::Valid(Value) == true) {
                rstr+=(_TDataReader::BuildChar(Value));
            } else {
                ref = _TValidData::InvalidNumber<_TString>::Value;
            }     

        };

    private:
        uint64_t    unValue;

    };


    //******************************************************************************
    //CLASS    SFld_Sz8
    /*!
    \brief     8 Bytes Signed Binary Representation

    \note      Defaults to Little Endian data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template < class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader = DataHelpers::LittleEndian
    >
    class SFld_Sz8: public Fld_Generic< sint64_t, /*sint64_t,*/ _TValidData,_TDataReader> 
    {   


    public:

        SFld_Sz8()    {STATIC_ASSERT( sizeof (SFld_Sz8)==8, SIZEOF_CDR_SFld_Sz8_IS_WRONG) }

    };

    //******************************************************************************
    //CLASS    UFld_ASCIIString
    /*!
    \brief     N bytes ASCII representation

    \note      Defaults to HexaDecimal data with No Validation      

    \author    claudio.albuquerque
    \date      03/29/2007 13:30:15
    */
    //******************************************************************************
    template<   size_t _TSize, 
                class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation
    >
    class Fld_ASCIIString 
    {
    public:      
        typedef TCHAR                                           db_value_type[_TSize+1];
        typedef char                                            value_type[_TSize];
        typedef typename _TValidData::status_value_type         status_value_type;

    public:      

        Fld_ASCIIString()    {} 

        template<class _TString>
        void operator >> (_TString& rstr)
        {
            Get(rstr);
        }

        template<class _TString>
        void    Get(_TString& rstr, uint32_t elems_to_read = _TSize) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            register uint32_t  unInvalidCount(0);

            for (register uint32_t unCount=0; unCount < _TSize && unCount < elems_to_read; unCount ++ )
            {
                if ( _TValidData::Valid(ASCIIString[unCount]) == true) {
                    rstr+= ASCIIString[unCount];
                } else {
                    unInvalidCount++;                    
                }     
            }

            if (unInvalidCount == _TSize) {
                //rstr = _TValidData::InvalidNumber<_TString>::Value;
            }

        };


        template <typename _TString>
        void    Get(_TString& rstr, status_value_type& read_status, uint32_t elems_to_read = _TSize) throw()
        {   

            STATIC_ASSERT_NOT_CLASS(_TString);

            register uint32_t unInvalidCount(0);

            for (register uint32_t unCount=0; unCount < _TSize && unCount < elems_to_read; unCount ++ )
            {
                if ( _TValidData::Valid(ASCIIString[unCount]) == true) {
                    rstr+=ASCIIString[unCount];
                } else {
                    unInvalidCount++;                    
                }     
            }

            if (unInvalidCount == _TSize) {
                //rstr = _TValidData::InvalidNumber<_TString>::Value;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value;
            } else {
                read_status = _TValidData::ValidNumber<status_value_type>::Value
            }
        };



    private:
        char    ASCIIString[_TSize];

    };



    




}}}; //End Namespace


#pragma pack (pop) 