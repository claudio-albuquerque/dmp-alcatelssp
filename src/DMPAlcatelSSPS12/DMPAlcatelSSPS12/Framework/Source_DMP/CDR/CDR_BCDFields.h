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
    CDR_BCDDataHelpers.h
    Source_Utils/Data/DataVeneers.h
*/



#include "CDR_BCDDataHelpers.h"
#include "Source_Utils/Data/DataVeneers.h"


#define     BCD_SIZE(X)                     ( (X)/2)



#pragma pack (push) 
#pragma pack (1)


namespace FrameworkDMP { namespace CDR { namespace BCD { 

//////////////////////////////////////////////////////////////////////////
//
// Simple Nibles BCD Representation
//
//////////////////////////////////////////////////////////////////////////
    #define BCDALIGN __declspec(align(1))


//******************************************************************************
//CLASS     Fld_Sz2
/*!
 \brief     2 Nibles BCD Representation
 
 \note      Defaults to Decimal data with No Validation      
 
 \author    claudio.albuquerque
 \date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN Fld_Sz2
    {
    public:
        typedef uint8_t        db_value_type;
        typedef uint8_t        value_type;

    public:
        Fld_Sz2()  {    STATIC_ASSERT(sizeof(Fld_Sz2) == BCD_SIZE(2), WRONG_SIZE);    }

        void operator >> (value_type& value)
        {
            Get(value);
        }

        void    Get(value_type& ref) throw()              
        {   
            if ( _TValidData::Valid(n0,n1) == true) {
                ref=_TDataReader::BuildNumber(n0,n1);
            } else {
                ref=_TValidData::InvalidNumber<db_value_type>::Value;
            }           
        };


        // Hopefully the compiler will optimize the switch and if way when in Release.
        template <size_t _TIndex> 
        uint8_t    Get_AT() throw()
        {
            value_type retVal;

            Get_AT<_TIndex>(retVal);

            return retVal;
        }

        template <size_t _TIndex> 
        void    Get_AT(value_type& ref) throw()
        {
            STATIC_ASSERT  ( _TIndex == 0 || _TIndex == 1 , Static_Index_Out_Of_Range);

            if (_TIndex != 0 && _TIndex != 1 ) {
                RUNTIME_ASSERT(FALSE);
            }

            switch(_TIndex)
            {
            case 0:
                if ( _TValidData::Valid(n0) == true) {
                    ref=_TDataReader::BuildNumber(n0);
                } else {
                    ref=_TValidData::InvalidNumber<db_value_type>::Value;
                }
            	break;
            case 1:
                if ( _TValidData::Valid(n1) == true) {
                    ref=_TDataReader::BuildNumber(n1);
                } else {
                    ref=_TValidData::InvalidNumber<db_value_type>::Value;
                }
                break;

            default:
                RUNTIME_ASSERT(FALSE);
                ref=_TValidData::InvalidNumber<db_value_type>::Value;
                break;
            }

        }

        void    Get(sint16_t& ref) throw()
        {   
            value_type bt;
            Get(bt);
            ref=bt;
        };

        void    Get(sint32_t& ref) throw()
        {   
            value_type bt;
            Get(bt);
            ref=bt;
        };

    
        template<class _TString>
        void    Get(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

            if ( _TValidData::Valid(n0,n1) == true) {
                 _TDataReader::BuildString(rstr,n0,n1);
                 return;
            }


            if ( _TValidData::Valid(n0) == true) {
                 rstr+=(_TDataReader::BuildChar(n0));
                 return;
            }

            if ( _TValidData::Valid(n1) == true) {
                 rstr+=(_TDataReader::BuildChar(n1));
                 return;
            }
      

        };


    private:
        uint8_t    n1  :4;
        uint8_t    n0  :4;

    };




//******************************************************************************
//CLASS    Fld_Sz2_Rd1
/*!
\brief     2 Nibles BCD Representation, Only the first field is Read

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN Fld_Sz2_Rd1
    {
        typedef uint8_t     db_value_type;
        typedef uint8_t     value_type;

    public:
        Fld_Sz2_Rd1()  {    STATIC_ASSERT(sizeof(Fld_Sz2_Rd1) == BCD_SIZE(2), WRONG_SIZE);    } 

        void    Get(value_type& ref) throw()
        {   
            if ( _TValidData::Valid(n0) == true) {
                ref=n0;
            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            }                  
        };

        void    Get(sint16_t& ref) throw()
        {   
            BYTE bt;
            Get(bt);
            ref=bt;
        };

        void    Get(sint32_t& ref) throw()
        {   
            BYTE bt;
            Get(bt);
            ref=bt;
        };

        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;
    };


//******************************************************************************
//CLASS    Fld_Sz4_Rd3
/*!
\brief     4 Nibles BCD Representation, Only the first 3 fields are Read

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN Fld_Sz4_Rd3
    {
    public:
        typedef sint16_t         db_value_type;
        typedef sint16_t         value_type;

    public:
        Fld_Sz4_Rd3()  {    STATIC_ASSERT(sizeof(Fld_Sz4_Rd3) == BCD_SIZE(4), WRONG_SIZE);    }


        void    Get(value_type& ref) throw()
        {               
            if ( _TValidData::Valid(n0,n1,n2) == true) {

                ref=_TDataReader::BuildNumber(n0,n1,n2);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            }    
        };

        template<class _TString>
        void    Get(_TString& rstr) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidData::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));

            if ( _TValidData::Valid(n0,n1,n2) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2);
            }

        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;
        BYTE    n3  :4;
        BYTE    n2  :4;

    };

//******************************************************************************
//CLASS    Fld_Sz4_RdMid2
/*!
\brief     4 Nibles BCD Representation, Only the two middle nibbles are Read

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN Fld_Sz4_RdMid2
    {
    public:

        Fld_Sz4_RdMid2()  {    STATIC_ASSERT(sizeof(Fld_Sz4_RdMid2) == BCD_SIZE(4), WRONG_SIZE);    }

        void    Get(uint8_t& ref) throw()
        {   
            if ( _TValidData::Valid(n1,n2) == true) {

                ref=_TDataReader::BuildNumber(n1,n2);

            } else {
                ref=_TValidData::InvalidNumberValue;
            }               
        };

        void    Get(sint16_t& ref) throw()
        {   
            if ( _TValidData::Valid(n1,n2) == true) {

                ref=_TDataReader::BuildNumber(n1,n2);

            } else {
                ref=_TValidData::InvalidNumberValue;
            } 
        };

        void    Get(sint32_t& ref) throw()
        {   
            if ( _TValidData::Valid(n1,n2) == true) {

                ref=_TDataReader::BuildNumber(n1,n2);

            } else {
                ref=_TValidData::InvalidNumberValue;
            }             
        };


        template<class _TString>
        void    Get(_TString& rstr) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n2));

            if ( _TValidData::Valid(n1,n2) == true) {
                _TDataReader::BuildChar(rstr,n1,n2);
            }

        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;
        BYTE    n3  :4;
        BYTE    n2  :4;

    };

//******************************************************************************
//CLASS    Fld_Sz4
/*!
\brief     4 Nibles BCD Representation, only the two middle nibbles are Read

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN Fld_Sz4
    {
    public:
        typedef sint32_t         db_value_type;
        typedef uint16_t         value_type;

    public:

        Fld_Sz4()  {    STATIC_ASSERT(sizeof(Fld_Sz4) == BCD_SIZE(4), WRONG_SIZE);    }

        void operator >> (value_type& value)
        {
            Get(value);
        }

        void operator >> (db_value_type& value)
        {
            Get(value);
        }


        void    Get(value_type& ref) throw()
        {   
            if ( _TValidData::Valid(n0,n1,n2,n3) == true) {

                ref=_TDataReader::BuildNumber(n0,n1,n2,n3);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            } 

        };

        void    Get(db_value_type& ref) throw()    
        {   
            if ( _TValidData::Valid(n0,n1,n2,n3) == true) {

                ref=_TDataReader::BuildNumber(n0,n1,n2,n3);

            } else {
                ref=_TValidData::InvalidNumber<db_value_type>::Value;
            } 
        };

        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidData::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidData::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));

            if ( _TValidData::Valid(n0,n1,n2,n3) == true) {
                _TDataReader::BuildString(rstr,n0,n1,n2,n3);
            }

        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;
        BYTE    n3  :4;
        BYTE    n2  :4;


    };


//******************************************************************************
//CLASS    Fld_Sz6
/*!
\brief     6 Nibles BCD Representation, Only the two middle nibbles are Read

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN Fld_Sz6
    {
    public:
        typedef sint32_t         db_value_type;
        typedef sint32_t         value_type;

    public:
        Fld_Sz6()  {    STATIC_ASSERT(sizeof(Fld_Sz6) == BCD_SIZE(6), WRONG_SIZE);    }


        void operator >> (value_type& value)
        {
            Get(value);
        }

        void    Get(value_type& ref) throw()
        {   
            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5) == true) {

                ref=_TDataReader::BuildNumber(n0,n1,n2,n3,n4,n5);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            } 

        };

        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidData::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidData::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidData::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
//             if (_TValidData::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));

            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2,n3,n4,n5);
            }

        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;
        BYTE    n3  :4;
        BYTE    n2  :4;
        BYTE    n5  :4;
        BYTE    n4  :4;
    };

//******************************************************************************
//CLASS    Fld_Sz6_Rd5
/*!
\brief     6 Nibles BCD Representation, Only the first five nibbles are Read

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN Fld_Sz6_Rd5
    {
    public:
        typedef sint32_t         db_value_type;
        typedef sint32_t         value_type;

        Fld_Sz6_Rd5()    {    STATIC_ASSERT(sizeof(Fld_Sz6_Rd5) == BCD_SIZE(6), WRONG_SIZE);    }

        void    Get(sint32_t& ref) throw()
        {   

            if ( _TValidData::Valid(n0,n1,n2,n3,n4) == true) {

                ref=_TDataReader::BuildNumber(n0,n1,n2,n3,n4);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            } 

        };

        template<class _TString>
        void    Get(_TString& rstr) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidData::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidData::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidData::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
            
            if ( _TValidData::Valid(n0,n1,n2,n3,n4) == true) {
                _TDataReader::BuildString(rstr,n0,n1,n2,n3,n4);
            }

        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;
        BYTE    n3  :4;
        BYTE    n2  :4;
        BYTE    n5  :4;
        BYTE    n4  :4;


    };

//******************************************************************************
//CLASS    Fld_Sz6_RdMid2
/*!
\brief     6 Nibles BCD Representation, Only the two middle nibbles are Read

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN Fld_Sz6_RdMid2
    {
    public:

        Fld_Sz6_RdMid2()    {    STATIC_ASSERT(sizeof(Fld_Sz6_RdMid2) == BCD_SIZE(6), WRONG_SIZE);    }


        void    Get(uint8_t& ref) throw()
        {   

            if ( _TValidData::Valid(n3,n4) == true) {

                ref=_TDataReader::BuildNumber(n3,n4);

            } else {
                ref=_TValidData::InvalidNumberValue;
            } 

        };

        void    Get(sint16_t& ref) throw()        
        {   
            BYTE bt;
            Get(bt);
            ref=bt;
        };
        
        void    Get(sint32_t& ref) throw()     
        {   
            BYTE bt;
            Get(bt);
            ref=bt;
        };

        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n3));
            if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n4));
            
            if ( _TValidData::Valid(n3,n4) == true) {
                _TDataReader::BuildChar(rstr,n3,n4);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;
        BYTE    n3  :4;
        BYTE    n2  :4;
        BYTE    n5  :4;
        BYTE    n4  :4;
    };



//******************************************************************************
//CLASS    Fld_Sz8_Rd7
/*!
\brief     8 Nibles BCD Representation, Only the first seven nibbles are Read

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN  Fld_Sz8_Rd7
    {
    public:
        Fld_Sz8_Rd7()    {    STATIC_ASSERT(sizeof(Fld_Sz8_Rd7) == BCD_SIZE(8), WRONG_SIZE);    }

        void    Get(sint32_t& ref) throw()
        {   
            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6) == true) {

                ref=_TDataReader::BuildNumber(n0,n1,n2,n3,n4,n5,n6);

            } else {
                ref=_TValidData::InvalidNumberValue;
            } 
            
        };

        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidData::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidData::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidData::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
//             if (_TValidData::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));
//             if (_TValidData::Valid(n6)==true) rstr+=(_TDataReader::BuildChar(n6));

            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2,n3,n4,n5,n6);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;

        BYTE    n5  :4;
        BYTE    n4  :4;

        BYTE    n7  :4;
        BYTE    n6  :4;

    };       



//******************************************************************************
//CLASS    Fld_Sz8
/*!
\brief     8 Nibles BCD Representation

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN  Fld_Sz8
    {
    public:
        typedef sint64_t         db_value_type;
        typedef uint32_t         value_type;

    public:
        Fld_Sz8()    {    STATIC_ASSERT(sizeof(Fld_Sz8) == BCD_SIZE(8), WRONG_SIZE);    }

        void    Get(value_type& ref ) throw()
        {   
            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6,n7) == true) {

                ref=_TDataReader::BuildNumber(n0,n1,n2,n3,n4,n5,n6,n7);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            } 

        };

        template <class _TTransformData>
        void    Get(value_type& ref, _TTransformData functor ) throw()
        {   
            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6,n7) == true) {

                //Functor should NOT change the original memory
                BYTE btN0=functor(n0);
                BYTE btN1=functor(n1);
                BYTE btN2=functor(n2);
                BYTE btN3=functor(n3);
                BYTE btN4=functor(n4);
                BYTE btN5=functor(n5);
                BYTE btN6=functor(n6);
                BYTE btN7=functor(n7);

                ref=_TDataReader::BuildNumber(btN0,btN1,btN2,btN3,btN4,btN5,btN6,btN7);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            } 
            
        };

        void    Get(db_value_type& ref) throw()
        {               
            Get((value_type&)ref);
        };

        template <class _TTransformData>
        void    Get(db_value_type& ref, _TTransformData functor) throw()
        {               
            Get((value_type&)ref,functor);
        };

        template<typename _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidData::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidData::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidData::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
//             if (_TValidData::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));
//             if (_TValidData::Valid(n6)==true) rstr+=(_TDataReader::BuildChar(n6));
//             if (_TValidData::Valid(n7)==true) rstr+=(_TDataReader::BuildChar(n7));

            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6,n7) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2,n3,n4,n5,n6,n7);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;

        BYTE    n5  :4;
        BYTE    n4  :4;

        BYTE    n7  :4;
        BYTE    n6  :4;


    };



//******************************************************************************
//CLASS    Fld_Sz12
/*!
\brief     12 Nibles BCD Representation

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template <  class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Dec >
    class BCDALIGN  Fld_Sz12
    {
    public:
        typedef sint64_t         db_value_type;
        typedef sint64_t         value_type;

    public:
        Fld_Sz12()    {    STATIC_ASSERT(sizeof(Fld_Sz12) == BCD_SIZE(12), WRONG_SIZE);    }

        void    Get(sint64_t& ref) throw()
        {   
            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6,n7,n8,n9,n10,n11) == true) {

                ref=_TDataReader::BuildNumber(n0,n1,n2,n3,n4,n5,n6,n7,n8,n9,n10,n11);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            }             
        };

        template <class _TTransformData>
        void    Get(sint64_t& ref, _TTransformData functor ) throw()
        {   
            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6,n7,n8,n9,n10,n11) == true) {

                //Functor should NOT change the original memory
                BYTE btN0=functor(n0);
                BYTE btN1=functor(n1);
                BYTE btN2=functor(n2);
                BYTE btN3=functor(n3);
                BYTE btN4=functor(n4);
                BYTE btN5=functor(n5);
                BYTE btN6=functor(n6);
                BYTE btN7=functor(n7);
                BYTE btN8=functor(n8);
                BYTE btN9=functor(n9);
                BYTE btN10=functor(n10);
                BYTE btN11=functor(n11);

                ref=_TDataReader::BuildNumber(btN0,btN1,btN2,btN3,btN4,btN5,btN6,btN7,btN8,btN9,btN10,btN11);

            } else {
                ref=_TValidData::InvalidNumber<value_type>::Value;
            }    
            
        }

        template<class _TString>
        void    Get(_TString& rstr)  throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidData::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidData::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidData::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidData::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidData::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
//             if (_TValidData::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));
//             if (_TValidData::Valid(n6)==true) rstr+=(_TDataReader::BuildChar(n6));
//             if (_TValidData::Valid(n7)==true) rstr+=(_TDataReader::BuildChar(n7));
//             if (_TValidData::Valid(n8)==true) rstr+=(_TDataReader::BuildChar(n8));
//             if (_TValidData::Valid(n9)==true) rstr+=(_TDataReader::BuildChar(n9));
//             if (_TValidData::Valid(n10)==true) rstr+=(_TDataReader::BuildChar(n10));
//             if (_TValidData::Valid(n11)==true) rstr+=(_TDataReader::BuildChar(n11));

            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6,n7,n8,n9,n10,n11) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2,n3,n4,n5,n6,n7,n8,n9,n10,n11);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;

        BYTE    n5  :4;
        BYTE    n4  :4;

        BYTE    n7  :4;
        BYTE    n6  :4;

        BYTE    n9  :4;
        BYTE    n8  :4;

        BYTE    n11 :4;
        BYTE    n10 :4;

    };


//******************************************************************************
//CLASS    Fld_String
/*!
\brief     N Nibles BCD Representation

\note      Defaults to HexaDecimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template<   INT _TBCDSize, 
                class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Hex >
    class BCDALIGN  Fld_String 
    {
    public:      
        typedef TCHAR                           db_value_type[_TBCDSize + 1];
        typedef char                            value_type[BCD_SIZE(_TBCDSize)];
        
        typedef typename _TValidData::status_value_type  status_value_type;

    public:      

        Fld_String()    {    STATIC_ASSERT(sizeof(Fld_String) == BCD_SIZE(_TBCDSize), WRONG_SIZE);    } 


        template<class _TString>
        void operator >> (_TString& rstr)
        {
            Get(rstr);
        }

        template<class _TData, size_t _TSize>
        void    Get( _TData (&arData)[_TSize], uint32_t elems_to_read = _TBCDSize ) throw()
        {
            DataVenners::TStringArray<_TData> strData(arData);
            Get (strData, elems_to_read);
        }

        template<class _TString>
        void    Get(_TString& rstr, uint32_t elems_to_read = _TBCDSize ) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            if (elems_to_read > _TBCDSize) {
                RUNTIME_ASSERT(FALSE);
            }

            using FrameworkUtils::DataVenners::TStringArray;

            register uint32_t unCount=0;
            for (; unCount < BCD_SIZE(_TBCDSize)  && unCount < BCD_SIZE(elems_to_read); ++unCount)
            {  
                BCDString[unCount].Get(rstr);
            }

            if ( 1 == (elems_to_read % 2) ) {
                TCHAR tchTmp[3];
                TStringArray<TCHAR> strTmp(tchTmp);
                
                BCDString[unCount].Get(strTmp);
                rstr+=tchTmp[0];
            }

        };

        template <typename _TString>
        void    Get(_TString& rstr, status_value_type& read_status) throw()
        {   

            STATIC_ASSERT_NOT_CLASS(_TString);

            register uint32_t unInvalidCount(0);
            for (register uint32_t unCount=0; unCount < BCD_SIZE(_TBCDSize); unCount++)
            {  
                BCDString[unCount].Get(rstr,read_status);

                if (read_status == _TValidData::InvalidNumber<status_value_type>::Value) {
                    unInvalidCount++;
                }
            }

            if (unInvalidCount == BCD_SIZE(_TBCDSize)) {
                //TODO: rstr = _TValidData::InvalidNumber<_TString>::Value;
                read_status = _TValidData::InvalidNumber<status_value_type>::Value;
            } else {
                read_status = _TValidData::ValidNumber<status_value_type>::Value
            }
        };
        

    private:
        Fld_Sz2<_TValidData,_TDataReader>    BCDString[BCD_SIZE(_TBCDSize)];

    };



//******************************************************************************
//CLASS    Fld_String_Rd1
/*!
\brief     N Nibles BCD Representation, Only the first N-1 are Read

\note      Defaults to HexaDecimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 13:30:15
*/
//******************************************************************************
    template<   INT nBCDSize, 
                class _TValidData  = FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader = DataHelpers::Hex>
    class BCDALIGN  Fld_String_Rd_1
    {
    public:
        Fld_String_Rd_1()    {    STATIC_ASSERT(sizeof(Fld_String_Rd_1) == BCD_SIZE(nBCDSize), WRONG_SIZE);    }
        

