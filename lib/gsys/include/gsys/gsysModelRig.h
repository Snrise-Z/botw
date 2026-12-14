#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterObj.h>
#include "gsys/gsysINamedObj.h"
#include "gsys/gsysModelAccessKey.h"

namespace agl {
class DrawContext;
}

namespace sead {
class Heap;
}

namespace gsys {

class Model;
class MaterialAccessKey;

// TODO: this class has not been decompiled yet.
class ModelRig : public agl::utl::IParameterObj, public agl::utl::INamedObj {
    SEAD_RTTI_BASE(ModelRig)
public:
    ModelRig();
    ~ModelRig() override;

    struct ViewData;

    virtual void initialize(int, sead::Heap*);
    virtual void update();
    virtual void updateView(const ViewData& view, s32 index);
    virtual void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                           const sead::Matrix44f& mtx2, s32 index) const;
    virtual void callbackLoadData();
    virtual const sead::SafeString& getEnvObjName() const;
    virtual const sead::SafeString& getGroupName() const override;
    virtual const sead::SafeString& getObjName() const override;
    virtual bool isHostIOEnabled() const override;
    virtual s32 getObjType() const override;
    virtual void copyFromImpl_(const ModelRig& other);
    virtual s16 getTypeID() const;
    virtual void bind(Model* model);
    virtual void bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name);
    virtual void bindMaterial_(Model* model, const MaterialAccessKey& key,
                               const sead::SafeString& name);
    virtual void release_(Model* model, int index);

    bool isEnable() const { return mEnable.ref(); }

private:
    // Data inherited from agl::env::EnvObj, which has not been decompiled yet.
    u8 _38[0x8];                        // 0x38
    agl::utl::Parameter<bool> mEnable;  // 0x40
    u8 _60[0x110 - 0x60];               // 0x60

    agl::utl::Parameter<sead::FixedSafeString<64>> mModelName;       // 0x110
    agl::utl::Parameter<sead::FixedSafeString<64>> mBonePrefix;      // 0x180
    agl::utl::Parameter<sead::FixedSafeString<64>> mMaterialPrefix;  // 0x1f0
};

}  // namespace gsys
