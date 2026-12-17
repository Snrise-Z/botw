#include "KingSystem/Resource/resModelResource.h"
#include "KingSystem/Resource/resSystem.h"

namespace ksys::res {

ModelResource::ModelResource() : mState(State::Released), mReserved(0) {
    mTextureHandles.initOffset(8);
    mTextureHandleRefs.initOffset(8);
}

ModelResource::~ModelResource() = default;

ModelResource::TextureListener::~TextureListener() = default;

/// Whether models should use the second texture archive layout.
static bool sUseTex2 = true;

// NON_MATCHING: register allocation and instruction scheduling differ throughout, and
// sead::BufferedSafeStringBase::copy() calls src.cstr() internally, which emits an extra virtual
// assureTerminationImpl_() call that the original elides. (assureTerminationImpl_ is only a no-op
// for the plain SafeString source, not for BufferedSafeStringBase itself.) The control flow, the
// emitted size and the result are identical.
void copyModelTexName(sead::BufferedSafeString& dst, const sead::SafeString& src) {
    const char* str = src.getStringTop();
    s32 len = src.calcLength();
    if (len >= 4 && str[len - 3] == '-' && str[len - 2] >= '0' && str[len - 2] <= '9' &&
        str[len - 1] >= '0' && str[len - 1] <= '9')
        len -= 3;

    dst.copy(src, len);
}

void setUseTex2(bool use) {
    if (sUseTex2 == use)
        return;

    sUseTex2 = use;
    clearAllCaches();
    stubbedLogFunction();
}

}  // namespace ksys::res
