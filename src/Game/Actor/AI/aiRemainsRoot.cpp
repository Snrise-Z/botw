#include "Game/Actor/AI/aiRemainsRoot.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Scene/gameStageInfo.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapRailMover.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

RemainsRoot::RemainsRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RemainsRoot::~RemainsRoot() = default;

bool RemainsRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RemainsRoot::enter_(ksys::act::ai::InlineParamPack*) {
    auto* actor = mActor;

    // The remains that were placed outside of the main field are the ones named "..._Far".
    mIsFar = actor->getName().findIndex("_Far") != -1;
    uking::ui::setRemainsMapIconActor(actor);
    mIsMainField = uking::StageInfo::getCurrentMapType() == "MainField";

    setupRailMove();
    updateChildAction(true);
}

bool RemainsRoot::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    if (!ksys::act::ai::Ai::reenter_(other, true))
        return false;

    auto* other_root = static_cast<RemainsRoot*>(sead::DynamicCast<ksys::act::ai::Ai>(other));
    if (!other_root)
        return false;

    uking::ui::setRemainsMapIconActor(mActor);
    mIsMainField = other_root->mIsMainField;
    mIsFar = mActor->getName().findIndex("_Far") != -1;
    return true;
}

void RemainsRoot::calc_() {
    if (!mIsMainField)
        return;

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    uking::act::setBGCameraPosForDivineBeast(*mRemainsTypeID_s, pos);
}

void RemainsRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RemainsRoot::loadParams_() {
    getStaticParam(&mRemainsTypeID_s, "RemainsTypeID");
    getStaticParam(&mIsAllowRotAxisX_s, "IsAllowRotAxisX");
}

void RemainsRoot::setupRailMove() {
    auto* actor = mActor;
    auto* rail = ksys::map::findLinkedRail(actor, 0);
    if (!rail || !mIsMainField)
        return;

    uking::act::placeActorAtRemainsBGCameraRailStart(actor, *mRemainsTypeID_s, rail,
                                                     *mIsAllowRotAxisX_s);
}

void RemainsRoot::updateChildAction(bool) {
    changeToNormalAction();
}

void RemainsRoot::changeToNormalAction() {
    if (auto* body = mActor->getMainBody())
        body->setContactNone();
    changeChild("通常行動");
}

}  // namespace uking::ai
