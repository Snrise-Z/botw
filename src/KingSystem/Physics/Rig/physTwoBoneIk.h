#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class TwoBoneIk {
public:
    virtual ~TwoBoneIk();

private:
    u8 _08[0x18];                 // 0x08
    gsys::BoneAccessKeyEx mKeyA;  // 0x20
    gsys::BoneAccessKeyEx mKeyB;  // 0x58
    gsys::BoneAccessKeyEx mKeyC;  // 0x90
};
KSYS_CHECK_SIZE_NX150(TwoBoneIk, 0xC8);

}  // namespace ksys::phys
