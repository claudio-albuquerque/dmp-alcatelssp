#include "StdAfx.h"
#include "TTKCDRDecoder.h"

#include "CDR_AlcatelSSP.h"
#include "CDR_DBAlcatelSSP.h"

#include "SSPS12InterpreterDefs.h"


CTTKCDRDecoder::CTTKCDRDecoder(void)
{
}

CTTKCDRDecoder::~CTTKCDRDecoder(void)
{
}


void CTTKCDRDecoder::Initialize (const FrameworkDMP::Decoder::CDRDecoderConfigData& )
{

}

bool CTTKCDRDecoder::DecodeCDR(const uint32_t un_cdr_type, const uint32_t ,  shared_buffer<BYTE>&  buffer )
{

    using namespace CDR::Alcatel_SSPS12;

    switch(un_cdr_type)
    {

    case CDR_TOLL_TICKETING: 
        {
            RUNTIME_ASSERT( buffer.get_size() == sizeof(CDR_TollTicketing) );

            PCDR_TollTicketing pCDR = reinterpret_cast<PCDR_TollTicketing> ( buffer.get() );

            std::tr1::shared_ptr<BYTE> pTableCDRBuffer ( (BYTE*) new DB::DBRepository_AlcatelSSP_DetailedBilling_V70() );
            DB::DBRepository_AlcatelSSP_DetailedBilling_V70* pbt = reinterpret_cast<DB::DBRepository_AlcatelSSP_DetailedBilling_V70*> (pTableCDRBuffer.get());

            memset(pbt,0,sizeof(DB::DBRepository_AlcatelSSP_DetailedBilling_V70));

//             DB::DBRepository_AlcatelSSP_DetailedBilling_V70* pbt=new DB::DBRepository_AlcatelSSP_DetailedBilling_V70();
//             memset(pbt,0,sizeof(DB::DBRepository_AlcatelSSP_DetailedBilling_V70));

            pCDR->Get(pbt->BD);

            buffer.set ( pTableCDRBuffer, sizeof(DB::DBRepository_AlcatelSSP_DetailedBilling_V70) );

            break;        
        }


    default:
        return false;

    } //END SWITCH

    return true;
}