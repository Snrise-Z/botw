#include "Game/Actor/AI/behaviorXLinkCreateForSandworm.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

XLinkCreateForSandworm::XLinkCreateForSandworm(const InitArg& arg) : OnStateXLinkCreate(arg) {}

XLinkCreateForSandworm::~XLinkCreateForSandworm() = default;

bool XLinkCreateForSandworm::init_(sead::Heap* heap) {
    return OnStateXLinkCreate::init_(heap);
}

void XLinkCreateForSandworm::enter() {
    gsys::Model* model = mActor->getModel();
    if (model != nullptr && !mBoneKey.isEmpty())
        mBoneHandle.search(model, mBoneKey);

    OnStateXLinkCreate::enter();
    updateEmitterPosition();
}

// NON_MATCHING: the compiler keeps the terrain height temporary in its own stack slot and copies
// the value through an integer temporary; the original reuses the bone matrix's stack slot and a
// floating-point temporary. This is purely a stack slot / value-class allocation difference.
void XLinkCreateForSandworm::updateEmitterPosition() {
    sead::Matrix34f bone_mtx;
    sead::Vector3f pos;
    pos.x = mActor->getMtx().m[0][3];
    pos.y = mActor->getMtx().m[1][3];
    pos.z = mActor->getMtx().m[2][3];

    const gsys::BoneAccessKey& key = mBoneHandle.getKey();
    if (key.isValid() && mActor->getModel() != nullptr) {
        mActor->getModel()->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
            &bone_mtx, key.bone_index);
        pos.x = bone_mtx.m[0][3];
        pos.y = bone_mtx.m[1][3];
        pos.z = bone_mtx.m[2][3];
    }

    if (*mPosType == 1) {
        f32 y = 0.0f;
        if (!uking::act::getTerrainHeight(&y, pos))
            y = mActor->getMtx().m[1][3];
        pos.y = y;
    }

    mEffect.setPos(pos);
}

void XLinkCreateForSandworm::calc() {
    OnStateXLinkCreate::calc();
    updateEmitterPosition();
}

void XLinkCreateForSandworm::leave() {
    OnStateXLinkCreate::leave();
    mBoneHandle.getKey().reset();
}

void XLinkCreateForSandworm::loadParams() {
    OnStateXLinkCreate::loadParams();
    getS32(&mPosType, "PosType");
    getString(&mBoneKey, "BoneKey");
}

}  // namespace uking::behavior
