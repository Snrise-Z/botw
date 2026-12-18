#include "Game/Actor/AI/aiDungeonRotateTagWaterChemical.h"

#include <math/seadVector.h>
#include "Game/Actor/Action/actionDungeonRotateBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

DungeonRotateTagWaterChemical::DungeonRotateTagWaterChemical(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

DungeonRotateTagWaterChemical::~DungeonRotateTagWaterChemical() = default;

bool DungeonRotateTagWaterChemical::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonRotateTagWaterChemical::enter_(ksys::act::ai::InlineParamPack* params) {
    mSlowDownTime = 0.0f;
    mRotateDir = RotateDir::None;
    changeChild("待機");
}

void DungeonRotateTagWaterChemical::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRotateTagWaterChemical::loadParams_() {
    getStaticParam(&mSlowDownRotRadAccel_s, "SlowDownRotRadAccel");
    getStaticParam(&mSlowDownTimer_s, "SlowDownTimer");
    getStaticParam(&mRotRadAccel_s, "RotRadAccel");
    getStaticParam(&mReverseDotTh_s, "ReverseDotTh");
}

action::DungeonRotateBase* DungeonRotateTagWaterChemical::getCurrentRotateAction() const {
    auto* actor = mActor;
    auto* current = getCurrentChild();

    auto* root = actor->getRootAi();
    if (root == nullptr)
        return nullptr;

    const auto& actions = root->getActions().getClasses();
    const s32 num_actions = actions.size();
    for (s32 i = 0; i < num_actions; ++i) {
        auto* action = actions[i];
        if (action == nullptr)
            continue;

        auto* rotate = sead::DynamicCast<action::DungeonRotateBase>(action);
        if (rotate != nullptr && rotate == current)
            return rotate;
    }

    return nullptr;
}

f32 DungeonRotateTagWaterChemical::getCurrentAngVel() const {
    f32 ang_vel = 0.0f;
    if (auto* rotate = getCurrentRotateAction())
        ang_vel = rotate->getCurrentRotateSpeed();
    return ang_vel;
}

// NON_MATCHING: codegen only. Control flow, calls and the inlined rotate-action lookups are the
// same as the original's; the differences are instruction scheduling and register allocation (the
// original keeps more values in callee-saved registers and materialises the constant zero
// component of the direction vector on the stack) as well as the action lookup loop using the
// index directly for the element address where this build keeps a separate offset variable.
void DungeonRotateTagWaterChemical::calc_() {
    auto* actor = mActor;
    auto* child = getCurrentChild();

    if (auto* chem = actor->getChemicalObject(0)) {
        if (chem->getChemicalState()->mLevel > 0.0f) {
            // The water element is applied: rotate the object towards the element.
            mSlowDownTime = 0.0f;

            const sead::Vector3f chem_pos = chem->getChemicalState()->mPosition;
            sead::Vector3f home;
            actor->getHomePos(&home);
            sead::Vector3f dir(0.0f, chem_pos.y - home.y, chem_pos.z - home.z);
            dir.normalize();
            const f32 dot = dir.dot(sead::Vector3f::ez);

            if (dot > 0.0f) {
                if (isCurrentChild("反時計回り")) {
                    if (dot > *mReverseDotTh_s) {
                        changeToClockwiseChild(getCurrentAngVel(), *mRotRadAccel_s);
                        return;
                    }
                } else if (!isCurrentChild("時計回り")) {
                    changeToClockwiseChild(getCurrentAngVel(), *mRotRadAccel_s);
                    return;
                }
            } else {
                if (isCurrentChild("時計回り")) {
                    if (dot < -*mReverseDotTh_s) {
                        // The action is looked up twice before switching child; only the
                        // angular velocity from the second lookup is used.
                        getCurrentAngVel();
                        changeToCounterClockwiseChild(getCurrentAngVel(), -*mRotRadAccel_s);
                        return;
                    }
                } else if (!isCurrentChild("反時計回り")) {
                    // Same duplicated lookup as above.
                    getCurrentAngVel();
                    changeToCounterClockwiseChild(getCurrentAngVel(), -*mRotRadAccel_s);
                    return;
                }
            }
        } else {
            // The water element is gone: keep rotating until the slowdown timer has elapsed and
            // then let the object slow down.
            const bool elapsed = sead::Mathf::chase(&mSlowDownTime, *mSlowDownTimer_s,
                                                    ksys::VFR::instance()->getDeltaFrame());
            if (!isCurrentChild("減速") && elapsed && !isCurrentChild("待機")) {
                const f32 accel = mRotateDir == RotateDir::Clockwise ? -*mSlowDownRotRadAccel_s :
                                                                       *mSlowDownRotRadAccel_s;
                changeToDecelerateChild(getCurrentAngVel(), accel);
                return;
            }
        }
    }

    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("待機")) {
            mSlowDownTime = 0.0f;
            mRotateDir = RotateDir::None;
            changeChild("待機", nullptr);
        }
    }
}

void DungeonRotateTagWaterChemical::changeToClockwiseChild(f32 ang_vel, f32 ang_accel) {
    mSlowDownTime = 0.0f;
    mRotateDir = RotateDir::Clockwise;

    ksys::act::ai::InlineParamPack params;
    params.addFloat(ang_vel, "DynCurrentAngVel", -1);
    params.addFloat(ang_accel, "DynAngAccel", -1);
    changeChild("時計回り", &params);
}

void DungeonRotateTagWaterChemical::changeToCounterClockwiseChild(f32 ang_vel, f32 ang_accel) {
    mSlowDownTime = 0.0f;
    mRotateDir = RotateDir::CounterClockwise;

    ksys::act::ai::InlineParamPack params;
    params.addFloat(ang_vel, "DynCurrentAngVel", -1);
    params.addFloat(ang_accel, "DynAngAccel", -1);
    changeChild("反時計回り", &params);
}

void DungeonRotateTagWaterChemical::changeToDecelerateChild(f32 ang_vel, f32 ang_accel) {
    mSlowDownTime = 0.0f;

    ksys::act::ai::InlineParamPack params;
    params.addFloat(ang_vel, "DynCurrentAngVel", -1);
    params.addFloat(ang_accel, "DynAngAccel", -1);
    changeChild("減速", &params);
}

}  // namespace uking::ai
