//******************************************************************************
// SRC-MODULE  : Framework - Singleton's
// MODULE-VERS : V1.0.0
//
// Copyright (c) To-Be
//
// AUTHOR      : claudio.albuquerque
//
// PURPOSE     : Aglomerate Frameworks DMP Singleton Objects
//
// CREATED ON  : 03/30/2007 12:57:58
//******************************************************************************

//! Note: 
//      - The #defines are explained in FrameworkDMPConfig.h
//      - "FrameworkPatterns::TRegistryConfigurator<szRegKey>  RegistryConfig;" Must be defined
//

#ifndef FRAMEWORK_REGISTRY_CONFIGURATOR   
    #error "FRAMEWORK_REGISTRY_CONFIGURATOR must be defined with Registry Configuration Variable. Ex: #define FRAMEWORK_REGISTRY_CONFIGURATOR _T("Registry Key String")"
#endif

#define NUMBER_BUFFER_SIZE                  64
#define INTERNATIONAL_START_VALUES          _T("00")



/*! Direct Dependencies:
    stlsoft/string/static_string.hpp
    Source/DataVeneers.h
*/

#include <stlsoft/string/static_string.hpp>

#include "Source_Utils/Data/DataVeneers.h"


#include "CacheSingletons.hpp.tmh"

namespace FrameworkSingleton { namespace DMPConfig {

#if defined(FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN)
    typedef Singleton::StaticImp< ::FrameworkDMP::Config::NumberingPlanRegConfigShim <FrameworkRegistryConfig> >		NumberingPlanConfig;
#endif

}};

namespace FrameworkSingleton { namespace DMPCache {

    using namespace FrameworkDMP::Cache;
    using namespace FrameworkDMP::DB;



//******************************************************************************
/*!  FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN

 \brief     Define PhoneNumberDecoder singleton.
            Provide Helper function TransformMIN() that makes use of singletons defined.
 
 \note      
 
 \author    claudio.albuquerque
 \date      08/14/2007 11:16:40
*/
//******************************************************************************

#ifdef FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN
    typedef Singleton::StaticImp<
        NumberDecoderCacheImpl <CNumberingPlanData,
        CSP_Get_PlanoDeNumeracao,  
        CacheRegConfigNumberingPlanShim< FrameworkRegistryConfig >>>                   NumberingPlanDecoder;


    inline bool TransformMIN(  IN OUT stringT& str_number, OUT stringT& str_phone_cc, OUT stringT& str_phone_ndc, stringT& str_phone_origdest)
    {
		// Due to performance issues and safety issues (changing values when decoding in flight) lets initalize this only once
		static stringT_stack<>::type  strCountryCode  = DMPConfig::NumberingPlanConfig::GetInstance()->get_CountryCode().c_str();
		static uint32_t unSwitchMINSize = DMPConfig::NumberingPlanConfig::GetInstance()->get_SwitchMINSize();

        FrameworkDMP::Cache::CNumberingPlanData  cPlanInfo;

        if (str_number.length()==0) return false; 

		if (str_number.length() == unSwitchMINSize && str_number.compare(0, _countof(INTERNATIONAL_START_VALUES), INTERNATIONAL_START_VALUES) != 0) 
        {
            if ( 0 == str_number.compare(0,strCountryCode.length(), strCountryCode.c_str()) ) 
		{

            if (FrameworkSingleton::DMPCache::NumberingPlanDecoder::GetInstance()->Find(str_number,cPlanInfo)==true) {

                str_phone_cc = cPlanInfo.m_strCC.c_str();
                str_phone_ndc = cPlanInfo.m_strNDC.c_str();
                str_phone_origdest = cPlanInfo.m_strOrigDest.c_str();

                stringT_stack<>::type cOldNumber( str_number.c_str() );

                str_number = cPlanInfo.m_strCodNormalizado.c_str();
                str_number.append(&cOldNumber[cPlanInfo.m_unMatchSize]);

                return true;

            } 
        
			DoTraceMessage(LogError,"MIN foi considerado mas nao foi encontrado na cache: %!WSTR!",str_number.c_str() );

		} else {
			    DoTraceMessage(LogError,"Numero com o tamanho de um MIN, mas nao foi considerador devido a nao iniciar pelo country code %!WSTR!",str_number.c_str() );
		}       
        }

        
        return false;        
    }
    
