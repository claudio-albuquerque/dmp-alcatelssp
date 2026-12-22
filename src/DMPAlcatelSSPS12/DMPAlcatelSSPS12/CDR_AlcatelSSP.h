
#pragma once




#pragma pack (push) //Store pack
#pragma pack (1)




#include "CDR_AlcatelSSP_Specific.hpp"

#include "CDR_Definitions.h"


namespace CDR { namespace Alcatel_SSPS12 { 

    

    using namespace FrameworkDMP::CDR::Binary;
    

//////////////////////////////////////////////////////////////////////////
//
//                          Alcatel SSP S12 CDRs - CDRs
//
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//
//      Detailed Billing CDR - 130 Bytes
//
//////////////////////////////////////////////////////////////////////////
    class DBRepository_AlcatelSSP_INDetailedBilling;

    class CDR_INDetailedBilling;
    
    typedef CDR_INDetailedBilling *PCDR_INDetailedBilling;

    class CDR_INDetailedBilling
    {
    private:
        TypeMap_CDR2DB_INDetailedBilling<CDRType>     CDR;
                
        
    public:
        CDR_INDetailedBilling()
        {
            STATIC_ASSERT( sizeof (CDR_INDetailedBilling)==130, SIZEOF_CDR_DetailedBilling_IS_WRONG)
        }

        
        
        void Get(TypeMap_CDR2DB_INDetailedBilling<BDType>     &BD)
        {
            Transform(CDR,BD);
        }

        
    };



    //////////////////////////////////////////////////////////////////////////
    //
    //      IN Detailed Billing CDR in a 130 Bytes Block
    //
    //////////////////////////////////////////////////////////////////////////

    class CDR_DetailedBilling_V130;

    typedef CDR_DetailedBilling_V130   *PCDR_DetailedBilling_V130;

    class CDR_DetailedBilling_V130
    {
    private:
        TypeMap_CDR2DB_DetailedBilling_V69<CDRType>       CDR;

        Fld_ASCIIString<61>                                                             Filler;


        void Get(TypeMap_CDR2DB_DetailedBilling_V69<BDType>&  BD)
        {                        
            Transform(CDR,BD);
        };        

    public:
        CDR_DetailedBilling_V130() {STATIC_ASSERT(sizeof(CDR_DetailedBilling_V130) == 130 , CDR_INDetailedBilling_V130_WRONG_SIZE);}


        void Get(TypeMap_CDR2DB_DetailedBilling_V70<BDType>&  BD)
        {   
            BD.RecordType = RECORD_TYPE_FOR_SSP_TT_DB;
            Get(BD.INDBv69);

        };

    };


/*
//////////////////////////////////////////////////////////////////////////
//
//      IN Detailed Billing CDR - 69 Bytes
//
//////////////////////////////////////////////////////////////////////////
    class CDR_INDetailedBilling_V69;

    typedef CDR_INDetailedBilling_V69 *PCDR_INDetailedBilling_V69;

    class CDR_INDetailedBilling_V69: public TypeMap_CDR2DB_INDetailedBilling_V69<CDRType>
    {

    public:
        CDR_INDetailedBilling_V69() {STATIC_ASSERT(sizeof(CDR_INDetailedBilling_V69) == 69 , CDR_INDetailedBilling_V69_WRONG_SIZE);}

        
        void Get(TypeMap_CDR2DB_INDetailedBilling_V69<BDType>& refDBTable)
        {                   
        };

        void Get(TypeMap_CDR2DB_INDetailedBilling_V70<BDType>& refDBTable)
        {           
        };

    
    };
*/
    

//////////////////////////////////////////////////////////////////////////
//
//      IN Detailed Billing CDR / TOLL TICKETING- 70 Bytes
//
//////////////////////////////////////////////////////////////////////////

    class CDR_TollTicketing;

    typedef CDR_TollTicketing   *PCDR_TollTicketing;

    class CDR_TollTicketing
    {    

        TypeMap_CDR2DB_DetailedBilling_V70<CDRType>       CDR;
          
    public:
        CDR_TollTicketing() 
        {
            STATIC_ASSERT(sizeof(CDR_TollTicketing) == 70 , CDR_CDR_TollTicketing_WRONG_SIZE);
        }

        void Get(TypeMap_CDR2DB_DetailedBilling_V70<BDType>& DBTable)
        {            
            Transform(CDR,DBTable);
        };

        
    };


}}; // End Namespace CDR::Alcatel_SSPS12

#pragma pack (pop)  //Restore pack