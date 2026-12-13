#include "Game/Actor/AI/behaviorFadeLeaf.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysModel.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/VFR.h"

namespace ksys::act {

// TODO: these helpers are not decompiled yet, so declare their entry points here.
const sead::SafeString& getStr_CameraCheck();
void addRigidBodiesToWorld(Actor* actor, const sead::SafeString& name);

}  // namespace ksys::act

namespace uking::behavior {

FadeLeaf::FadeLeaf(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

FadeLeaf::~FadeLeaf() = default;

bool FadeLeaf::init_(sead::Heap*) {
    for (s32 i = 0; i < 6; ++i)
        mMaterialIndices[i] = -1;
    return true;
}

void FadeLeaf::enter() {
    auto* actor = mActor;
    auto* model = actor->getModel();
    ksys::act::addRigidBodiesToWorld(actor, ksys::act::getStr_CameraCheck());

    if (!model)
        return;

    if (!model->getUnits()[0]->mModelUnit)
        return;

    sead::FixedSafeString<16> name;
    for (s32 i = 0; i < 6; ++i) {
        name.format("Mt_Treeleaf_");
        name.appendWithFormat("%02d", i);

        const auto key = model->searchMaterial(name);
        if (key.isValid())
            mMaterialIndices[i] = key.material_index;
    }
}

void FadeLeaf::calc() {
    updateModelAlphaByCameraCollision();
}

void FadeLeaf::leave() {}

void FadeLeaf::loadParams() {
    getF32(&mAlphaLower, "AlphaLower");
    getF32(&mAlphaSpeed, "AlphaSpeed");
}

// NON_MATCHING: register allocation and basic block layout in the transparency chase differ;
// the logic is otherwise identical.
void FadeLeaf::updateModelAlphaByCameraCollision() {
    auto* actor = mActor;
    auto* model = actor->getModel();
    if (!model)
        return;

    auto* unit = model->getUnits()[0]->mModelUnit;
    if (!unit)
        return;

    auto* instance_set = actor->getPhysics();
    if (!instance_set)
        return;

    auto* collision = instance_set->getCollisionInfo(instance_set->findCollisionInfo("Camera"));
    if (!collision)
        return;

    if (collision->getCollidingBodies().isEmpty()) {
        if (mAlpha >= 1.0f)
            return;
        sead::Mathf::chase(&mAlpha, 1.0f, *mAlphaSpeed * ksys::VFR::instance()->getDeltaFrame());
    } else {
        if (mAlpha <= *mAlphaLower)
            return;
        sead::Mathf::chase(&mAlpha, *mAlphaLower,
                           *mAlphaSpeed * ksys::VFR::instance()->getDeltaFrame());
    }

    for (s32 i = 0; i < 6; ++i) {
        if (mMaterialIndices[i] >= 0)
            ksys::gfx::UkingModelRenderOptionsMgr::instance()->setXluAlpha(
                unit, mMaterialIndices[i], 0, mAlpha);
    }
}

}  // namespace uking::behavior
