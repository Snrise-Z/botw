#include "Game/Actor/Action/actionGanonChemicalPillarAttack.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {
constexpr u32 cBasicMessageType = 0x08000004;
constexpr f32 cPileWaitTime = 120.0f;
}  // namespace

GanonChemicalPillarAttack::GanonChemicalPillarAttack(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

GanonChemicalPillarAttack::~GanonChemicalPillarAttack() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy || !mPillarNum_s)
        return;

    auto* parts = enemy->getPartsActorList();
    for (s32 i = 0; i <= *mPillarNum_s; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        if (ksys::act::getActorPartsActor(parts, name).hasProc()) {
            ksys::act::ActorLinkConstDataAccess pile;
            ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &pile);
            pile.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        }
        ksys::act::removeActorPartsActorRef(parts, name);
    }
}

// NON_MATCHING: Clang writes the base pack vptr before Buffer::clear and the derived vptr
// afterwards, instead of just the derived vptr before the call. Only the buffer is cleared.
bool GanonChemicalPillarAttack::init_(sead::Heap* heap) {
    if (uking::ai::isActorSpawnBlocked())
        return true;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return true;

    uking::act::ActorInstParams params;
    params->add(sead::SafeString("Normal"), "DropTable");
    params->add(false, "EnableRevival");
    params->add(false, "IsFixedPlace");
    params->add(true, "IsInGround");
    params->add(*mAttackPower_s, "AttackPower");
    params->add(*mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    params->add(*mAtMinPower_s, "AtMinDamage");
    params->add(0, "AddAtkPower");
    params->add(mCreateActorName_s, "ActorName");

    // Reserve an extra pile so the player can keep holding one with Magnesis.
    auto* parts = enemy->getPartsActorList();
    for (s32 i = 0; i <= *mPillarNum_s; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        ksys::act::addActorPartsActorRef(parts, name, heap);
        auto* pile = ksys::act::ActorCreator::instance()->createActor(
            "GanonIronPile", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true,
            false);
        if (pile) {
            pile->clearFadeInCreate();
            ksys::act::setActorPartsActor(parts, name, pile);
        }
    }
    return true;
}

// NON_MATCHING: the two initial flag stores are reversed, the message type occupies another
// stack slot and the pillar timer is stored together with the nearby pile index, not the wait
// timer.
void GanonChemicalPillarAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mIgnitionTimer.reset(0.0f);
    mPlacingPiles = true;
    mFirstFrame = true;
    mPillarsTriggered = false;
    mPlacedCount = 0;
    mGrabbedPileIndex = -1;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    auto* parts = enemy->getPartsActorList();
    for (s32 i = 0; i <= *mPillarNum_s; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        if (!ksys::act::getActorPartsActor(parts, name).hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess pile;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &pile);
        if (pile.isMagneGrabbed())
            mGrabbedPileIndex = i;
        else
            enemy->sendMessageMaybe(*pile.getMessageTransceiverId(), cBasicMessageType, nullptr,
                                    true);
    }

    if (!mCreatePileASName_s.isEmpty())
        playAS(mCreatePileASName_s.cstr(), false, 0, 0, -1.0f);
    else if (!mWaitASName_s.isEmpty())
        playAS(mWaitASName_s.cstr(), false, 0, 0, -1.0f);

    mInitialTargetPos = *mTargetPos_d;
    mPillarIndex = 0;
    mPillarCount = *mPillarNum_s + (mGrabbedPileIndex != -1);
    mPillarTimer = 0.0f;
    mWaitTimer = cPileWaitTime;
    mNearbyGrabbedPileIndex = -1;
    mFlags.set(Flag::Changeable);
}

void GanonChemicalPillarAttack::leave_() {
    uking::ai::clearBoneControlLookAtPosFlag10Maybe(mActor);
}

void GanonChemicalPillarAttack::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMinPower_s, "AtMinPower");
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mPillarNum_s, "PillarNum");
    getStaticParam(&mPillarInterval_s, "PillarInterval");
    getStaticParam(&mPillarOffset_s, "PillarOffset");
    getStaticParam(&mAppearPosDist_s, "AppearPosDist");
    getStaticParam(&mAppearPosHeight_s, "AppearPosHeight");
    getStaticParam(&mIgnitionInterval_s, "IgnitionInterval");
    getStaticParam(&mPileScale_s, "PileScale");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mWaitASName_s, "WaitASName");
    getStaticParam(&mCreatePileASName_s, "CreatePileASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GanonChemicalPillarAttack::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the cached-index path shares the final move to the return register with the
// search paths, changing the order in which the saved registers are restored.
s32 GanonChemicalPillarAttack::getNextPileIndex() {
    const s32 start = mPillarIndex;
    if (mNearbyGrabbedPileIndex != -1)
        return start - (start <= mNearbyGrabbedPileIndex);

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return start;
    auto* parts = enemy->getPartsActorList();
    for (u32 i = u32(start); i < NumIronPiles; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        if (!ksys::act::getActorPartsActor(parts, name).hasProc())
            continue;
        ksys::act::ActorLinkConstDataAccess pile;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &pile);
        if (!pile.isMagneGrabbed())
            continue;
        const auto delta = pile.getActorMtx().getTranslation() - mActor->getMtx().getTranslation();
        if (delta.squaredLength() <= sead::Mathf::square(4.0f)) {
            mNearbyGrabbedPileIndex = s32(i);
            return s32(i);
        }
    }
    return start;
}

bool GanonChemicalPillarAttack::areAllPilesDone() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return true;
    auto* parts = enemy->getPartsActorList();
    for (u32 i = 0; i < NumIronPiles; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        if (!ksys::act::getActorPartsActor(parts, name).hasProc())
            continue;
        ksys::act::ActorLinkConstDataAccess pile;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &pile);
        if (pile.isStateCalc() && !pile.isMagneGrabbed())
            return false;
    }
    return true;
}

void GanonChemicalPillarAttack::acquirePileActor(s32 index,
                                                 ksys::act::ActorLinkConstDataAccess* accessor) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;
    const sead::FormatFixedSafeString<64> name("IronPile%d", index);
    auto* parts = enemy->getPartsActorList();
    if (ksys::act::getActorPartsActor(parts, name).hasProc())
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), accessor);
}

}  // namespace uking::action
