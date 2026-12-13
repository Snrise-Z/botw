#include "Game/Actor/Action/actionWaterEmitter.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/World/worldElementWater.h"

namespace uking::action {

WaterEmitter::WaterEmitter(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaterEmitter::~WaterEmitter() = default;

bool WaterEmitter::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaterEmitter::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mBindNodeName_s.isEmpty()) {
        gsys::Model* model = getActor()->getModel();
        if (model != nullptr)
            mBoneHandle.search(model, mBindNodeName_s);
    }

    mTimer.reset(0.0f, 1.0f);
    mFlags.set(Flag::Changeable);
}

void WaterEmitter::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaterEmitter::loadParams_() {
    getStaticParam(&mEffectType_s, "EffectType");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mInterval_s, "Interval");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mOffset_s, "Offset");
    getStaticParam(&mVelocityDir_s, "VelocityDir");
}

// NON_MATCHING: purely codegen differences. The compiler schedules the actor's transform-matrix
// loads after the direction normalization instead of before it, which lowers register pressure (and
// therefore the stack frame) and changes the lowering of the effect-type switch to a lookup table.
void WaterEmitter::calc_() {
    if (ksys::phys::System::instance()->isPaused())
        return;

    mTimer.update();
    if (mTimer.value < *mInterval_s)
        return;

    mTimer.value = mTimer.previous_value = 0.0f;

    ksys::act::Actor* actor = getActor();
    sead::Vector3f dir = *mVelocityDir_s;
    dir.normalize();
    dir.rotate(actor->getMtx());

    ksys::world::ElementWater::InitArg arg;
    arg.mActor = actor;
    arg.mPosition = calcEmitterWorldPos(*mOffset_s);
    arg.mDirection = dir;
    arg.mParams.mParam20 = *mRadius_s;
    arg.mParams.mParam24 = *mSpeed_s * 30.0f;
    // Select the water effect type with one of the effect type bits.
    switch (*mEffectType_s) {
    case 1:
        arg.mParams.mFlags |= 8;
        break;
    case 2:
        arg.mParams.mFlags |= 0x10;
        break;
    case 3:
        arg.mParams.mFlags |= 0x20;
        break;
    }
    ksys::world::ElementWater::create(arg);
}

sead::Vector3f WaterEmitter::calcEmitterWorldPos(const sead::Vector3f& offset) {
    sead::Matrix34f mtx = getActor()->getMtx();
    sead::Vector3f pos = mtx.getTranslation();
    const gsys::BoneAccessKey& key = mBoneHandle.getKey();
    if (key.isValid() && getActor()->getModel() != nullptr) {
        sead::Matrix34f bone_mtx;
        getActor()->getModel()->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
            &bone_mtx, key.bone_index);
        pos = bone_mtx.getTranslation();
    }
    mtx.setTranslation(pos);
    return mtx * offset;
}

}  // namespace uking::action