        template<class _TString>
        void    Get(_TString& rstr) throw()
        {
            STATIC_ASSERT_NOT_CLASS(_TString);

            for (register int n=0; n<(nBCDSize/2)-1; n++)
            {  
                BCDString[n].Get(rstr);
            }
            BCDStringEnd.Get(rstr);

        };

    private:
        Fld_Sz2    <_TValidData,_TDataReader>      BCDString[(nBCDSize/2)-1];
        Fld_Sz2_Rd1<_TValidData,_TDataReader>      BCDStringEnd;
    };


    
    



//////////////////////////////////////////////////////////////////////////
//
// Complex Nibles BCD Representation
//
//////////////////////////////////////////////////////////////////////////




//******************************************************************************
//CLASS     Grp_Sz5Sz3
/*!
 \brief     Group 5 Nibles with 3 Nibles BCD Representation 
 
 \note      Defaults to Decimal data with No Validation
 
 \author    claudio.albuquerque
 \date      03/29/2007 15:56:58
*/
//******************************************************************************
    template<   class _TValidDataFirst  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataSecond =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader      =   DataHelpers::Dec>
    class BCDALIGN  Grp_Sz5Sz3
    {
    public:
        Grp_Sz5Sz3()    {    STATIC_ASSERT(sizeof(Grp_Sz5Sz3) == BCD_SIZE(8), WRONG_SIZE);    }

