#include "Game/Actor/AI/aiAnchorRangeSelectTwoAction.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::ai {

AnchorRangeSelectTwoAction::AnchorRangeSelectTwoAction(const InitArg& arg)
    : RangeSelectTwoAction(arg) {}

AnchorRangeSelectTwoAction::~AnchorRangeSelectTwoAction() {
    // The explicit member destruction makes this destructor user-provided, which forces the
    // compiler to emit the vtable pointer update that the original destructor performs; the
    // member destruction itself is elided because sead::SafeString is trivial.
    mAnchorName_s.~SafeStringBase();
}

bool AnchorRangeSelectTwoAction::init_(sead::Heap* heap) {
    return RangeSelectTwoAction::init_(heap);
}

void AnchorRangeSelectTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    RangeSelectTwoAction::enter_(params);
}

void AnchorRangeSelectTwoAction::calc_() {
    RangeSelectAction::calc_();
}

void AnchorRangeSelectTwoAction::leave_() {
    RangeSelectTwoAction::leave_();
}

void AnchorRangeSelectTwoAction::loadParams_() {
    RangeSelectTwoAction::loadParams_();
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

// NON_MATCHING: pure codegen difference. The compiler computes the object/target component
// differences before loading the range-axis flag and assigns different registers; the
// distance calculation is identical.
f32 AnchorRangeSelectTwoAction::getDistanceToTargetPos() const {
    const ksys::map::Object* obj = ksys::act::findLinkReferenceObj(
        mActor, mAnchorName_s, sead::SafeString::cEmptyString, nullptr);
    if (!obj)
        return -1.0f;

    const sead::Vector3f& obj_pos = obj->getTranslate();
    const sead::Vector3f& target_pos = *mTargetPos_d;

    if (*mIsRangeXZ_s) {
        const f32 dx = target_pos.x - obj_pos.x;
        const f32 dz = target_pos.z - obj_pos.z;
        return sead::Mathf::sqrt(dx * dx + dz * dz);
    }

    const f32 dx = target_pos.x - obj_pos.x;
    const f32 dy = target_pos.y - obj_pos.y;
    const f32 dz = target_pos.z - obj_pos.z;
    return sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);
}

}  // namespace uking::ai
