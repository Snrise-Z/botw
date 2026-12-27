#include "Game/Actor/Horse/AI/aiRideHorseNonPlayer.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Mii/miiUMii.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace uking::ai {

RideHorseNonPlayer::RideHorseNonPlayer(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mModelBindInfo.mBindType = 0;
}

RideHorseNonPlayer::~RideHorseNonPlayer() = default;

bool RideHorseNonPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: The UMii offset uses a boolean select instead of separate male and female
// branches, and the stores to the bind matrix are paired differently.
void RideHorseNonPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    mFramesSinceEnter = 0;
    if (!mActor->getModelBindInfo() && shouldClearModelBindInfo()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::acquireRideActor(mActor, &accessor);
        auto* mount = ksys::act::acc::getHorseRideStuff(accessor);
        f32 offset_y = mount ? mount->getRiderBindOffsetY() : 0.0f;
        if (const auto* umii = mActor->getUMii()) {
            const auto* global = ksys::act::GlobalParameter::instance();
            if (const auto* param = global ? global->getGlobalParam() : nullptr) {
                offset_y += umii->isFemale() ? param->mHorseBindOffsetYOfFemaleUMii.ref() :
                                               param->mHorseBindOffsetYOfMaleUMii.ref();
            }
        }

        ksys::act::ActorBind& bind = mModelBindInfo;
        bind.getLink() = act::getRideActorLink(mActor);
        bind.resetKey(&bind.getLink());
        mount = ksys::act::acc::getHorseRideStuff(accessor);
        const auto& bone = mount ? mount->getRiderAttachBoneName() : sead::SafeString::cEmptyString;
        mModelBindInfo.mBoneName = bone.cstr();
        mModelBindInfo.mKey.getKey().reset();
        mModelBindInfo.mMtx.makeRT(sead::Vector3f::zero, {0.0f, offset_y, 0.0f});
        mActor->setModelBindInfo(&mModelBindInfo);
    }
    changeToRide();
}

// NON_MATCHING: The mask for the atomic rider link update is folded instead of shifting at runtime.
void RideHorseNonPlayer::leave_() {
    if (mActor->getAiInhibitor() ||
        (mActor->getMapObject() &&
         mActor->getMapObject()->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered)) ||
        mActor->getRootAi()->getRootAiFlags().isOnBit(5)) {
        if (auto* mount = act::getRideActor(mActor)) {
            if (auto* link = mount->getRiderLink())
                link->mFlags.setBitOn(1);
        }
    } else {
        clearHorseBind();
    }
}

void RideHorseNonPlayer::clearHorseBind() {
    auto* actor = mActor;
    if (auto* info = actor->getRideInfo())
        info->unride();
    if (shouldClearModelBindInfo())
        actor->clearModelBindInfo(&mModelBindInfo);
}

bool RideHorseNonPlayer::shouldClearModelBindInfo() {
    return true;
}

void RideHorseNonPlayer::changeToRide() {
    changeChild("乗る");
}

void RideHorseNonPlayer::loadParams_() {}

}  // namespace uking::ai
