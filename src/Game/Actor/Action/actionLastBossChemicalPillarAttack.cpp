#include "Game/Actor/Action/actionLastBossChemicalPillarAttack.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {
/// Sent to an iron pile to make it drop onto the boss.
constexpr u32 cPlaceIronPileMessageType = 0x0800005b;
}  // namespace

LastBossChemicalPillarAttack::LastBossChemicalPillarAttack(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

LastBossChemicalPillarAttack::~LastBossChemicalPillarAttack() = default;

// NON_MATCHING: the last damage type comparison is turned into a conditional select instead of a
// compare-and-branch chain, and the early return is emitted as its own block instead of falling
// into the shared false-return block. The compared damage types are identical.
bool LastBossChemicalPillarAttack::isChangeable() const {
    auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
    if (!damage_mgr)
        return false;

    // The action may be interrupted while the actor is in one of these damage states.
    return damage_mgr->getDamageType() == 0x9 || damage_mgr->getDamageType() == 0xa ||
           damage_mgr->getDamageType() == 0x16;
}

bool LastBossChemicalPillarAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the stores that reset the wait timer are emitted in a different order (the
// time rate before the value pair); the stored values are identical.
void LastBossChemicalPillarAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mPillarCount = 0;
    mCreateIntervalTimer.reset(*mCreateInterval_s);
    playAS("Chemical_Attack", true, 0, 0, -1.0f);
    mLastIronPileIndex = -1;
    mIsGuarding = false;
    mIsEnding = false;
    mWaitTimer.reset(300.0f);
}

// NON_MATCHING: local variables are given different stack slots, the loads, negations and
// normalisations inside the rotation matrix update are scheduled differently, and one float
// comparison is encoded as an equivalent conditional branch. The calls, their order and the
// control flow match.
void LastBossChemicalPillarAttack::calc_() {
    if (isFinishedAS(0, 0)) {
        if (mIsEnding) {
            setFinished();
            return;
        }

        // Resume the attack once the guard shock animation has played.
        if (mIsGuarding) {
            mIsGuarding = false;
            playAS("Chemical_Attack", false, 0, 0, -1.0f);
        }
        return;
    }

    auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
    if (damage_mgr && damage_mgr->getDamageType() == 0xc) {
        mIsGuarding = true;
        ksys::xlink::xlinkSearchAndEmit(mActor, "ShieldDamage", ksys::xlink::SearchType::Both,
                                        nullptr);
        playAS("GuardShock", false, 0, 0, -1.0f);
    }

    mCreateIntervalTimer.update();
    if (mCreateIntervalTimer.value <= sead::Mathf::epsilon()) {
        mWaitTimer.update();
        if (static_cast<u32>(mPillarCount) < NumIronPiles &&
            mWaitTimer.value > sead::Mathf::epsilon()) {
            const s32 index = getNextIronPileIndex();
            if (static_cast<u32>(index) < NumIronPiles) {
                ksys::act::ActorLinkConstDataAccess accessor;
                acquireIronPileActor(index, &accessor);
                mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                         cPlaceIronPileMessageType, nullptr, true);
            }

            ++mPillarCount;
            mCreateIntervalTimer.reset(*mCreateInterval_s);
            mWaitTimer.reset(120.0f);
        } else if (hasNoActiveIronPile() || mWaitTimer.value <= sead::Mathf::epsilon()) {
            // Either the player got rid of the pillars or the wait time ran out.
            if (mIsEnding || mIsGuarding)
                return;

            mIsEnding = true;
            playAS("Chemical_Attack_End", true, 0, 0, -1.0f);
            return;
        }
    }

    {
        ksys::act::ActorLinkConstDataAccess player_accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&player_accessor);
        if (uking::act::checkActorAnyElementState(player_accessor, 0x18)) {
            // The player is in an element state that ends the attack: no more pillars.
            if (!mIsGuarding) {
                mIsEnding = true;
                playAS("Chemical_Attack_End", true, 0, 0, -1.0f);
            }
            mPillarCount = NumIronPiles;
            return;
        }
    }

    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    cc->setVelocity(sead::Vector3f::zero);

    // Face away from gravity.
    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    uking::act::getActorRotationMatrix(&mRotationMatrix, mActor);

    sead::Vector3f dir = uking::act::getPlayerPosition() - mActor->getMtx().getTranslation();
    dir.normalize();
    ksys::util::projectOnPlane(&dir, dir, up);

    uking::act::rotateMatrixTowardsDir(&mRotationMatrix, dir, up, true, 0.16f, sead::Mathf::pi2(),
                                       0.0f);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMatrix, cc);
}

bool LastBossChemicalPillarAttack::hasNoActiveIronPile() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return true;

    auto* parts = enemy->getPartsActorList();
    for (u32 i = 0; i < NumIronPiles; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        if (!ksys::act::getActorPartsActor(parts, name).hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &accessor);
        if (accessor.isStateCalc() && !accessor.isMagneGrabbed())
            return false;
    }

    return true;
}

void LastBossChemicalPillarAttack::leave_() {
    ksys::act::ai::Action::leave_();
}

void LastBossChemicalPillarAttack::loadParams_() {
    getStaticParam(&mPillarNum_s, "PillarNum");
    getStaticParam(&mAttackEndWait_s, "AttackEndWait");
    getStaticParam(&mCreateInterval_s, "CreateInterval");
    getStaticParam(&mPillarYOffset_s, "PillarYOffset");
}

// NON_MATCHING: the callee-saved registers that hold the actor and the part index are swapped.
void LastBossChemicalPillarAttack::acquireIronPileActor(
    s32 index, ksys::act::ActorLinkConstDataAccess* accessor) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    auto* parts = enemy->getPartsActorList();
    const sead::FormatFixedSafeString<64> name("IronPile%d", index);
    if (!ksys::act::getActorPartsActor(parts, name).hasProc())
        return;

    ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), accessor);
}

// NON_MATCHING: the early return value is moved into the shared return variable instead of being
// returned directly.
s32 LastBossChemicalPillarAttack::getNextIronPileIndex() {
    const s32 start_index = mPillarCount;
    if (mLastIronPileIndex != -1)
        return start_index - (start_index <= mLastIronPileIndex);

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return start_index;

    auto* parts = enemy->getPartsActorList();
    for (u32 i = u32(start_index); i < NumIronPiles; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        if (!ksys::act::getActorPartsActor(parts, name).hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &accessor);
        if (!accessor.isMagneGrabbed())
            continue;

        // The pile has to be within 4 m of the boss to be dropped on it.
        const sead::Vector3f pile_pos = accessor.getActorMtx().getTranslation();
        const sead::Vector3f dir = pile_pos - mActor->getMtx().getTranslation();
        if (dir.squaredLength() <= 16.0f) {
            mLastIronPileIndex = s32(i);
            return i;
        }
    }

    return start_index;
}

}  // namespace uking::action
