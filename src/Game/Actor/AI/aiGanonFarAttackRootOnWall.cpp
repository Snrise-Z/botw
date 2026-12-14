#include "Game/Actor/AI/aiGanonFarAttackRootOnWall.h"

#include <prim/seadSafeString.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actLastBoss.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GanonFarAttackRootOnWall::GanonFarAttackRootOnWall(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonFarAttackRootOnWall::~GanonFarAttackRootOnWall() = default;

bool GanonFarAttackRootOnWall::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonFarAttackRootOnWall::enter_(ksys::act::ai::InlineParamPack* params) {
    mLightningStrikeCount = 0;
    selectAttackChild();
}

void GanonFarAttackRootOnWall::leave_() {
    notifyIronPileParts();
}

// NON_MATCHING: register allocation, instruction scheduling and an equivalent expression for the
// total weight differ; the selected attack, weights and branch order are identical.
void GanonFarAttackRootOnWall::selectAttackChild() {
    const AttackType current = mAttackType;

    // Elemental attacks and the beam attack are mutually exclusive: the beam is only offered
    // once the fight has moved on to its second half.
    bool eLightning = current != AttackType::Lightning;
    bool eTornado = current != AttackType::Tornado;
    bool eIcePillar = current != AttackType::IcePillar;
    bool eGale = current != AttackType::Gale;
    bool eBeam = current != AttackType::Beam;
    auto* last_boss = sead::DynamicCast<uking::act::LastBoss>(mActor);
    if (last_boss && last_boss->mStateFlags.isOnBit(1)) {
        eLightning = false;
        eTornado = false;
        eIcePillar = false;
        eGale = false;
    } else {
        eBeam = false;
    }

    // Each attack is equally likely, except the one that is already active: it is skipped so
    // that the same attack is not picked twice in a row.
    const s32 total = 10 * ((current != AttackType::Bow) + (current != AttackType::Spear) +
                            (current != AttackType::FlameBall) + eBeam + eGale + eIcePillar +
                            eTornado + eLightning);
    const s32 r = sead::GlobalRandom::instance()->getU32(total);

    const s32 wBow = current != AttackType::Bow ? 10 : 0;
    const s32 wSpear = current != AttackType::Spear ? 10 : 0;
    const s32 wFlameBall = current != AttackType::FlameBall ? 10 : 0;
    const s32 wLightning = eLightning ? 10 : 0;
    const s32 wTornado = eTornado ? 10 : 0;
    const s32 wIcePillar = eIcePillar ? 10 : 0;
    const s32 wGale = eGale ? 10 : 0;

    if (r < wBow) {
        mAttackType = AttackType::Bow;
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("弓矢攻撃", &params);
        return;
    }

    if (r < wBow + wSpear) {
        changeToThrowSpearChild();
        return;
    }

    if (r < wBow + wSpear + wFlameBall) {
        changeToFlameBallChild();
        return;
    }

    if (r < wBow + wSpear + wFlameBall + wLightning) {
        changeToLightningStrike();
        return;
    }

    if (r < wBow + wSpear + wFlameBall + wLightning + wTornado) {
        changeToTornadoChild();
        return;
    }

    if (r < wBow + wSpear + wFlameBall + wLightning + wTornado + wIcePillar) {
        changeToIcePillarChild();
        return;
    }

    if (r < wBow + wSpear + wFlameBall + wLightning + wTornado + wIcePillar + wGale) {
        mAttackType = AttackType::Gale;
        ksys::act::ai::InlineParamPack params;
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("疾風弾", &params);
        return;
    }

    mAttackType = AttackType::Beam;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("ビーム攻撃", &params);
}

// NON_MATCHING: register allocation and instruction scheduling differ; the target vector is
// selected with a branch rather than a conditional select.
void GanonFarAttackRootOnWall::calc_() {
    const bool waitingAfterLightning = isCurrentChild("落雷後待機");
    getCurrentChild()->setDynamicParam(waitingAfterLightning ? *mViewPos_d : *mTargetPos_d,
                                       "TargetPos");

    if (isAnyIronPileMagneGrabbed() && getCurrentChild()) {
        auto* child = getCurrentChild();
        // After a lightning strike, wait for a while before striking again; the wait can be
        // interrupted to chain a second and third strike.
        if (child->isFinished() || child->isFailed()) {
            if (isCurrentChild("落雷")) {
                ksys::act::ai::InlineParamPack params;
                params.addVec3(*mViewPos_d, "TargetPos", -1);
                changeChild("落雷後待機", &params);
                return;
            }

            if (isCurrentChild("落雷後待機") && mLightningStrikeCount <= 2) {
                changeToLightningStrike();
                return;
            }
        }
    }

    if (getCurrentChild()) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            setFinished();
    }
}

bool GanonFarAttackRootOnWall::isFinished() const {
    if (getCurrentChild()) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            if (!isCurrentChild("落雷") && !isCurrentChild("落雷後待機"))
                return true;
        }
    }

    return ksys::act::ai::Ai::isFinished();
}

void GanonFarAttackRootOnWall::changeToThrowSpearChild() {
    mAttackType = AttackType::Spear;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mViewPos_d, "ViewPos", -1);
    changeChild("槍投げ", &params);
}

void GanonFarAttackRootOnWall::changeToFlameBallChild() {
    mAttackType = AttackType::FlameBall;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mViewPos_d, "ViewPos", -1);
    changeChild("火球", &params);
}

void GanonFarAttackRootOnWall::changeToTornadoChild() {
    mAttackType = AttackType::Tornado;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mViewPos_d, "ViewPos", -1);
    changeChild("竜巻", &params);
}

void GanonFarAttackRootOnWall::changeToIcePillarChild() {
    mAttackType = AttackType::IcePillar;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mViewPos_d, "ViewPos", -1);
    changeChild("氷柱", &params);
}

void GanonFarAttackRootOnWall::changeToLightningStrike() {
    mAttackType = AttackType::Lightning;
    ++mLightningStrikeCount;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    params.addVec3(*mViewPos_d, "ViewPos", -1);
    changeChild("落雷", &params);
}

// NON_MATCHING: register allocation and the loop induction variable lowering differ.
bool GanonFarAttackRootOnWall::isAnyIronPileMagneGrabbed() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return false;

    const s32 max = *mPillarMax_s;
    if (max < 0)
        return false;

    auto& parts = enemy->getPartsActorList();
    for (s32 i = 0; i <= max; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        if (!ksys::act::getActorPartsActor(&parts, name).hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(&parts, name), &accessor);
        if (accessor.isMagneGrabbed())
            return true;
    }

    return false;
}

// NON_MATCHING: register allocation differs and the message type argument is given a different
// stack slot.
void GanonFarAttackRootOnWall::notifyIronPileParts() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const s32 max = *mPillarMax_s;
    if (max < 0)
        return;

    auto& parts = enemy->getPartsActorList();
    for (s32 i = 0; i <= max; ++i) {
        const sead::FormatFixedSafeString<64> name("IronPile%d", i);
        if (!ksys::act::getActorPartsActor(&parts, name).hasProc())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(&parts, name), &accessor);
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08000004),
                                 nullptr, true);
    }
}

void GanonFarAttackRootOnWall::loadParams_() {
    getStaticParam(&mPillarMax_s, "PillarMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mViewPos_d, "ViewPos");
}

}  // namespace uking::ai
