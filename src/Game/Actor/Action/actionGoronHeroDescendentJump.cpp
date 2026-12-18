#include "Game/Actor/Action/actionGoronHeroDescendentJump.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::action {

GoronHeroDescendentJump::GoronHeroDescendentJump(const InitArg& arg) : CurveMoveToTargetBase(arg) {}

GoronHeroDescendentJump::~GoronHeroDescendentJump() = default;

bool GoronHeroDescendentJump::init_(sead::Heap* heap) {
    return CurveMoveToTargetBase::init_(heap);
}

void GoronHeroDescendentJump::enter_(ksys::act::ai::InlineParamPack* params) {
    CurveMoveToTargetBase::enter_(params);
    playAS("Act_Ball_Jump", false, 0, 0, -1.0f);
}

void GoronHeroDescendentJump::leave_() {
    CurveMoveToTargetBase::leave_();
}

void GoronHeroDescendentJump::loadParams_() {
    CurveMoveToTargetBase::loadParams_();
    getDynamicParam(&mIsIntoCannon_d, "IsIntoCannon");
    getDynamicParam(&mJumpTargetPos_d, "JumpTargetPos");
}

void GoronHeroDescendentJump::calc_() {
    CurveMoveToTargetBase::calc_();
}

void GoronHeroDescendentJump::updateMovePos(sead::Vector3f& pos, f32 dist) {
    auto* actor = getActor();
    auto* cc = actor->getCharacterController();
    if (!cc)
        return;

    sead::Matrix34f mtx = actor->getMtx();
    mtx.setTranslation(pos);
    cc->setMtxForMove(mtx);

    if (*mIsIntoCannon_d) {
        if (mElapsedTime > dist / mMoveSpeed) {
            actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
            cc->setFixed(true);
            setFinished();
        }
        return;
    }

    if (mElapsedTime > dist / (mMoveSpeed * 2.0f) && isGroundWithinDistanceBelow(1.5f)) {
        cc->setContactNone();
        setFinished();
    }
}

bool GoronHeroDescendentJump::isGroundWithinDistanceBelow(f32 dist) const {
    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityTree);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);

    const sead::Vector3f start = getActor()->getMtx().getTranslation();
    query.setStartAndDisplacementScaled(start, -sead::Vector3f::ey, dist);

    return query.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

void GoronHeroDescendentJump::getTargetPos(sead::Vector3f* pos) const {
    pos->set(*mJumpTargetPos_d);
}

f32 GoronHeroDescendentJump::getJumpHeight(const sead::Vector3f& from,
                                           const sead::Vector3f& to) const {
    const f32 height = to.y - from.y;
    if (*mMaxHeight_s > height)
        return *mMaxHeight_s;

    return height + 5.0f;
}

}  // namespace uking::action
