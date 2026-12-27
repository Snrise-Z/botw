#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelAccessKey.h"

namespace sead {
class Heap;
namespace hostio {
class Context;
class PropertyEvent;
}  // namespace hostio
}  // namespace sead

namespace gsys {

class Model;
class MaterialAccessKey;

/// Selects the model units, bones and materials to which an environment object is bound.
class ModelRig : public agl::env::EnvObj {
public:
    SEAD_RTTI_OVERRIDE(ModelRig, agl::env::EnvObj)

    ModelRig();
    ~ModelRig() override;

    void initialize(s32 index, sead::Heap* heap) override;
    virtual s32 getTypeID() const;
    virtual void bind(Model* model);
    virtual void bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name);
    virtual void bindMaterial_(Model* model, const MaterialAccessKey& key,
                               const sead::SafeString& name);
    virtual void release_(Model* model, int index);

    void genMessageEnvObj(sead::hostio::Context* context);
    void listenPropertyEventEnvObj(const sead::hostio::PropertyEvent* event);

    static const agl::env::TypeInfo* sTypeInfo;

private:
    agl::utl::Parameter<sead::FixedSafeString<64>> mModelName;       // 0x110
    agl::utl::Parameter<sead::FixedSafeString<64>> mBonePrefix;      // 0x180
    agl::utl::Parameter<sead::FixedSafeString<64>> mMaterialPrefix;  // 0x1f0
};
KSYS_CHECK_SIZE_NX150(ModelRig, 0x260);

}  // namespace gsys