    template <size_t _TNumSize, size_t _TCCSize, size_t _TNDCSize, size_t _TOrigDestSize>
    inline bool TransformMIN(  IN OUT TCHAR (&sz_number)[_TNumSize],
                        OUT TCHAR (&sz_phone_cc)[_TCCSize], 
                        OUT TCHAR (&sz_phone_ndc)[_TNDCSize], 
                        OUT TCHAR (&sz_phone_origdest)[_TOrigDestSize])
    {
        using FrameworkUtils::DataVenners::TStringArray;

		// Due to performance issues and safety issues (changing values when decoding in flight) lets initalize this only once
		static stringT_stack<>::type  strCountryCode  = DMPConfig::NumberingPlanConfig::GetInstance()->get_CountryCode().c_str();
		static uint32_t unSwitchMINSize = DMPConfig::NumberingPlanConfig::GetInstance()->get_SwitchMINSize();

        FrameworkDMP::Cache::CNumberingPlanData  cPlanInfo;

        TStringArray<TCHAR,true> szNumber(sz_number);

        if (szNumber.length()==0) return false;


		if (unSwitchMINSize == szNumber.length() && false == szNumber.StartsWith(INTERNATIONAL_START_VALUES) ) 
		{
            if ( true  == szNumber.StartsWith(strCountryCode.c_str()) ) {

                if (FrameworkSingleton::DMPCache::NumberingPlanDecoder::GetInstance()->Find(szNumber,cPlanInfo)==true) {

                    //Since szNumber is on append mode, attach a new one.
                    TStringArray<TCHAR> szChangeNumber(sz_number);

                    TStringArray<TCHAR> szNumberCC(sz_phone_cc);
                    szNumberCC=cPlanInfo.m_strCC.c_str();

                    TStringArray<TCHAR> szNumberNDC(sz_phone_ndc);
                    szNumberNDC=cPlanInfo.m_strNDC.c_str();

                    TStringArray<TCHAR> szNumberOrigDest(sz_phone_origdest);
                    szNumberOrigDest=cPlanInfo.m_strOrigDest.c_str();

                    stringT_stack<>::type cOldNumber( szNumber.c_str() );

                    szChangeNumber=cPlanInfo.m_strCodNormalizado.c_str();
                    szChangeNumber.append(&cOldNumber[cPlanInfo.m_unMatchSize]);

                    return true;
                }

                DoTraceMessage(LogError,"MIN foi considerado mas nao foi encontrado na cache: %!WSTR!",szNumber.c_str() );
            } else {
			    DoTraceMessage(LogError,"Numero com o tamanho de um MIN, mas nao foi considerador devido a nao iniciar pelo country code %!WSTR!",szNumber.c_str() );
            }
        } 


        return false;
        
    }
    
#endif
//******************************************************************************
/*!  FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER
 
 \brief     Define NumberingPlanDecoder singleton.
            Provide Helper function ClassifyNumberInOrigDest() that makes use of singletons defined. 
 \note      
 
 \author    claudio.albuquerque
 \date      08/14/2007 11:16:40
*/
//******************************************************************************
#ifdef FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER
    typedef Singleton::StaticImp<
        NumberDecoderCacheImpl <CPhoneNumberData,  
        CSP_Get_PhoneCache, 
        CacheRegConfigPhoneNumberShim< FrameworkRegistryConfig >>>                     PhoneNumberDecoder;
#endif

#if defined(FRAMEWORKDMP_SINGLETON_CACHE_NUMBERINGPLAN) && defined(FRAMEWORKDMP_SINGLETON_CACHE_PHONENUMBER)


