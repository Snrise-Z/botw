#include "KingSystem/Mii/miiHylianInfo.h"

namespace ksys::mii {

HylianInfo::HylianInfo() = default;

HylianInfo::~HylianInfo() {
    if (mNames) {
        delete[] mNames;
        mNames = nullptr;
        mNumNames = 0;
    }
}

}  // namespace ksys::mii
