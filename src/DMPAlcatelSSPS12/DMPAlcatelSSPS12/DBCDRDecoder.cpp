#include "StdAfx.h"
#include "DBCDRDecoder.h"

#include "CDR_AlcatelSSP.h"
#include "CDR_DBAlcatelSSP.h"

#include "SSPS12InterpreterDefs.h"


CDBCDRDecoder::CDBCDRDecoder(void)
{
}

CDBCDRDecoder::~CDBCDRDecoder(void)
{
}


void CDBCDRDecoder::Initialize (const FrameworkDMP::Decoder::CDRDecoderConfigData& )
{

}


bool CDBCDRDecoder::DecodeCDR(const uint32_t un_cdr_type, const uint32_t ,  shared_buffer<BYTE>&  buffer)
{
 
    using namespace CDR::Alcatel_SSPS12;
   
    switch(un_cdr_type)
    {

        case CDR_DETAILED_BILLING_NOA_INVALID: 
//                RUNTIME_ASSERT(FALSE);
        case CDR_DETAILED_BILLING_NOA_UNKNOWN: 
        case CDR_DETAILED_BILLING_NOA_INTERNATIONAL:
        case CDR_DETAILED_BILLING_NOA_NATIONAL:
        case CDR_DETAILED_BILLING_NOA_NOTUSED:
        case CDR_DETAILED_BILLING_NOA_SUBSCRIBER:
            {
                RUNTIME_ASSERT(buffer.get_size() == sizeof(CDR_DetailedBilling_V130) );

                PCDR_DetailedBilling_V130 pCDR = reinterpret_cast<PCDR_DetailedBilling_V130> ( buffer.get() );
            

                std::tr1::shared_ptr<BYTE> pTableCDRBuffer ( (BYTE*) new DB::DBRepository_AlcatelSSP_DetailedBilling_V70() );
                DB::DBRepository_AlcatelSSP_DetailedBilling_V70* pbt = reinterpret_cast<DB::DBRepository_AlcatelSSP_DetailedBilling_V70*> (pTableCDRBuffer.get());
                
                memset(pbt,0,sizeof(DB::DBRepository_AlcatelSSP_DetailedBilling_V70));

                pCDR->Get(pbt->BD);

                buffer.set ( pTableCDRBuffer, sizeof(DB::DBRepository_AlcatelSSP_DetailedBilling_V70) );

                break;        
            }

        case CDR_DETAILED_BILLING_CHARGEDIN:
        case CDR_DETAILED_BILLING_CHARGEFREEIN:
        case CDR_DETAILED_BILLING_CALLATTEMPTSIN:
        case CDR_DETAILED_BILLING_RETRIBUTION:
        case CDR_DETAILED_BILLING_PROFILEMANAGEMENT:
        case CDR_DETAILED_BILLING_INCOMPLETE:
            {                       
                RUNTIME_ASSERT(buffer.get_size() == sizeof(CDR_INDetailedBilling) );

                PCDR_INDetailedBilling pCDR=reinterpret_cast<PCDR_INDetailedBilling> ( buffer.get() );

                std::tr1::shared_ptr<BYTE> pTableCDRBuffer ( (BYTE*) new DB::DBRepository_AlcatelSSP_INDetailedBilling() );
                DB::DBRepository_AlcatelSSP_INDetailedBilling* pbt = reinterpret_cast<DB::DBRepository_AlcatelSSP_INDetailedBilling*> (pTableCDRBuffer.get());

                memset(pbt,0,sizeof(DB::DBRepository_AlcatelSSP_INDetailedBilling));

                pCDR->Get(pbt->BD);

                buffer.set ( pTableCDRBuffer, sizeof(DB::DBRepository_AlcatelSSP_INDetailedBilling) );

                break;
            }


        default:
            return false;

    } //END SWITCH

    return true;
}