    // Helper Functions
    inline void ClassifyNumberInOrigDest(  IN const stringT& str_number, OUT stringT& str_phone_cc, OUT stringT& str_phone_ndc, stringT& str_phone_origdest)
    {
        using FrameworkUtils::DataVenners::TStringArray;
        using FrameworkUtils::Policies::Functor::NoOperation;

        // Due to performance issues and safety issues (changing values when decoding in flight) lets initalize this only once
		static uint32_t unLocalNumberSize = DMPConfig::NumberingPlanConfig::GetInstance()->get_NumberingSize();

        if (str_number.length() == 0) return;

        if (str_number.length() > unLocalNumberSize && 
			str_number.compare(0, _countof(INTERNATIONAL_START_VALUES), INTERNATIONAL_START_VALUES) != 0) 
        {
            stringT_stack<>::type strInternationalNumber( INTERNATIONAL_START_VALUES );

            strInternationalNumber+= str_number.c_str();
            
            FrameworkDMP::Cache::CPhoneNumberData    cNumberInfo;

            FrameworkSingleton::DMPCache::PhoneNumberDecoder::GetInstance()->Find(strInternationalNumber,cNumberInfo );

            str_phone_cc = cNumberInfo.m_strCC.c_str();

            str_phone_ndc = cNumberInfo.m_strNDC.c_str();

            str_phone_origdest = cNumberInfo.m_strOrigDest.c_str();       

        } else {

            FrameworkDMP::Cache::CPhoneNumberData    cNumberInfo;

            FrameworkSingleton::DMPCache::PhoneNumberDecoder::GetInstance()->Find(str_number,cNumberInfo );
            
            str_phone_cc = cNumberInfo.m_strCC.c_str();
            
            str_phone_ndc = cNumberInfo.m_strNDC.c_str();
            
            str_phone_origdest = cNumberInfo.m_strOrigDest.c_str();                    

        }
    }
    

    
    template <size_t _TNumSize, size_t _TCCSize, size_t _TNDCSize, size_t _TOrigDestSize>
    inline void ClassifyNumberInOrigDest(  IN TCHAR (&sz_number)[_TNumSize],
                              OUT TCHAR (&sz_phone_cc)[_TCCSize], 
                              OUT TCHAR (&sz_phone_ndc)[_TNDCSize], 
                              OUT TCHAR (&sz_phone_origdest)[_TOrigDestSize])
    {
        using FrameworkUtils::DataVenners::TArray;
        using FrameworkUtils::DataVenners::TStringArray;
        using FrameworkUtils::Policies::Functor::NoOperation;


        TStringArray<TCHAR,true> szNumber(sz_number);
        FrameworkDMP::Cache::CPhoneNumberData    cNumberInfo;

        FrameworkSingleton::DMPCache::PhoneNumberDecoder::GetInstance()->Find(szNumber,cNumberInfo );

        TStringArray<TCHAR> szNumberCC(sz_phone_cc);
        szNumberCC=cNumberInfo.m_strCC;

        TStringArray<TCHAR> szNumberNDC(sz_phone_ndc);
        szNumberNDC=cNumberInfo.m_strNDC;

        TStringArray<TCHAR> szNumberOrigDest(sz_phone_origdest);
        szNumberOrigDest=cNumberInfo.m_strOrigDest;
    }


    template <size_t _TNumSize, size_t _TCCSize, size_t _TNDCSize, size_t _TOrigDestSize>
    inline void ClassifyNumberInOrigDestEx(  IN TCHAR (&sz_number)[_TNumSize],
        OUT TCHAR (&sz_phone_cc)[_TCCSize], 
        OUT TCHAR (&sz_phone_ndc)[_TNDCSize], 
        OUT TCHAR (&sz_phone_origdest)[_TOrigDestSize])
    {
        using FrameworkUtils::DataVenners::TArray;
        using FrameworkUtils::DataVenners::TStringArray;
        using FrameworkUtils::Policies::Functor::NoOperation;


        // Due to performance issues and safety issues (changing values when decoding in flight) lets initalize this only once
		static uint32_t unLocalNumberSize = DMPConfig::NumberingPlanConfig::GetInstance()->get_NumberingSize();

        TStringArray<TCHAR,true> szNumber(sz_number);

        if (szNumber.length()==0) return;

        if (szNumber.length() > unLocalNumberSize && 
			szNumber.StartsWith(INTERNATIONAL_START_VALUES)==false ) 
        {
            stringT_stack<>::type strInternationalNumber( INTERNATIONAL_START_VALUES );

            strInternationalNumber+= szNumber.c_str();

            FrameworkDMP::Cache::CPhoneNumberData    cNumberInfo;

            FrameworkSingleton::DMPCache::PhoneNumberDecoder::GetInstance()->Find(strInternationalNumber,cNumberInfo );

            TStringArray<TCHAR> szNumberCC(sz_phone_cc);
            szNumberCC=cNumberInfo.m_strCC;

            TStringArray<TCHAR> szNumberNDC(sz_phone_ndc);
            szNumberNDC=cNumberInfo.m_strNDC;

            TStringArray<TCHAR> szNumberOrigDest(sz_phone_origdest);
            szNumberOrigDest=cNumberInfo.m_strOrigDest;   

        } else {

            FrameworkDMP::Cache::CPhoneNumberData    cNumberInfo;

            FrameworkSingleton::DMPCache::PhoneNumberDecoder::GetInstance()->Find(szNumber,cNumberInfo );

            TStringArray<TCHAR> szNumberCC(sz_phone_cc);
            szNumberCC=cNumberInfo.m_strCC;

            TStringArray<TCHAR> szNumberNDC(sz_phone_ndc);
            szNumberNDC=cNumberInfo.m_strNDC;

            TStringArray<TCHAR> szNumberOrigDest(sz_phone_origdest);
            szNumberOrigDest=cNumberInfo.m_strOrigDest;

        }

    }

#endif

//******************************************************************************
/*! FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN

 \brief     Define LocalNumberingPlanDecoder singleton and WorldNumberingPlanDecoder singleton.
            Provide Helper function ClassifyNumberInWorldNumberingPlan() that makes use of singletons defined.
 \note      
 
 \author    claudio.albuquerque
 \date      08/14/2007 11:16:40
*/
//******************************************************************************
#ifdef FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN


