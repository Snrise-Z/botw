#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelAccessKey.h"
#include "gsys/gsysModelRigRttiBase.h"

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
class ModelRig : public agl::env::EnvObj {
public:
    // sead RTTI. The base root is the stand-in ModelRigRttiBase rather than EnvObj because the
    // original rig RTTI checks only that root; the getRuntimeTypeInfo/checkDerivedRuntimeTypeInfo
    // overrides below add ModelRig itself to the chain.
    static const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfoStatic() {
        static const sead::RuntimeTypeInfo::Derive<ModelRigRttiBase> typeInfo;
        return &typeInfo;
    }

    static bool
    checkDerivedRuntimeTypeInfoStatic(const sead::RuntimeTypeInfo::Interface* typeInfo) {
        return ModelRigRttiBase::checkDerivedRuntimeTypeInfoStatic(typeInfo);
    }

    virtual bool
    checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* typeInfo) const override {
        if (typeInfo == getRuntimeTypeInfoStatic())
            return true;

        return checkDerivedRuntimeTypeInfoStatic(typeInfo);
    }

    virtual const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const override {
        return getRuntimeTypeInfoStatic();
    }

    ModelRig();
    ~ModelRig() override;

    virtual void initialize(s32 index, sead::Heap* heap) override;
    virtual s32 getTypeID() const;
    virtual void bind(Model* model);
    virtual void bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name);
    virtual void bindMaterial_(Model* model, const MaterialAccessKey& key,
                               const sead::SafeString& name);
    virtual void release_(Model* model, int index);

private:
    agl::utl::Parameter<sead::FixedSafeString<64>> mModelName;       // 0x110
    agl::utl::Parameter<sead::FixedSafeString<64>> mBonePrefix;      // 0x180
    agl::utl::Parameter<sead::FixedSafeString<64>> mMaterialPrefix;  // 0x1f0
};
KSYS_CHECK_SIZE_NX150(ModelRig, 0x260);

}  // namespace gsys
