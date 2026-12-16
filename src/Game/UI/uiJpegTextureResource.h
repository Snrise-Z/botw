#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;
}

namespace sead {
class Heap;
}

namespace uking::ui {

/// A resource that decodes the JPEG it was loaded from into one of its two texture slots.
class JpegTextureResource : public ksys::res::Resource {
public:
    // Expanded from SEAD_RTTI_OVERRIDE: the original performs the type check directly in the
    // override, with the base class check as an out-of-line call, and does not keep a separate
    // checkDerivedRuntimeTypeInfoStatic.
    static const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfoStatic() {
        static const sead::RuntimeTypeInfo::Derive<ksys::res::Resource> typeInfo;
        return &typeInfo;
    }

    // NON_MATCHING: the original tail-calls ksys::res::Resource::checkDerivedRuntimeTypeInfoStatic
    // directly, but clang here inlines that (much larger) base class check into the override
    // unless it is reached through an out-of-line helper, so the override's last branch calls the
    // helper. The check and its result are identical.
    bool
    checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* typeInfo) const override {
        const sead::RuntimeTypeInfo::Interface* clsTypeInfo = getRuntimeTypeInfoStatic();
        if (typeInfo == clsTypeInfo)
            return true;

        return checkResourceDerivedRuntimeTypeInfo(typeInfo);
    }

    const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const override {
        return getRuntimeTypeInfoStatic();
    }

    JpegTextureResource();
    ~JpegTextureResource() override;

    void doCreate_(u8* buffer, u32 buffer_size, sead::Heap* heap) override;
    void onDestroy_() override;
    s32 getLoadDataAlignment() const override { return 0x2000; }
    bool m2_() override;

    /// Resolution denominator used when decoding the JPEG. The current load's context may
    /// override the default of 8 (FullSizeJpegTextureResource always uses 1).
    virtual s32 getResolutionDenominator() const;

protected:
    /// Kept out of line so that checkDerivedRuntimeTypeInfo keeps the original's shape.
    __attribute__((noinline)) static bool
    checkResourceDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* typeInfo) {
        return ksys::res::Resource::checkDerivedRuntimeTypeInfoStatic(typeInfo);
    }

private:
    nn::ui2d::TextureInfo mTextureInfo0;        // 0x38
    bool mIsLoaded = false;                     // 0x50
    nn::ui2d::TextureInfo mTextureInfo1;        // 0x58
    agl::TextureData* mTextureData0 = nullptr;  // 0x70
    agl::TextureData* mTextureData1 = nullptr;  // 0x78
};
KSYS_CHECK_SIZE_NX150(JpegTextureResource, 0x80);

}  // namespace uking::ui