        void    Get_First(sint32_t& ref) throw()
        {   
            if ( (_TValidDataFirst::Valid(n0) | _TValidDataFirst::Valid(n1) | _TValidDataFirst::Valid(n2) | 
                _TValidDataFirst::Valid(n3) |_TValidDataFirst::Valid(n4) ) ==true) 
            {
                ref=_TDataReader::BuildNumber(n0,n1,n2,n3,n4);
            } else {
                ref=0;
            }


        };

        template<class _TString>
        void    Get_First(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataFirst::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidDataFirst::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidDataFirst::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidDataFirst::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidDataFirst::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));

            if ( _TValidData::Valid(n0,n1,n2,n3,n4) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2,n3,n4);
            }
        };

        //////////////////////////////////////////////////////////////////////////
        void    Get_Second(sint16_t& ref) throw()
        {         
            if ( (_TValidDataFirst::Valid(n5) | _TValidDataFirst::Valid(n6) | _TValidDataFirst::Valid(n7) ) ==true) 
            {
                ref=_TDataReader::BuildNumber(n5,n6,n7);
            } else {
                ref=0;
            }
        };

        void    Get_Second(sint32_t& ref) throw()
        {               
            if ( (_TValidDataFirst::Valid(n5) | _TValidDataFirst::Valid(n6) | _TValidDataFirst::Valid(n7) ) ==true) 
            {
                ref=_TDataReader::BuildNumber(n5,n6,n7);
            } else {
                ref=0;
            }
        };

