#pragma once

#include <effect/aglFxOfxLensFlare.h>
#include <environment/aglEnvObj.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysOfxRig.h"

namespace gsys {

// TODO
class OfxLensFlareImpl {
public:
    // TODO
    class Preset {
    public:
        static const agl::env::TypeInfo* sTypeInfo;
    };

    static const agl::env::TypeInfo* sTypeInfo;
};

// TODO
class OfxLensFlareRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

/// The model-scene instance of the large lens flare occluded effect. It is the same as the
/// ordinary lens flare except that the flare ring may hold a larger number of elements.
class OfxLargeLensFlareImpl : public agl::fx::OfxLensFlare {
public:
    class Preset : public agl::fx::OfxLensFlare::Preset {
    public:
        SEAD_RTTI_OVERRIDE(OfxLargeLensFlareImpl::Preset, agl::fx::OfxLensFlare::Preset)

        s32 getTypeID() const override;
        s32 getMaxElementNum() const override;

        static const agl::env::TypeInfo* sTypeInfo;
    };
    KSYS_CHECK_SIZE_NX150(Preset, 0x3a8);

    // User-provided so that value-initialization of the factory template does not zero-fill the
    // instance: the original constructor is inlined and only chains to the base.
    OfxLargeLensFlareImpl() {}
    ~OfxLargeLensFlareImpl() override;

    SEAD_RTTI_OVERRIDE(OfxLargeLensFlareImpl, OfxLensFlare)

    s32 getTypeID() const override;
    s32 getMaxElementNum() const override;

    static const agl::env::TypeInfo* sTypeInfo;
};
KSYS_CHECK_SIZE_NX150(OfxLargeLensFlareImpl, 0x1518);

/// The model rig of the large lens flare occluded effect.
class OfxLargeLensFlareRig : public OfxRig<OfxLargeLensFlareImpl> {
public:
    // User-provided for the same reason as OfxLargeLensFlareImpl above.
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
