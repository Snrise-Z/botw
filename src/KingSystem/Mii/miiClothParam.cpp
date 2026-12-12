#include "KingSystem/Mii/miiClothParam.h"

namespace ksys::mii {

MiiClothParam::MiiClothParam()
    : mClothName(sead::SafeString::cEmptyString), mClothBaseName(sead::SafeString::cEmptyString) {}

MiiClothParam::~MiiClothParam() {
    // Explicitly destroy the string members; the compiler otherwise elides the vptr store that
    // the original destructor performs.
    mClothName.~FixedSafeString<64>();
    mClothBaseName.~FixedSafeString<64>();
}

sead::SafeString& MiiClothParam::getClothName() {
    return mClothName;
}

sead::SafeString& MiiClothParam::getClothBaseName() {
    return mClothBaseName;
}

}  // namespace ksys::mii