        template<class _TString>
        void    Get_Second(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataSecond::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));
//             if (_TValidDataSecond::Valid(n6)==true) rstr+=(_TDataReader::BuildChar(n6));
//             if (_TValidDataSecond::Valid(n7)==true) rstr+=(_TDataReader::BuildChar(n7));

            if ( _TValidData::Valid(n5,n6,n7) == true) {
                _TDataReader::BuildChar(rstr,n5,n6,n7);
            }
        };

    public:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;

        BYTE    n5  :4;
        BYTE    n4  :4;

        BYTE    n7  :4;
        BYTE    n6  :4;
    };


//******************************************************************************
//CLASS    Grp_Sz1Sz2Sz1
/*!
\brief     Group 1 Nible plus 2 Nibles plus 1 Nible BCD Representation  

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 15:56:58
*/
//******************************************************************************
    template<   class _TValidDataFirst  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataSecond =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataThird  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader     =   DataHelpers::Dec>
    class BCDALIGN  Grp_Sz1Sz2Sz1
    {
    public:
        Grp_Sz1Sz2Sz1()    {    STATIC_ASSERT(sizeof(Grp_Sz1Sz2Sz1) == BCD_SIZE(4), WRONG_SIZE);    }


        //////////////////////////////////////////////////////////////////////////
        void    Get_First(uint8_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n0);
        };

        void    Get_First(sint16_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n0);
        };

        template<class _TString>
        void    Get_First(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

            //if (_TValidDataFirst::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
            if ( _TValidData::Valid(n0) == true) {
                _TDataReader::BuildChar(rstr,n0);
            }
        };

        //////////////////////////////////////////////////////////////////////////
        
        void    Get_Second(uint8_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n1,n2);
        };

        void    Get_Second(sint16_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n1,n2);
        };

        template<class _TString>
        void    Get_Second(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataSecond::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidDataSecond::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
            
            if ( _TValidData::Valid(n1,n2) == true) {
                _TDataReader::BuildChar(rstr,n1,n2);
            }
        };

        //////////////////////////////////////////////////////////////////////////
        
        void    Get_Third(uint8_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n3);
        };

        void    Get_Third(sint16_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n3);
        };

        template<class _TString>
        void    Get_Third(_TString& rstr)  throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//            if (_TValidDataThird::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
            
            if ( _TValidData::Valid(n3) == true) {
                _TDataReader::BuildChar(rstr,n3);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;
    };



