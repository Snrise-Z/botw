#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace agl {
class TextureData;
}

namespace uking::ui {

/// A picture (album/photo) resource. It decodes the JPEG it was loaded from into one of its two
/// texture slots.
class PictureResource : public ksys::res::Resource {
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

    PictureResource();
    ~PictureResource() override;

    s32 getLoadDataAlignment() const override { return 0x2000; }

    /// Decodes the loaded JPEG into texture slot 0.
    bool decodeJpegToTexture(s32 decode_param);
    /// Decodes the loaded JPEG into texture slot 1.
    bool decodeJpegToTextureSlot1(s32 decode_param);
    void releaseTextureSlot0();
    void releaseTextureSlot1();
    /// Clears the texture binding references held by both texture slots.
    void clearTextureRefs();

    bool hasTextureSlot0() const { return mHasTextureSlot0; }
    bool hasTextureSlot1() const { return mHasTextureSlot1; }
    nn::ui2d::TextureInfo* getTextureSlot0() { return &mTextureSlot0; }
    nn::ui2d::TextureInfo* getTextureSlot1() { return &mTextureSlot1; }

private:
    /// Decodes the loaded JPEG into texture slot 0 or 1.
    bool decodeJpegIntoSlot(s32 decode_param, bool slot1);

    /// Kept out of line so that checkDerivedRuntimeTypeInfo keeps the original's shape.
    __attribute__((noinline)) static bool
    checkResourceDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* typeInfo) {
        return ksys::res::Resource::checkDerivedRuntimeTypeInfoStatic(typeInfo);
    }

    bool mHasTextureSlot0 = false;  // 0x38
    bool mHasTextureSlot1 = false;  // 0x39
    // 0x3a: alignment padding, inserted implicitly so that mTextureSlot0 starts at 0x40
    // (nn::ui2d::TextureInfo holds a vtable pointer).
    nn::ui2d::TextureInfo mTextureSlot0;        // 0x40
    nn::ui2d::TextureInfo mTextureSlot1;        // 0x58
    agl::TextureData* mTextureData0 = nullptr;  // 0x70
    agl::TextureData* mTextureData1 = nullptr;  // 0x78
};
KSYS_CHECK_SIZE_NX150(PictureResource, 0x80);

}  // namespace uking::ui
