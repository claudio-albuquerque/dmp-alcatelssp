#pragma once

#include "./Source_DMP/Workers/CDRDecoderConfigData.h"

class CDBCDRDecoder
{
public:
    CDBCDRDecoder(void);
    virtual ~CDBCDRDecoder(void);

    void Initialize (const FrameworkDMP::Decoder::CDRDecoderConfigData& ref_config);

    bool DecodeCDR(const uint32_t un_cdr_type, const uint32_t un_cdr_subtype,  shared_buffer<BYTE>&  buffer );

};