//******************************************************************************
//CLASS    Grp_Sz1Sz2Sz1
/*!
\brief     Group 7 Nibles plus 1 Nible BCD Representation    

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 15:56:58
*/
//******************************************************************************
    template<  class _TValidDataFirst  =   FrameworkDMP::CDR::Policy::NoValidation,
               class _TValidDataSecond =   FrameworkDMP::CDR::Policy::NoValidation,
               class _TDataReader      =   DataHelpers::Dec>
    class BCDALIGN  Grp_Sz7Sz1
    {
    public:
        Grp_Sz7Sz1()    {    STATIC_ASSERT(sizeof(Grp_Sz7Sz1) == BCD_SIZE(8), WRONG_SIZE);    }

        //////////////////////////////////////////////////////////////////////////
        void    Get_First(sint32_t& ref) throw()
        {             

            if ((_TValidDataFirst::Valid(n0) | _TValidDataFirst::Valid(n1) | _TValidDataFirst::Valid(n2) | _TValidDataFirst::Valid(n3) |
                _TValidDataFirst::Valid(n4) | _TValidDataFirst::Valid(n5) | _TValidDataFirst::Valid(n6))==true)
            {
                ref=_TDataReader::BuildNumber(n0,n1,n2,n3,n4,n5,n6);
            } else {
                ref=0;
            }
            
        };


        template<class _TString>
        void    Get_First(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataFirst::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidDataFirst::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidDataFirst::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidDataFirst::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidDataFirst::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
//             if (_TValidDataFirst::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));
//             if (_TValidDataFirst::Valid(n6)==true) rstr+=(_TDataReader::BuildChar(n6));

            if ( _TValidData::Valid(n0,n1,n2,n3,n4,n5,n6) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2,n3,n4,n5,n6);
            }
        };

        //////////////////////////////////////////////////////////////////////////
        void    Get_Second(uint8_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n7);
        };

        void    Get_Second(sint16_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n7);
        };

        template<class _TString>
        void    Get_Second(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//            if (_TValidDataSecond::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n7));
            
            if ( _TValidData::Valid(n7) == true) {
                _TDataReader::BuildChar(rstr,n7);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;

        BYTE    n5  :4;
        BYTE    n4  :4;

        BYTE    n7  :4;
        BYTE    n6  :4;

    };


//******************************************************************************
//CLASS    Grp_Sz3Sz1
/*!
\brief     Group 3 Nibles plus 1 Nible BCD Representation      

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 15:56:58
*/
//******************************************************************************
    template <  class _TValidDataFirst  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataSecond =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader      =   DataHelpers::Dec>
    class BCDALIGN  Grp_Sz3Sz1
    {
    public:
        Grp_Sz3Sz1()    {    STATIC_ASSERT(sizeof(Grp_Sz3Sz1) == BCD_SIZE(4), WRONG_SIZE);    }
        

        //////////////////////////////////////////////////////////////////////////
        void    Get_First(sint16_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n0,n1,n2);
        };

        template<class _TString>
        void    Get_First(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataFirst::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidDataFirst::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidDataFirst::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));

            if ( _TValidData::Valid(n0,n1,n2) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2);
            }
        };

        //////////////////////////////////////////////////////////////////////////
        void    Get_Second(uint8_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n3);
        };

        void    Get_Second(sint16_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n3);
        };

        template<class _TString>
        void    Get_Second(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//            if (_TValidDataSecond::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
            if ( _TValidData::Valid(n3) == true) {
                _TDataReader::BuildChar(rstr,n3);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;
    };



//******************************************************************************
//CLASS    Grp_Sz3Sz3
/*!
\brief     Group 1 Nible plus 2 Nibles plus 1 Nible BCD Representation     

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 15:56:58
*/
//******************************************************************************
    template<   class _TValidDataFirst  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataSecond =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader      =   DataHelpers::Dec>
    class BCDALIGN  Grp_Sz3Sz3
    {
    public:
        Grp_Sz3Sz3()    {    STATIC_ASSERT(sizeof(Grp_Sz3Sz3) == BCD_SIZE(6), WRONG_SIZE);    }


        //////////////////////////////////////////////////////////////////////////
        void    Get_First(sint16_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n0,n1,n2);
        };

        template<class _TString>
        void    Get_First(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataFirst::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidDataFirst::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidDataFirst::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));

            if ( _TValidData::Valid(n0,n1,n2) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2);
            }
        };

        //////////////////////////////////////////////////////////////////////////

        void    Get_Second(sint16_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n3,n4,n5);
        };

        template<class _TString>
        void    Get_Second(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataSecond::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidDataSecond::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
//             if (_TValidDataSecond::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));

            if ( _TValidData::Valid(n3,n4,n5) == true) {
                _TDataReader::BuildChar(rstr,n3,n4,n5);
            }

        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;

        BYTE    n5  :4;
        BYTE    n4  :4;

    };


    

