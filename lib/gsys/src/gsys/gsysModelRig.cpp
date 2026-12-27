#include "gsys/gsysModelRig.h"

#include "Game/seadHostIOPropertyEvent.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelMgr.h"

namespace agl::env {

template EnvObj* EnvObj::TypeToID<gsys::ModelRig>::createInstance(sead::Heap*);

}  // namespace agl::env

namespace gsys {

const agl::env::TypeInfo* ModelRig::sTypeInfo = nullptr;

ModelRig::ModelRig()
    : mModelName(sead::FixedSafeString<64>("untitled"), "ModelName", "モデル名", this),
      mBonePrefix(sead::FixedSafeString<64>("untitled"), "BonePrefix", "ボーンプリフィックス",
                  this),
      mMaterialPrefix(sead::FixedSafeString<64>("untitled"), "MaterialPrefix",
                      "マテリアルプリフィックス", this) {}

ModelRig::~ModelRig() = default;

s32 ModelRig::getTypeID() const {
    return sTypeInfo->id;
}

void ModelRig::initialize(s32, sead::Heap*) {}

void ModelRig::genMessageEnvObj(sead::hostio::Context*) {}

void ModelRig::listenPropertyEventEnvObj(const sead::hostio::PropertyEvent* event) {
    switch (reinterpret_cast<uintptr_t>(event->mProperty)) {
    case 10000:
        for (Model& model : ModelMgr::instance()->mModelCalcList) {
            if (model.getScene())
                bind(&model);
        }
        break;
    case 10001:
        mModelName.ref() = sead::SafeString::cEmptyString;
        mBonePrefix.ref() = sead::SafeString::cEmptyString;
        mMaterialPrefix.ref() = sead::SafeString::cEmptyString;
        break;
    }
}

// Concrete rigs override the hooks for the kinds of bindings they support.
void ModelRig::bindBone_(Model*, const BoneAccessKey&, const sead::SafeString&) {}

void ModelRig::bindMaterial_(Model*, const MaterialAccessKey&, const sead::SafeString&) {}

void ModelRig::release_(Model*, int) {}

}  // namespace gsys