    typedef Singleton::StaticImp<
        NumberDecoderCacheImpl <WorldNumberingPlanData,
								CSP_Get_WorldNumberingPlan,  
								CacheRegConfigLocalNumberingPlanShim< FrameworkRegistryConfig >>>              LocalNumberingPlanDecoder;

    typedef Singleton::StaticImp<
        NumberDecoderCacheImpl <WorldNumberingPlanData,
								CSP_Get_WorldNumberingPlan,  
								CacheRegConfigWorldNumberingPlanShim< FrameworkRegistryConfig >>>              WorldNumberingPlanDecoder;



    // Defines the type of number used on the ClassifyNumberInWorldNumberingPlan function
    enum TypeOfNumber { eUnknown=0, eInternational = 1, eNational = 2 };
    
    
    inline FrameworkDMP::Cache::WorldNumberingPlanData ClassifyNumberInWorldNumberingPlan(TypeOfNumber type_of_number, const stringT& str_number)
    {

        STATIC_ASSERT(sizeof(stringT_stack<>::type) > NUMBER_BUFFER_SIZE, SIZE_OF_STRING_STACK_TOO_SMALL );


        using FrameworkUtils::DataVenners::TStringArray;
        using FrameworkSingleton::DMPConfig::NumberingPlanConfig;


        // Due to performance issues and safety issues (changing values when decoding is in flight) lets initialize this only once
        static uint32_t unStandardNumberingSize = NumberingPlanConfig::GetInstance()->get_NumberingSize();
        static uint32_t unSwitchMINSize = NumberingPlanConfig::GetInstance()->get_SwitchMINSize();
        static stringT_stack<>::type  strCountryCode  = NumberingPlanConfig::GetInstance()->get_CountryCode().c_str();
        static stringT_stack<>::type  strOperatorCode  = NumberingPlanConfig::GetInstance()->get_OperatorCode().c_str();
       
        // World Numbering Plan Classification
        FrameworkDMP::Cache::WorldNumberingPlanData     cWNumberingPlan;



        if ( eUnknown == type_of_number) {
            //Classify by Numbering Plan Size    

                if ( str_number.compare(0, _countof(INTERNATIONAL_START_VALUES)-1, INTERNATIONAL_START_VALUES) == 0 && str_number.length() > unStandardNumberingSize ) 
                {
                    stringT_stack<>::type  strNumberWithoutLeadingZeros (&str_number[_countof(INTERNATIONAL_START_VALUES)-1]);

                    FrameworkSingleton::DMPCache::WorldNumberingPlanDecoder::GetInstance()->Find(strNumberWithoutLeadingZeros,cWNumberingPlan);    

                } else if (str_number.length() == unStandardNumberingSize) 
                {
                    stringT_stack<>::type  strNumberWithCCode (strCountryCode);

                    strNumberWithCCode += str_number.c_str();

                    if (LocalNumberingPlanDecoder::GetInstance()->Find(str_number,cWNumberingPlan) == false) {

                        WorldNumberingPlanDecoder::GetInstance()->Find(strNumberWithCCode,cWNumberingPlan);
                    }


                } else if (str_number.length() < unStandardNumberingSize)
                {
                    stringT_stack<>::type  strNumberWithCCode(strCountryCode );

                    strNumberWithCCode+=strOperatorCode;
                    strNumberWithCCode+=str_number.c_str();

                    if (LocalNumberingPlanDecoder::GetInstance()->Find(str_number,cWNumberingPlan) == false) {

                        WorldNumberingPlanDecoder::GetInstance()->Find(strNumberWithCCode,cWNumberingPlan);
                    }


                } else 
                {
                    WorldNumberingPlanDecoder::GetInstance()->Find(str_number,cWNumberingPlan);
                }                     


        } else if ( eInternational == type_of_number && str_number.compare(0, _countof(INTERNATIONAL_START_VALUES)-1, INTERNATIONAL_START_VALUES) == 0 ) {

            if (str_number.compare(0, _countof(INTERNATIONAL_START_VALUES)-1, INTERNATIONAL_START_VALUES) == 0) {

                stringT_stack<>::type  strNumberWithoutLeadingZeros (&str_number[_countof(INTERNATIONAL_START_VALUES)-1]);

                FrameworkSingleton::DMPCache::WorldNumberingPlanDecoder::GetInstance()->Find(strNumberWithoutLeadingZeros,cWNumberingPlan);   

            } else {

                WorldNumberingPlanDecoder::GetInstance()->Find(str_number,cWNumberingPlan);
            }

        } else { //eNational

            if (str_number.length() == unStandardNumberingSize) 
            {
                stringT_stack<>::type  strNumberWithCCode (strCountryCode);

                strNumberWithCCode += str_number.c_str();

                LocalNumberingPlanDecoder::GetInstance()->Find(str_number,cWNumberingPlan);


            } else if (str_number.length() < unStandardNumberingSize)
            {
                stringT_stack<>::type  strNumberWithCCode(strCountryCode );

                strNumberWithCCode+=strOperatorCode;
                strNumberWithCCode+=str_number.c_str();

                LocalNumberingPlanDecoder::GetInstance()->Find(str_number,cWNumberingPlan);
            } else {

                LocalNumberingPlanDecoder::GetInstance()->Find(str_number,cWNumberingPlan);
            }

        }


        return cWNumberingPlan;
    }

