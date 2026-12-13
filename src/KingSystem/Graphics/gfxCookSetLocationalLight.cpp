#include "KingSystem/Graphics/gfxCookSetLocationalLight.h"

#include "KingSystem/Graphics/gfxLocationalLightMgr.h"

namespace ksys::gfx {

CookSetLocationalLight::CookSetLocationalLight() = default;

CookSetLocationalLight::~CookSetLocationalLight() {
    mFade = 0.0f;
    if (mListNode) {
        unregisterLocationalLight(&mMgr->getList(), mListNode);
        mListNode = nullptr;
    }
    mBuffer.freeBuffer();
}

}  // namespace ksys::gfx
