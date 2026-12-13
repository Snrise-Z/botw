#include "Game/Actor/AI/behaviorGiantDownReaction.h"

#include <prim/seadFormatPrint.h>

#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actRagdollHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"
#include "KingSystem/Physics/Ragdoll/physRagdollRigidBody.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace sead {

// The decompiled sead library only declares PrintFormatter::operator, but the game inlines it.
// Provide the definition so that the original code generation can be reproduced.
inline PrintFormatter &PrintFormatter::operator,(u32 value) {
    char buf[0x40];
    if (proceedToFormatMark_(buf))
        out(value, buf[0] == 0 ? nullptr : buf, mPrintOutput);
    return *this;
}

}  // namespace sead

namespace uking::behavior {

namespace {
/// The actor is considered to be lying down once its up axis is tilted past this value.
constexpr f32 cDownUpAxisY = 0.70710678f;
}  // namespace

GiantDownReaction::GiantDownReaction(const InitArg& arg) : Behavior(arg) {}

GiantDownReaction::~GiantDownReaction() {
    // Explicitly destroy the string members; the compiler otherwise elides the vtable pointer
    // update that the original destructor performs.
    mDownCheckRagdollRbName.~SafeStringBase();
}

bool GiantDownReaction::init_(sead::Heap* heap) {
    return true;
}

void GiantDownReaction::enter() {
    mIsDown = false;
    mIntervalTimer = -1.0f;
}

// NON_MATCHING: the compiler folds the address of mIsDown into the member access instead of
// materialising it once, so the function is a few bytes smaller; the logic is identical.
void GiantDownReaction::calc() {
    if (mIntervalTimer > 0.0f)
        ksys::Timer::update(&mIntervalTimer, -1.0f);

    auto* actor = sead::DynamicCast<uking::act::DynamicActor>(mActor);
    if (actor == nullptr)
        return;

    sead::Matrix34f mtx;
    if (actor->mRagdollHelper != nullptr)
        uking::act::getRagdollBoneMtxAlignedToGround(actor->mRagdollHelper, &mtx,
                                                     mDownCheckRagdollRbName);
    else
        mtx = actor->getMtx();

    const f32 up_axis_y = mtx.m[1][1];

    auto* ragdoll = actor->getPhysicsField70();
    sead::Vector3f contact_pos;

    bool down = false;
    for (s32 i = 0; i < 3; ++i) {
        auto* body = ragdoll->getBoneRigidBodyByName(mGroundCheckRagdollRbName[i]);
        if (body != nullptr &&
            body->getContactPoint(nullptr, &contact_pos, nullptr, nullptr, nullptr, nullptr)) {
            down = true;
            break;
        }
    }

    if (!down) {
        mIsDown = false;
        return;
    }

    if (up_axis_y >= cDownUpAxisY) {
        mIsDown = false;
        return;
    }

    if (mIsDown || mIntervalTimer > 0.0f)
        return;

    mIsDown = true;
    mIntervalTimer = static_cast<f32>(*mIntervalTime);
    ksys::xlink::xlinkSearchAndEmit(actor, "Down", ksys::xlink::SearchType::Both, nullptr);
}

void GiantDownReaction::leave() {}

// NON_MATCHING: sead only declares sead::PrintFormatter::operator, (the game inlines it), so the
// definition is provided above; the inlined formatting buffer makes our stack frame a little
// larger, but the logic is identical.
void GiantDownReaction::loadParams() {
    getS32(&mIntervalTime, "IntervalTime");
    getString(&mDownCheckRagdollRbName, "DownCheckRagdollRbName");

    for (u32 i = 0; i < 3; ++i) {
        sead::FixedSafeString<32> name;
        sead::StringCutOffPrintFormatter formatter(&name);
        formatter << "GroundCheckRagdollRbName%d", i;
        formatter.flush();
        getString(&mGroundCheckRagdollRbName[i], name);
    }
}

}  // namespace uking::behavior