    // Helper Functions
    template <size_t _TSize>
    inline FrameworkDMP::Cache::WorldNumberingPlanData ClassifyNumberInWorldNumberingPlan(TypeOfNumber type_of_number, TCHAR (&sz_number)[_TSize])
    {

        STATIC_ASSERT(sizeof(stringT_stack<>::type) > NUMBER_BUFFER_SIZE, SIZE_OF_STRING_STACK_TOO_SMALL );


        using FrameworkUtils::DataVenners::TStringArray;
        using FrameworkSingleton::DMPConfig::NumberingPlanConfig;


        // Due to performance issues and safety issues (changing values when decoding is in flight) lets initialize this only once
        static uint32_t unStandardNumberingSize = NumberingPlanConfig::GetInstance()->get_NumberingSize();
        static uint32_t unSwitchMINSize = NumberingPlanConfig::GetInstance()->get_SwitchMINSize();

        static stringT_stack<>::type  strCountryCode   = c_str_ptr(NumberingPlanConfig::GetInstance()->get_CountryCode());
        static stringT_stack<>::type  strOperatorCode  = c_str_ptr(NumberingPlanConfig::GetInstance()->get_OperatorCode());



        TStringArray<TCHAR,true> szNumber(sz_number);
        
        // World Numbering Plan Classification        
        FrameworkDMP::Cache::WorldNumberingPlanData cWNumberingPlan;
         

        if ( eUnknown == type_of_number) {
            //Classify by Numbering Plan Size    

            if ( szNumber.StartsWith(INTERNATIONAL_START_VALUES) == true /* && szNumber.length() > unStandardNumberingSize */ ) 
            {
                TStringArray<TCHAR,true> szNumberWithoutLeadingZeros(szNumber,_countof(INTERNATIONAL_START_VALUES)-1 );

                FrameworkSingleton::DMPCache::WorldNumberingPlanDecoder::GetInstance()->Find(szNumberWithoutLeadingZeros,cWNumberingPlan);    

            } else if (szNumber.length() == unStandardNumberingSize) 
            {
                stringT_stack<>::type  strNumberWithCCode (strCountryCode);

                strNumberWithCCode += c_str_ptr(szNumber);

                LocalNumberingPlanDecoder::GetInstance()->Find(strNumberWithCCode,cWNumberingPlan);

                if (LocalNumberingPlanDecoder::GetInstance()->Find(szNumber,cWNumberingPlan) == false) {

                    WorldNumberingPlanDecoder::GetInstance()->Find(strNumberWithCCode,cWNumberingPlan);
                }


            } else if (szNumber.length() < unStandardNumberingSize)
            {
                stringT_stack<>::type  strNumberWithCCode(strCountryCode );

                strNumberWithCCode+=strOperatorCode;
                strNumberWithCCode+=c_str_ptr(szNumber);

                if (LocalNumberingPlanDecoder::GetInstance()->Find(szNumber,cWNumberingPlan) == false) {

                    WorldNumberingPlanDecoder::GetInstance()->Find(strNumberWithCCode,cWNumberingPlan);
                }


            } else 
            {
                WorldNumberingPlanDecoder::GetInstance()->Find(szNumber,cWNumberingPlan);
            }    


        } else if ( eInternational == type_of_number || szNumber.StartsWith(INTERNATIONAL_START_VALUES) == true ) {

            if ( true == szNumber.StartsWith(INTERNATIONAL_START_VALUES)) {

                TStringArray<TCHAR,true> szNumberWithoutLeadingZeros(szNumber,_countof(INTERNATIONAL_START_VALUES)-1 );

                FrameworkSingleton::DMPCache::WorldNumberingPlanDecoder::GetInstance()->Find(szNumberWithoutLeadingZeros,cWNumberingPlan);     

            } else {

                WorldNumberingPlanDecoder::GetInstance()->Find(szNumber,cWNumberingPlan);
            }

        } else { //eNational


            if (szNumber.length() == unStandardNumberingSize) 
            {
                stringT_stack<>::type  strNumberWithCCode (strCountryCode);

                strNumberWithCCode += c_str_ptr(szNumber);

                LocalNumberingPlanDecoder::GetInstance()->Find(strNumberWithCCode,cWNumberingPlan);

            } else if (szNumber.length() < unStandardNumberingSize /*| false == bSwitchLeadingZeros*/)
            {
                stringT_stack<>::type  strNumberWithCCode(strCountryCode );

                strNumberWithCCode+=strOperatorCode;
                strNumberWithCCode+=c_str_ptr(szNumber);

                LocalNumberingPlanDecoder::GetInstance()->Find(strNumberWithCCode,cWNumberingPlan);

            } else {
                LocalNumberingPlanDecoder::GetInstance()->Find(sz_number,cWNumberingPlan);
            }     
        }


        return cWNumberingPlan;
    }

#endif //FRAMEWORKDMP_SINGLETON_CACHE_WORLDNUMBERINGPLAN

    
//******************************************************************************
/*!
 \brief     Define DateClassification singleton.
 
 \note      
 
 \author    claudio.albuquerque
 \date      08/14/2007 11:16:40
*/
//******************************************************************************
#ifdef FRAMEWORKDMP_SINGLETON_CACHE_DATE
    typedef Singleton::StaticImp<
        DateClassificationCacheImpl <CSP_Get_DateCache, 
        CacheRegConfigDateShim< FrameworkRegistryConfig >>>                            DateClassification;

