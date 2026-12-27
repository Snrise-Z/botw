#pragma once

#include "KingSystem/Resource/resResource.h"

namespace gsys {
class CameraAnimation;
class ModelResource;
}  // namespace gsys

namespace ksys::res {

/// A model resource with either an embedded rtcamera file or a GSYS camera animation.
class CameraAnim : public Resource {
    SEAD_RTTI_OVERRIDE(CameraAnim, Resource)
public:
    CameraAnim();
    ~CameraAnim() override;

    s32 getLoadDataAlignment() const override;
    void doCreate_(u8* buffer, u32 buffer_size, sead::Heap* heap) override;
    bool needsParse() const override;
    bool m2_() override;

protected:
    void onDestroy_() override;
    bool parse_(u8* data, size_t size, sead::Heap* heap) override;
    void m8_() override;

private:
    gsys::ModelResource* mModelResource = nullptr;
    gsys::CameraAnimation* mCameraAnimation = nullptr;
    void* mEmbeddedCameraData = nullptr;
};
KSYS_CHECK_SIZE_NX150(CameraAnim, 0x50);

}  // namespace ksys::res
