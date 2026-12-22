
#pragma  once

#pragma pack (push) //Store pack
#pragma pack (1)


//////////////////////////////////////////////////////////////////////////
//
//                          Alcatel SSP S12 Definitions
//
//////////////////////////////////////////////////////////////////////////



namespace CDR { namespace Alcatel_SSPS12 {

    //All CDRs are 130 Bytes 
    static const size_t        DBIN_CDR_BYTE_SIZE       =    130;
    static const size_t        TTK_CDR_BYTE_SIZE        =    70;


//////////////////////////////////////////////////////////////////////////
//
// Documentation: Tool Ticketing (TTK)
//
    static const uint8_t        CDR_TOLL_TICKETING          = 8;

//////////////////////////////////////////////////////////////////////////
//
// Documentation: CDR Detailed Billing Charged IN (DBIN)
//
    // In Use:
    static const uint8_t        CDR_DETAILED_BILLING_CHARGEDIN          = 41;

    // Not Used:
    static const uint8_t        CDR_DETAILED_BILLING_CHARGEFREEIN       = 42;
    static const uint8_t        CDR_DETAILED_BILLING_CALLATTEMPTSIN     = 43;
    static const uint8_t        CDR_DETAILED_BILLING_RETRIBUTION        = 44;
    static const uint8_t        CDR_DETAILED_BILLING_PROFILEMANAGEMENT  = 45;
    static const uint8_t        CDR_DETAILED_BILLING_INCOMPLETE         = 49;

//////////////////////////////////////////////////////////////////////////
//
// Documentation: DETAILED BILLING LAYOUT OF RECORD & TOLL TICKETING
//
// When included in the "DBIN CDR's" the CDR does not have CDR Type definition, 
// so we will use the first field Nature of Address (NOA) for validation&selection
//
    static const uint8_t        CDR_DETAILED_BILLING_NOA_UNKNOWN        = 0;
    static const uint8_t        CDR_DETAILED_BILLING_NOA_INTERNATIONAL  = 1;
    static const uint8_t        CDR_DETAILED_BILLING_NOA_NATIONAL       = 2;
    static const uint8_t        CDR_DETAILED_BILLING_NOA_NOTUSED        = 3;
    static const uint8_t        CDR_DETAILED_BILLING_NOA_SUBSCRIBER     = 4;
    static const uint8_t        CDR_DETAILED_BILLING_NOA_INVALID        = 0xFF;



    static const uint8_t        CDR_DB_RECORDFILLER                     = 0xE;
    static const uint8_t        CDR_DB_SECTIONFILLER                    = 0x20;
    static const uint8_t        CDR_DB_ZONEFILLER                    = 0x00;

#ifndef _WIN64
    static const uint32_t       PROCSIZE_CDR_DB_SECTIONFILLER        = 0x20202020;
    static const uint32_t       PROCSIZE_CDR_DB_ZONEFILLER           = 0x00000000;
#else
    static const uint64_t       PROCSIZE_CDR_DB_SECTIONFILLER        = 0x2020202020202020;
    static const uint64_t       PROCSIZE_CDR_DB_ZONEFILLER           = 0x0000000000000000;
#endif

    
    struct CDRHeader 
    {
        uint8_t     CDRType;

        uint8_t get_cdrtype()
        {
            return CDRType;
        }
    };

    
}};


#pragma pack (pop) 


