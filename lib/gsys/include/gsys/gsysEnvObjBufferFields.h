#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "KingSystem/Utils/Types.h"
#include "environment/aglEnvObj.h"

namespace gsys {

/// Layout mirror of the environment object arrays that agl::env::EnvObjBuffer keeps protected.
struct EnvObjBufferFields {
    // The range of objects of one type inside mObjects, built by EnvObjBuffer::allocBuffer.
    struct TypeRange {
        u16 begin;  // 0x00
        u16 count;  // 0x02
    };

    u8 _00[0x18];                              // 0x00
    sead::Buffer<TypeRange> mTypeRanges;       // 0x18
    sead::Buffer<agl::env::EnvObj*> mObjects;  // 0x28
};
KSYS_CHECK_SIZE_NX150(EnvObjBufferFields, 0x38);

}  // namespace gsys