//******************************************************************************
//CLASS    Grp_Sz3Sz4Sz1
/*!
\brief     Group 3 Nibles plus 4 Nibles plus 1 Nible BCD Representation

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 15:56:58
*/
//******************************************************************************
    template<   class _TValidDataFirst  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataSecond =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataThird  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader      =   DataHelpers::Dec>
    class BCDALIGN  Grp_Sz3Sz4Sz1
    {

    public:
        Grp_Sz3Sz4Sz1()    {    STATIC_ASSERT(sizeof(Grp_Sz3Sz4Sz1) == BCD_SIZE(8), WRONG_SIZE);    }


        //////////////////////////////////////////////////////////////////////////
        void    Get_First(sint16_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n0,n1,n2);
        };

        template<class _TString>
        void    Get_First(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataFirst::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidDataFirst::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidDataFirst::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));

            if ( _TValidData::Valid(n0,n1,n2) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2);
            }
        };

        //////////////////////////////////////////////////////////////////////////
        void    Get_Second(USHORT& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n3,n4,n5,n6);
        };

        void    Get_Second(sint32_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n3,n4,n5,n6);
        };

        template<class _TString>
        void    Get_Second(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataSecond::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));
//             if (_TValidDataSecond::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
//             if (_TValidDataSecond::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));
//             if (_TValidDataSecond::Valid(n6)==true) rstr+=(_TDataReader::BuildChar(n6));

            if ( _TValidData::Valid(n3,n4,n5,n6) == true) {
                _TDataReader::BuildChar(rstr,n3,n4,n5,n6);
            }
        };
        //////////////////////////////////////////////////////////////////////////
        void    Get_Third(uint8_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n7);
        };

        void    Get_Third(sint16_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n7);
        };

        template<class _TString>
        void    Get_Third(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//            if (_TValidDataThird::Valid(n7)==true) rstr+=(_TDataReader::BuildChar(n7));

            if ( _TValidData::Valid(n7) == true) {
                _TDataReader::BuildChar(rstr,n7);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;

        BYTE    n5  :4;
        BYTE    n4  :4;

        BYTE    n6  :4;
        BYTE    n7  :4;

    };



//******************************************************************************
//CLASS    Grp_Sz4Sz3Sz1
/*!
\brief     Group 3 Nibles plus 4 Nibles plus 1 Nible BCD Representation   

\note      Defaults to Decimal data with No Validation      

\author    claudio.albuquerque
\date      03/29/2007 15:56:58
*/
//******************************************************************************
    template <  class _TValidDataFirst  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataSecond =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TValidDataThird  =   FrameworkDMP::CDR::Policy::NoValidation,
                class _TDataReader      =   DataHelpers::Dec>
    class BCDALIGN  Grp_Sz4Sz3Sz1
    {
    public:

        Grp_Sz4Sz3Sz1()    {    STATIC_ASSERT(sizeof(Grp_Sz4Sz3Sz1) == BCD_SIZE(8), WRONG_SIZE);    }

        //////////////////////////////////////////////////////////////////////////
        void    Get_First(sint32_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n0,n1,n2,n4);
        };

        template<class _TString>
        void    Get_First(_TString& rstr)  throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataFirst::Valid(n0)==true) rstr+=(_TDataReader::BuildChar(n0));
