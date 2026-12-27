#include "Game/Actor/Action/actionForkAlwaysForceGetUp.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkAlwaysForceGetUp::ForkAlwaysForceGetUp(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAlwaysForceGetUp::~ForkAlwaysForceGetUp() = default;

bool ForkAlwaysForceGetUp::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAlwaysForceGetUp::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkAlwaysForceGetUp::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkAlwaysForceGetUp::loadParams_() {
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mRotSpdMin_s, "RotSpdMin");
    getStaticParam(&mRotSpdMax_s, "RotSpdMax");
    getStaticParam(&mIsUseCRBOffsetUnit_s, "IsUseCRBOffsetUnit");
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

void ForkAlwaysForceGetUp::calc_() {
    ksys::act::ai::Action::calc_();
}

void ForkAlwaysForceGetUp::calcGetUpDir(sead::Vector3f* out) {
    mActor->getMtx().getBase(*out, 2);
    const f32 front_y = out->y;
    out->y = 0.0f;
    const f32 length = out->normalize();
    if (length <= sead::Mathf::epsilon() && length >= -sead::Mathf::epsilon()) {
        // When the actor faces straight up or down, use its local up axis instead.
        mActor->getMtx().getBase(*out, 1);
        if (front_y >= 0.0f)
            out->negate();
    } else if (mActor->getMtx()(1, 1) < 0.0f) {
        out->negate();
    }
}

}  // namespace uking::action
