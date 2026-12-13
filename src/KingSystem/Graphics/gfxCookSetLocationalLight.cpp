#include "KingSystem/Graphics/gfxCookSetLocationalLight.h"

#include "KingSystem/Graphics/gfxLocationalLightMgr.h"

namespace ksys::gfx {

// NON_MATCHING: the original stores the adjacent light parameter constants as unaligned 64-bit
// pairs (e.g. 0xf4/0xf8 together); the compiler emits the same constants as 32-bit stores instead.
CookSetLocationalLight::CookSetLocationalLight() = default;

CookSetLocationalLight::~CookSetLocationalLight() {
    _128 = 0;
    if (mListNode) {
        unregisterLocationalLight(&mMgr->getList(), mListNode);
        mListNode = nullptr;
    }
    mBuffer.freeBuffer();
}

}  // namespace ksys::gfx