//             if (_TValidDataFirst::Valid(n1)==true) rstr+=(_TDataReader::BuildChar(n1));
//             if (_TValidDataFirst::Valid(n2)==true) rstr+=(_TDataReader::BuildChar(n2));
//             if (_TValidDataFirst::Valid(n3)==true) rstr+=(_TDataReader::BuildChar(n3));

            if ( _TValidData::Valid(n0,n1,n2,n3) == true) {
                _TDataReader::BuildChar(rstr,n0,n1,n2,n3);
            }
        };

        //////////////////////////////////////////////////////////////////////////
        void    Get_Second(sint16_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n4,n5,n6);
        };

        void    Get_Second(sint32_t& ref) throw()
        {   
            ref=_TDataReader::BuildNumber(n4,n5,n6);
        };

        template<class _TString>
        void    Get_Second(_TString& rstr) throw()  
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//             if (_TValidDataSecond::Valid(n4)==true) rstr+=(_TDataReader::BuildChar(n4));
//             if (_TValidDataSecond::Valid(n5)==true) rstr+=(_TDataReader::BuildChar(n5));
//             if (_TValidDataSecond::Valid(n6)==true) rstr+=(_TDataReader::BuildChar(n6));
            
            if ( _TValidData::Valid(n4,n5,n6) == true) {
                _TDataReader::BuildChar(rstr,n4,n5,n6);
            }

        };
        
        //////////////////////////////////////////////////////////////////////////
        void    Get_Third(uint8_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n7);
        };

        void    Get_Third(sint16_t& ref) throw()
        {                   
            ref=_TDataReader::BuildNumber(n7);
        };

        template<class _TString>
        void    Get_Third(_TString& rstr) throw()
        {            
            STATIC_ASSERT_NOT_CLASS(_TString);

//            if (_TValidDataThird::Valid(n7)==true) rstr+=(_TDataReader::BuildChar(n7));

            if ( _TValidData::Valid(n7) == true) {
                _TDataReader::BuildChar(rstr,n7);
            }
        };

    private:
        BYTE    n1  :4;
        BYTE    n0  :4;

        BYTE    n3  :4;
        BYTE    n2  :4;

        BYTE    n5  :4;
        BYTE    n4  :4;

        BYTE    n6  :4;
        BYTE    n7  :4;
    };

}}}; //End Namespace


#pragma pack (pop) 