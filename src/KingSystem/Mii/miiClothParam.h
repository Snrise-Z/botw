#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::mii {

/// Cloth setup parameters passed to the cloth model creator. The names are initially empty and
/// are filled in by the cloth setup code.
class MiiClothParam {
public:
    MiiClothParam();

    virtual sead::SafeString& getClothName();
    virtual sead::SafeString& getClothBaseName();
    virtual ~MiiClothParam();

private:
    sead::FixedSafeString<64> mClothName;      // 0x8
    sead::FixedSafeString<64> mClothBaseName;  // 0x60
    bool mHasCloth = false;                    // 0xb8
};
KSYS_CHECK_SIZE_NX150(MiiClothParam, 0xc0);

}  // namespace ksys::mii
