#include "Game/Actor/AI/aiFishSafeReturn.h"

#include <gfx/seadCamera.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Camera/CameraMgr.h"

namespace uking::ai {

FishSafeReturn::FishSafeReturn(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

FishSafeReturn::~FishSafeReturn() = default;

bool FishSafeReturn::isChangeable() const {
    return isCurrentChild("移動") || isCurrentChild("逃走");
}

bool FishSafeReturn::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void FishSafeReturn::enter_(ksys::act::ai::InlineParamPack* params) {
    mTargetPos.set(*mTargetPos_d);
    changeToMove();
}

void FishSafeReturn::leave_() {
    ksys::act::ai::Ai::leave_();
}

void FishSafeReturn::changeToMove() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    pack.addVec3(mTargetPos, "MoveAwayFromPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler reloads the actor's translation after
// the camera call instead of keeping it in callee-saved registers, and uses the equivalent
// ordered floating-point branch variant.
void FishSafeReturn::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            setFinished();
            return;
        }

        if (isCurrentChild("逃走")) {
            child->setDynamicParam(uking::act::getPlayerPosition(), "MoveAwayFromPos");
            if (!*mIsEscape_d) {
                changeChild("待機");
                return;
            }

            auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
            if (camera != nullptr) {
                const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
                const sead::Vector3f& camera_pos = camera->getPos();
                const sead::Vector3f& camera_at = camera->getAt();
                const f32 dot = (actor_pos.x - camera_pos.x) * (camera_at.x - camera_pos.x) +
                                (actor_pos.z - camera_pos.z) * (camera_at.z - camera_pos.z);
                if (dot > 0.0f) {
                    changeToFleeChild();
                    return;
                }
            }
            changeChild("フェードアウト");
            return;
        }

        if (isCurrentChild("待機")) {
            if (*mIsEscape_d) {
                changeToFleeChild();
                return;
            }

            const sead::Vector3f diff = mTargetPos - uking::act::getPlayerPosition();
            if (diff.squaredLength() > *mAllowReturnThreatDist_s * *mAllowReturnThreatDist_s)
                changeToMove();
            else
                changeChild("待機");
            return;
        }

        if (isCurrentChild("フェードアウト")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mTargetPos, "TargetPos", -1);
            pack.addVec3(sead::Vector3f::ez, "TargetFoward", -1);
            changeChild("ワープ", &pack);
            return;
        }

        if (isCurrentChild("ワープ")) {
            const sead::Vector3f& player = uking::act::getPlayerPosition();
            if (*mIsEscape_d) {
                ksys::act::disableAllAttClients(mActor);
                ksys::act::disableAttClient(mActor, "NoticeDo");
                return;
            }

            const sead::Vector3f diff = mTargetPos - player;
            if (diff.squaredLength() <= *mAllowReturnThreatDist_s * *mAllowReturnThreatDist_s) {
                changeChild("フェードイン");
                return;
            }
            ksys::act::disableAllAttClients(mActor);
            ksys::act::disableAttClient(mActor, "NoticeDo");
            return;
        }

        if (isCurrentChild("フェードイン")) {
            setFinished();
            return;
        }
    }

    if (isCurrentChild("移動") || isCurrentChild("待機")) {
        if (*mIsEscape_d)
            changeToFleeChild();
        return;
    }

    if (isCurrentChild("逃走"))
        return;

    ksys::act::disableAllAttClients(mActor);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the player-position reference in a
// register instead of re-calling the getter, which also changes the register allocation.
void FishSafeReturn::changeToFleeChild() {
    if (isCurrentChild("逃走"))
        return;

    sead::Vector3f pos = mActor->getMtx().getTranslation();
    const sead::Vector3f& player = uking::act::getPlayerPosition();
    sead::Vector3f offset;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor) &&
        accessor.isInWater()) {
        offset = player - pos;
        offset.y = 0.0f;
        offset.normalize();
        // Point away from the player and tilt downwards by DivePercent.
        offset.y = *mDivePercent_s;
        offset.negate();
        offset.normalize();
    } else {
        auto* camera = ksys::CameraMgr::instance()->getLookAtCamera();
        if (!camera) {
            setFailed();
            return;
        }
        offset = camera->getAt() - camera->getPos();
        offset.y = -*mDivePercent_s;
        offset.normalize();
    }

    offset *= 10.0f;
    pos += offset;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    pack.addVec3(uking::act::getPlayerPosition(), "MoveAwayFromPos", -1);
    changeChild("逃走", &pack);
}

void FishSafeReturn::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mDivePercent_s, "DivePercent");
    getStaticParam(&mAllowReturnThreatDist_s, "AllowReturnThreatDist");
    getDynamicParam(&mIsEscape_d, "IsEscape");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
