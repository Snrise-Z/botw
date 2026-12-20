#include "Game/Actor/AI/aiStalPartNormal.h"

#include <cstring>

#include <prim/seadSafeString.h>

#include "Game/Actor/AI/aiMessageReceiverTargetNotice.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actGiantEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

static constexpr float cFloatEpsilon = 1.1920929e-07f;

// NON_MATCHING: the four static parameter pointers are zeroed in the opposite order (pure
// instruction scheduling difference).
StalPartNormal::StalPartNormal(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mTerritoryArea_s(nullptr), mCatchArea_s(nullptr),
      mWaitTimer_s(nullptr), mTgtOffset_s(nullptr), mRepairPartsSender(*getActor()) {}

// NON_MATCHING: the original inlines MessageReceiverTargetNotice::~MessageReceiverTargetNotice()
// into this destructor; that destructor is defined out of line, so this one calls it instead.
// Codegen only.
StalPartNormal::~StalPartNormal() = default;

bool StalPartNormal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StalPartNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = getActor()->getMainBody()) {
        mDeactivationWasEnabled = !body->hasFlag(ksys::phys::RigidBody::Flag::DeactivationDisabled);
        body->clearDeactivationDisabled(false);
    }

    mTimer.reset(0.0f, 0.0f);

    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle))
        resetLinkIfPartSlotFilled();
    else
        mPartLink.reset();

    if (mPartLink.hasProc()) {
        uking::act::setPhysicsGroupHandlerFromProcLink(getActor(), &mPartLink);
        changeToNotice();
    } else if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle)) {
        uking::act::restorePhysicsGroupHandler(getActor());
        mPartLink.reset();
        changeChild("待機", nullptr);
    } else {
        mPartLink.reset();
        changeChild("行動禁止", nullptr);
    }

    ksys::act::enableAttClient(getActor(), "UsePick");
    ksys::act::enableAttClient(getActor(), "NoticeDo");
    ksys::act::enableAttClient(getActor(), "NameBalloon");
}

void StalPartNormal::leave_() {
    uking::act::restorePhysicsGroupHandler(getActor());

    if (auto* body = getActor()->getMainBody())
        body->clearDeactivationDisabled(mDeactivationWasEnabled);

    ksys::act::enableAttClient(getActor(), "UsePick");
    ksys::act::enableAttClient(getActor(), "NoticeDo");
    ksys::act::enableAttClient(getActor(), "NameBalloon");
}

// NON_MATCHING: clang duplicates the shared "return false" block at each early return instead of
// branching to a single one (pure block layout difference).
bool StalPartNormal::handleMessage_(const ksys::Message& message) {
    if (mTimer.value > cFloatEpsilon)
        return false;

    if (mTargetNotice.mReceived)
        return false;

    if (isCurrentChild("行動禁止"))
        return false;

    if (!(mTargetNotice.receive(message) & 1))
        return false;

    if (mPartLink == mTargetNotice.getTargetLink()) {
        uking::act::MessageReceiverLink& receiver = mTargetNotice;
        receiver.mReceived = false;
        receiver.mLink.reset();
        receiver.resetPayload();
    }

    return true;
}

void StalPartNormal::loadParams_() {
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mCatchArea_s, "CatchArea");
    getStaticParam(&mWaitTimer_s, "WaitTimer");
    getStaticParam(&mTgtOffset_s, "TgtOffset");
}

// NON_MATCHING: the original also evaluates getStalHeadPartsActorName() in the non-giant branch
// even though its result is unused; clang does not emit that dead call (pure codegen).
void StalPartNormal::resetLinkIfPartSlotFilled() {
    if (!mPartLink.hasProcInCalcState())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mPartLink, &accessor);

    const char* parts_name = sead::IsDerivedFrom<uking::act::GiantEnemy>(getActor()) ?
                                 uking::act::getStalHeadPartsActorName() :
                                 uking::act::getStalLeftArmPartsActorName();

    sead::SafeString name(parts_name);

    if (uking::act::Enemy::hasEnemyPartsActorMaybe(accessor, &name)) {
        uking::act::restorePhysicsGroupHandler(getActor());
        mPartLink.reset();
    }
}

// NON_MATCHING: clang assigns the matrix-vector multiply operands to different registers
// (identical instructions and control flow).
void StalPartNormal::changeToNotice() {
    changeToChild("気づき");
}

// NON_MATCHING: clang assigns the matrix-vector multiply operands to different registers
// (identical instructions and control flow).
void StalPartNormal::changeToMoveChild() {
    if (isCurrentChild("待機")) {
        changeToNotice();
        return;
    }

    changeToChild("移動");
}

// NON_MATCHING: clang assigns the matrix-vector multiply operands to different registers
// (identical instructions and control flow).
void StalPartNormal::changeToJumpChild() {
    changeToChild("ジャンプ");
}

