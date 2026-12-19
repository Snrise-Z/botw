#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysOfxLargeLensFlareImpl.h"
#include "gsys/gsysOfxRig.h"

namespace gsys {

/// The model rig of the large lens flare occluded effect.
class OfxLargeLensFlareRig : public OfxRig<OfxLargeLensFlareImpl> {
public:
    // User-provided for the same reason as OfxLargeLensFlareImpl.
    OfxLargeLensFlareRig() {}
    ~OfxLargeLensFlareRig() override;

    SEAD_RTTI_OVERRIDE(OfxLargeLensFlareRig, OfxRig<OfxLargeLensFlareImpl>)

    void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                   const sead::Matrix44f& mtx2, int index) const override;
    s32 getTypeID() const override;
    void bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name) override;
    void release_(Model* model, int index) override;

    static const agl::env::TypeInfo* sTypeInfo;

protected:
    void updateObj_(OfxObj* obj, const sead::Matrix34f& mtx, const sead::Vector3f& position,
                    const sead::Vector3f& direction) const override;
};
KSYS_CHECK_SIZE_NX150(OfxLargeLensFlareRig, 0x2f0);

}  // namespace gsys