    template <size_t _TSize> 
    inline void ClassifyDate(IN const DBTIMESTAMP& ref, OUT TCHAR (&sz_tipo_dia)[_TSize])
    {
        using FrameworkUtils::DataVenners::TStringArray;
        
        COleDateTime    cDate(ref);

        FrameworkTypes::CStringStack<20>::type str;
        str=cDate.Format(FrameworkUtils::ConversionShims::CConverter::Standard_Date_Hiffen_Format);  

        TStringArray<TCHAR> szTipoDeDia(sz_tipo_dia);
        FrameworkSingleton::DMPCache::DateClassification::GetInstance()->ClassifyDate(cDate,str,szTipoDeDia);

    }


    inline void ClassifyDate(IN const DBTIMESTAMP& ref, OUT stringT& str_tipo_dia)
    {
        using FrameworkUtils::DataVenners::TStringArray;

        COleDateTime    cDate(ref);

        //TODO:
        FrameworkTypes::CStringStack<20>::type str;
        str=cDate.Format(FrameworkUtils::ConversionShims::CConverter::Standard_Date_Hiffen_Format);  
        
        FrameworkSingleton::DMPCache::DateClassification::GetInstance()->ClassifyDate(cDate,str,str_tipo_dia);

    }

#endif //FRAMEWORKDMP_SINGLETON_CACHE_DATE
    
}};



