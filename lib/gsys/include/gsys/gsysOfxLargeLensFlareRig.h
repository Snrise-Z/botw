#pragma once

#include <environment/aglEnvObj.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysOfxLensFlareRig.h"
#include "gsys/gsysOfxRig.h"

namespace gsys {

class OfxLargeLensFlareRig : public OfxRig<OfxLargeLensFlareImpl> {
public:
    SEAD_RTTI_OVERRIDE(OfxLargeLensFlareRig, agl::env::EnvObj)

    ~OfxLargeLensFlareRig() override;

    void drawDebug(agl::DrawContext* context, const sead::Matrix34f& view,
                   const sead::Matrix44f& projection, s32 index) const override;
    s32 getTypeID() const override;

    static const agl::env::TypeInfo* sTypeInfo;

protected:
    void bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name) override;
    void release_(Model* model, int index) override;
    void updateObj_(OfxObj* obj, const sead::Matrix34f& mtx, const sead::Vector3f& position,
                    const sead::Vector3f& direction) const override;
};
KSYS_CHECK_SIZE_NX150(OfxLargeLensFlareRig, 0x2f0);

}  // namespace gsys
