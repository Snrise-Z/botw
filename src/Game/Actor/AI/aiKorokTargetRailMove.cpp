#include "Game/Actor/AI/aiKorokTargetRailMove.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

KorokTargetRailMove::KorokTargetRailMove(const InitArg& arg) : KorokRailMove(arg) {}

KorokTargetRailMove::~KorokTargetRailMove() = default;

bool KorokTargetRailMove::init_(sead::Heap* heap) {
    return KorokRailMove::init_(heap);
}

inline void KorokTargetRailMove::hideTarget(bool stop) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    auto* main_body = mActor->getMainBody();
    auto* tgt_body = mActor->getTgtBody();
    if (main_body && tgt_body) {
        main_body->setContactAll();
        main_body->disableContactLayer(ksys::phys::ContactLayer::EntityGround);
        main_body->disableContactLayer(ksys::phys::ContactLayer::EntityGroundSmooth);
        main_body->disableContactLayer(ksys::phys::ContactLayer::EntityGroundRough);
        main_body->setExcludeFromRayCasts();
        tgt_body->setContactAll();
        tgt_body->setExcludeFromRayCasts();
        if (stop)
            main_body->setLinearVelocity(sead::Vector3f::zero);
    }
}

inline void KorokTargetRailMove::enableTargetContacts() {
    auto* main_body = mActor->getMainBody();
    auto* tgt_body = mActor->getTgtBody();
    if (main_body && tgt_body) {
        main_body->setContactNone();
        main_body->resetExcludeFromRayCasts();
        tgt_body->setContactNone();
        tgt_body->resetExcludeFromRayCasts();
    }
}

void KorokTargetRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->emitBasicSigOff();
    if (ksys::map::findLinkedRail(mActor, 0)) {
        mHasRail = true;
        KorokRailMove::enter_(params);
    } else {
        changeChild("完全停止");
    }

    mRotSpd.value = *mRotSpd_s;
    mRotSpd.prev_value = *mRotSpd_s;
    act::getActorRotationMatrix(&mRotationMtx, mActor);
    if (*mIsNoAppearEffect_m) {
        mState = State::Visible;
        mHasAppeared = true;
    } else {
        mState = State::Hidden;
        hideTarget(false);
        mHasAppeared = false;
    }
    mStateFrame = 0;
    mIsActive = true;
    mStopFrame = -1.0f;
}

void KorokTargetRailMove::calc_() {
    calcFacePlayerAndRailMove();
    if (auto* damage_mgr = act::getDamageMgrDerived(mActor)) {
        const s32 damage_type = damage_mgr->getDamageType();
        if (damage_type == 30 || damage_type == 31)
            mIsHit = true;
    }
    updateAppearVanish();
}

void KorokTargetRailMove::calcFacePlayerAndRailMove() {
    mRotSpd.updateStats();
    auto dir = act::getPlayerPosition() - mActor->getMtx().getTranslation();
    if (auto* body = mActor->getMainBody()) {
        act::getActorRotationMatrix(&mRotationMtx, mActor);
        dir.normalize();
        act::rotateMatrixTowardsDir(&mRotationMtx, dir, sead::Vector3f::ey, true, 0.16f,
                                    mRotSpd.value, mRotSpd.value / 10.0f);
        act::setRigidBodyRotationFromMtx33(&mRotationMtx, body);
    }

    if (mHasRail && mIsActive) {
        KorokRailMove::calc_();
        if (isCurrentChild("停止"))
            mStopFrame = mStopFrame == -1.0f ? 1.0f : mStopFrame + 1.0f;
        else
            mStopFrame = -1.0f;
    }
}

void KorokTargetRailMove::updateAppearVanish() {
    using ksys::act::Actor;
    using ksys::xlink::SearchType;
    using ksys::xlink::xlinkSearchAndEmit;

    if (mIsHit) {
        mActor->emitBasicSigOn();
        return;
    }

    if (!mIsActive) {
        if (!mActor->checkBasicSig())
            return;
        if (mState != State::Hidden) {
            mActor->getActorFlags2().reset(Actor::ActorFlag2::Invisible);
            xlinkSearchAndEmit(mActor, "Appear", SearchType::Both, &mEffect);
            enableTargetContacts();
        }
        if (mHasRail) {
            if (mStopFrame > -1.0f)
                changeToStop(getCurrentRailPointWaitFrame() - mStopFrame);
            else if (isRailBezier())
                changeToMove();
            else
                changeToMoveToStopPoint();
        }
        mIsActive = true;
        return;
    }

    switch (mState) {
    case State::Appearing:
        mActor->getActorFlags2().reset(Actor::ActorFlag2::Invisible);
        enableTargetContacts();
        mState = State::Visible;
        break;
    case State::Visible:
        if (!*mIsNoAppearEffect_m && !mActor->checkBasicSig()) {
            xlinkSearchAndEmit(mActor, "Vanish", SearchType::Both, &mEffect);
            hideTarget(true);
            changeChild("完全停止");
            mIsActive = false;
            return;
        }
        if (*mKorokTargetAppearFrame_m > 0 && *mKorokTargetVanishFrame_m > 0) {
            if (mStateFrame >= *mKorokTargetAppearFrame_m) {
                xlinkSearchAndEmit(mActor, "Vanish", SearchType::Both, &mEffect);
                hideTarget(false);
                mStateFrame = 0;
                mState = State::Hidden;
            } else {
                ++mStateFrame;
            }
        }
        break;
    case State::Hidden:
        if (mHasAppeared) {
            if (!*mIsNoAppearEffect_m && !mActor->checkBasicSig()) {
                changeChild("完全停止");
                mActor->getMainBody()->setLinearVelocity(sead::Vector3f::zero);
                mIsActive = false;
                return;
            }
            if (mStateFrame >= *mKorokTargetVanishFrame_m) {
                xlinkSearchAndEmit(mActor, "Appear", SearchType::Both, &mEffect);
                mStateFrame = 0;
                mState = State::Appearing;
                return;
            }
        }
        // The first appearance skips the normal hidden interval, even for a duration of -1.
        if (!mHasAppeared) {
            mStateFrame = *mKorokTargetVanishFrame_m - 1;
            mHasAppeared = true;
        } else if (*mKorokTargetVanishFrame_m == -1) {
            if (mStateFrame == -2)
                mStateFrame = -1;
        } else {
            ++mStateFrame;
        }
        break;
    }
}

void KorokTargetRailMove::leave_() {
    if (!mIsHit)
        ksys::xlink::xlinkSearchAndEmit(mActor, "Vanish", ksys::xlink::SearchType::Both, &mEffect);
    if (mHasRail)
        KorokRailMove::leave_();
}

void KorokTargetRailMove::loadParams_() {
    KorokRailMove::loadParams_();
    getStaticParam(&mRotSpd_s, "RotSpd");
    getMapUnitParam(&mKorokTargetAppearFrame_m, "KorokTargetAppearFrame");
    getMapUnitParam(&mKorokTargetVanishFrame_m, "KorokTargetVanishFrame");
    getMapUnitParam(&mIsNoAppearEffect_m, "IsNoAppearEffect");
}

}  // namespace uking::ai