// NON_MATCHING: pure codegen differences: register allocation, stack frame layout and instruction
// scheduling; the original also evaluates the part matrix's translation before the transform even
// though that result is unused.
void StalPartNormal::calc_() {
    auto* current = getCurrentChild();
    auto* actor = getActor();

    if (mTimer.value > cFloatEpsilon)
        mTimer.update();
    resetLinkIfPartSlotFilled();

    if (mTargetNotice.mReceived) {
        if (current->isChangeable()) {
            if (mTargetNotice.getTargetLink().hasProc()) {
                if (!mPartLink.hasProc()) {
                    mPartLink = mTargetNotice.getTargetLink();
                    uking::act::setPhysicsGroupHandlerFromProcLink(actor, &mPartLink);
                    mIsInHyruleCastleArea = false;
                    if (std::strcmp(actor->getName().cstr(), "Enemy_Giant_Bone_Eye") == 0)
                        mIsInHyruleCastleArea = ksys::gdt::getFlag_IsInHyruleCastleArea();
                } else if (mPartLink != mTargetNotice.getTargetLink()) {
                    ksys::act::BaseProcLink targetLink;
                    targetLink = mTargetNotice.getTargetLink();
                    ksys::act::ActorLinkConstDataAccess targetAccessor;
                    ksys::act::ActorLinkConstDataAccess partAccessor;
                    ksys::act::acquireActor(&targetLink, &targetAccessor);
                    ksys::act::acquireActor(&mPartLink, &partAccessor);

                    const sead::Vector3f actorPos = actor->getMtx().getTranslation();
                    const sead::Vector3f targetPos = targetAccessor.getActorMtx().getTranslation();
                    const sead::Vector3f partPos = partAccessor.getActorMtx().getTranslation();

                    if ((targetPos - actorPos).squaredLength() <
                        (partPos - actorPos).squaredLength()) {
                        mPartLink = targetLink;
                        uking::act::setPhysicsGroupHandlerFromProcLink(actor, &mPartLink);
                    }
                }

                if (isCurrentChild("待機")) {
                    uking::act::MessageReceiverLink& receiver = mTargetNotice;
                    receiver.mReceived = false;
                    receiver.mLink.reset();
                    receiver.resetPayload();
                    changeToMoveChild();
                    return;
                }
            }
        }

        uking::act::MessageReceiverLink& receiver = mTargetNotice;
        receiver.mReceived = false;
        receiver.mLink.reset();
        receiver.resetPayload();
    }

    if (!mPartLink.hasProc()) {
        ksys::act::enableAttClient(actor, "UsePick");
        ksys::act::enableAttClient(actor, "NoticeDo");
        ksys::act::enableAttClient(actor, "NameBalloon");
    }

    if (current->isFinished() || current->isFailed()) {
        if (isCurrentChild("気づき")) {
            if (mPartLink.hasProc()) {
                changeToMoveChild();
                return;
            }
            resetToWaitChild();
            return;
        }

        if (isCurrentChild("行動禁止")) {
            resetToWaitChild();
            return;
        }

        if (isCurrentChild("移動") && current->isFailed() && mPartLink.hasProc())
            changeToJumpChild();
        else if (mPartLink.hasProc())
            changeToMoveChild();
        else {
            resetToWaitChild();
            return;
        }
    }

    if (!isCurrentChild("移動") && !isCurrentChild("気づき") && !isCurrentChild("ジャンプ"))
        return;

    if (!mPartLink.hasProc()) {
        resetToWaitChild();
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mPartLink, &accessor);

    const sead::Vector3f targetPos = accessor.getActorMtx() * *mTgtOffset_s;

    if (mTimer.value <= cFloatEpsilon) {
        const sead::Vector3f actorPos = actor->getMtx().getTranslation();
        f32 catchArea = *mCatchArea_s;

        const f32 dx = targetPos.x - actorPos.x;
        const f32 dz = targetPos.z - actorPos.z;
        if (dx * dx + dz * dz < catchArea * catchArea) {
            f32 upperBound = catchArea;
            f32 lowerBound = -catchArea;

            sead::Vector3f aabbMin;
            sead::Vector3f aabbMax;
            if (ksys::act::acc::getAabb(accessor, &aabbMin, &aabbMax)) {
                const f32 height = aabbMax.y - aabbMin.y;

                f32 bound = height * (actor->getInWater() ? 0.9f : 0.45f);
                if (bound > upperBound)
                    upperBound = bound;

                bound = height * (mIsInHyruleCastleArea ? -4.0f : -0.3f);
                if (bound > lowerBound)
                    lowerBound = bound;
            }

            const f32 dy = actorPos.y - targetPos.y;
            if (lowerBound <= dy && dy <= upperBound) {
                mRepairPartsSender.mProcLink.mLock.lock();
                mRepairPartsSender.mProcLink.mLink.acquire(actor, false);
                mRepairPartsSender.mProcLink.mLock.unlock();

                if (accessor.isStateCalc()) {
                    mRepairPartsSender.sendMessage(*accessor.getMessageTransceiverId(), true);
                    mTimer.reset(*mWaitTimer_s);
                    ksys::act::disableAttClient(actor, "UsePick");
                    ksys::act::disableAttClient(actor, "NoticeDo");
                    ksys::act::disableAttClient(actor, "NameBalloon");
                }
                current->setDynamicParam(targetPos, "TargetPos");
                return;
            }
        }

        ksys::act::enableAttClient(actor, "UsePick");
        ksys::act::enableAttClient(actor, "NoticeDo");
        ksys::act::enableAttClient(actor, "NameBalloon");
    }

    current->setDynamicParam(targetPos, "TargetPos");
}

}  // namespace uking::ai
