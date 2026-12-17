#pragma once

#include <nn/nex/DataStoreFetchMyInfosParam.h>
#include <nn/nex/String.h>
#include <nn/nex/_DDL_DataStorePersistenceInitParam.h>
#include <nn/nex/qBuffer.h>

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Data holder generated from the DataStorePreparePostParam DDL description.
///
/// The members whose meaning is not known yet keep their offset-based names; the layout is the one
/// the original constructor builds.
class _DDL_DataStorePreparePostParam : public RootObject {
public:
    ~_DDL_DataStorePreparePostParam() override;

    bool _08 = false;                                          // 0x08
    u32 mDataType = 0;                                         // 0x0c
    String mDataId;                                            // 0x10
    u16 mContentType = 0;                                      // 0x38
    u8 _3a[6] = {};                                            // 0x3a
    qBuffer mMetaBinary;                                       // 0x40
    DataStoreFetchMyInfosParam mInfos1;                        // 0x78: the permission parameters
    DataStoreFetchMyInfosParam mInfos2;                        // 0xa0
    u32 _c8 = 0;                                               // 0xc8
    u16 mOption = 0;                                           // 0xcc
    u8 _ce[2] = {};                                            // 0xce
    u32 _d0 = 0;                                               // 0xd0
    u8 _d4[4] = {};                                            // 0xd4
    u8 _d8[0x30] = {};                                         // 0xd8: the rating parameters
    _DDL_DataStorePersistenceInitParam mPersistenceInitParam;  // 0x108
    u8 _118[0x18] = {};  // 0x118: the names of the meta binaries
};

}  // namespace nn::nex
