#include "Game/Actor/AI/aiNPCRoam.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {
/// Bit of the NPC's state flags that is set while its roam AI is running.
constexpr u32 cNpcFlagRoaming = 0x200;
}  // namespace

NPCRoam::NPCRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NPCRoam::~NPCRoam() {
#ifdef MATCHING_HACK_NX_CLANG
    // Keeps the complete object destructor from being folded into the base destructor, which
    // would drop the store of this class's vtable pointer.
    asm("");
#endif
}

bool NPCRoam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NPCRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* npc = sead::DynamicCast<act::NPC>(mActor))
        npc->mFlags |= cNpcFlagRoaming;

    // The move child plays the wait animation followed by "Walk" when such an AS exists, and
    // plain "Walk" otherwise.
    mMoveASKeyName.cutOffCopy(mWaitASName_d);
    mMoveASKeyName.copyAt(-1, "Walk");
    if (!mActor->getASList()->hasAS(mMoveASKeyName))
        mMoveASKeyName.copy("Walk");

    changeToMove();
}

void NPCRoam::leave_() {
    if (auto* npc = sead::DynamicCast<act::NPC>(mActor))
        npc->mFlags &= ~cNpcFlagRoaming;
}

// NON_MATCHING: codegen only. The compiler materialises the address of the parameter key string
// after selecting the AS key name instead of before it, so three independent address computations
// are scheduled in a different order. The values computed and passed are identical.
void NPCRoam::calc_() {
    if (isFailed())
        return;

    const sead::Vector3f delta = mActor->getMtx().getTranslation() - *mBasisPos_d;
    if (delta.length() > *mRadius_s * 1.5f) {
        setFailed();
        return;
    }

    if (isCurrentChild("移動")) {
        if (getCurrentChild()->isFinished()) {
            const char* as_name = mActor->getASList()->getCurrentASName(0, 0).getStringTop();
            const bool has_event = mActor->getASList()->invokeSequenceCallback(
                0x16, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0, true);

            ksys::act::ai::InlineParamPack params;
            params.addVec3(mTargetPos, "TargetPos", -1);
            params.addPointer(const_cast<char*>(has_event ? as_name : "Move_End"), "DynASKeyName",
                              ksys::AIDefParamType::String, -1);
            changeChild("減速", &params);
        } else if (getCurrentChild()->isFailed()) {
            setFailed();
        }
        return;
    }

    if (isCurrentChild("減速")) {
        if (!mActor->getASList()->getCurrentASName(0, 0).isEqual("Move_End") || !checkAS(0, 0)) {
            if (!mActor->getASList()->isFrameInRange(0, 0, 0.0f))
                return;
        }
        changeToStandbyChild();
        return;
    }

    if (isCurrentChild("待機")) {
        if (getCurrentChild()->isFinished())
            changeToMove();
    }
}

// NON_MATCHING: codegen only. The same instructions are emitted in a different order: the compiler
// keeps the parameter pack's address in one place across the calls instead of rematerialising it
// for each call, which also changes the register allocation. The behaviour is identical.
void NPCRoam::changeToStandbyChild() {
    const s32 wait_frame =
        *mWaitFrame_s + sead::GlobalRandom::instance()->getU32(*mWaitFrameRand_s);

    ksys::act::ai::InlineParamPack params;
    // As in the original, the wait frame makes a round trip through a float before it is stored.
    params.addInt(static_cast<s32>(static_cast<f32>(wait_frame)), "DynWaitFrame", -1);
    params.addPointer(const_cast<char*>(mWaitASName_d.cstr()), "DynASName",
                      ksys::AIDefParamType::String, -1);
    changeChild("待機", &params);
}

void NPCRoam::loadParams_() {
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mWaitFrameRand_s, "WaitFrameRand");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mWalkDistMin_s, "WalkDistMin");
    getStaticParam(&mWalkDistMax_s, "WalkDistMax");
    getDynamicParam(&mWaitASName_d, "WaitASName");
    getDynamicParam(&mBasisPos_d, "BasisPos");
}

}  // namespace uking::ai
