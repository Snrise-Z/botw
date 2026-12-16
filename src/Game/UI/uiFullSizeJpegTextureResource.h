#pragma once

#include "Game/UI/uiJpegTextureResource.h"

namespace uking::ui {

/// A JPEG resource that decodes at the full texture size. It adds no members of its own.
class FullSizeJpegTextureResource : public JpegTextureResource {
public:
    static const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfoStatic() {
        static const sead::RuntimeTypeInfo::Derive<JpegTextureResource> typeInfo;
        return &typeInfo;
    }

    // NON_MATCHING: the original tail-calls ksys::res::Resource::checkDerivedRuntimeTypeInfoStatic
    // directly after the base class check, but clang here inlines that (much larger) base class
    // check into the override unless it is reached through the out-of-line helper, so the
    // override's last branch calls the helper (as in JpegTextureResource). The check and its
    // result are identical.
    bool
    checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* typeInfo) const override {
        const sead::RuntimeTypeInfo::Interface* clsTypeInfo = getRuntimeTypeInfoStatic();
        if (typeInfo == clsTypeInfo)
            return true;

        clsTypeInfo = JpegTextureResource::getRuntimeTypeInfoStatic();
        if (typeInfo == clsTypeInfo)
            return true;

        return checkResourceDerivedRuntimeTypeInfo(typeInfo);
    }

    const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const override {
        return getRuntimeTypeInfoStatic();
    }

    FullSizeJpegTextureResource() = default;
    ~FullSizeJpegTextureResource() override = default;
};
KSYS_CHECK_SIZE_NX150(FullSizeJpegTextureResource, 0x80);

}  // namespace uking::ui
