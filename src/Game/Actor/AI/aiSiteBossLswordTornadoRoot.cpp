#include "Game/Actor/AI/aiSiteBossLswordTornadoRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actAiParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

SiteBossLswordTornadoRoot::SiteBossLswordTornadoRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossLswordTornadoRoot::~SiteBossLswordTornadoRoot() = default;

bool SiteBossLswordTornadoRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossLswordTornadoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* site_boss = sead::DynamicCast<uking::act::SiteBoss>(mActor))
        site_boss->mFlags.resetBit(18);

    changeToMoveChild();
}

// NON_MATCHING: pure codegen difference. The temporary SafeString objects are held in different
// registers and the parts actor list offset is computed in a different order; the calls and the
// message that is sent are identical.
void SiteBossLswordTornadoRoot::leave_() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    auto& parts = enemy->getPartsActorList();
    auto& link = ksys::act::getActorPartsActor(&parts, "SiteBossBigFlameBall0");
    if (!link.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&ksys::act::getActorPartsActor(&parts, "SiteBossBigFlameBall0"),
                            &accessor);
    if (!accessor.isStateSleep()) {
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x08000004),
                                 nullptr, true);
    }
}

bool SiteBossLswordTornadoRoot::isChangeable() const {
    return true;
}

void SiteBossLswordTornadoRoot::changeToMoveChild() {
    mTimer.reset(90.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addVec3(*mDestPos_d, "MoveDstPos", -1);
    pack.addInt(0, "RailIndex", -1);
    pack.addBool(false, "IsReturnHome", -1);
    pack.addBool(false, "IsForceWarp", -1);
    pack.addBool(false, "IsPartsActorTgOn", -1);
    pack.addBool(false, "IsPartsWarpEffectSync", -1);
    changeChild("移動", &pack);
}

void SiteBossLswordTornadoRoot::changeToEmitChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addPointer(nullptr, "AttackActor", ksys::AIDefParamType::BaseProcHandle, -1);
    pack.addBool(false, "IsThrowChildDevice", -1);
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    pack.addPointer(const_cast<char*>("SiteBossBigFlameBall0"), "PartsName",
                    ksys::AIDefParamType::String, -1);
    changeChild("放出", &pack);
}

void SiteBossLswordTornadoRoot::changeToStandbyChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addBool(false, "IsResetEndTime", -1);
    changeChild("待機", &pack);
}

// NON_MATCHING: pure codegen difference. The gravity, move and target-relative directions are
// kept in different registers and stack slots and the compiler schedules the negations and
// normalisations in a different order; the computed values and every call are identical.
void SiteBossLswordTornadoRoot::calc_() {
    auto* cc = getActor()->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    uking::act::getActorRotationMatrix(&mRotationMtx, getActor());

    sead::Vector3f dir = *mTargetPos_d - getActor()->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    if (!isCurrentChild("移動")) {
        uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.16f, sead::Mathf::pi2(),
                                           0.0f);
        uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
    }

    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (isCurrentChild("待機")) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            auto& parts = enemy->getPartsActorList();
            auto& link = ksys::act::getActorPartsActor(&parts, "SiteBossBigFlameBall0");
            if (link.hasProc()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(
                    &ksys::act::getActorPartsActor(&parts, "SiteBossBigFlameBall0"), &accessor);
                if (accessor.isStateSleep() && uking::act::isPlayerFreeToActMaybe())
                    setFinished();
            }
        }
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }

        if (isCurrentChild("火炎渦開始")) {
            changeToEmitChild();
        } else if (isCurrentChild("移動")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addPointer(const_cast<char*>("SiteBossBigFlameBall0"), "PartsName",
                            ksys::AIDefParamType::String, -1);
            changeChild("火炎渦開始", &pack);
        } else if (isCurrentChild("放出")) {
            changeToStandbyChild();
        }
    }
}

void SiteBossLswordTornadoRoot::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mDestPos_d, "DestPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
