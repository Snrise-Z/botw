#include "Game/Actor/Action/actionZoraHeroWaterFallJump.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

ZoraHeroWaterFallJump::ZoraHeroWaterFallJump(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ZoraHeroWaterFallJump::~ZoraHeroWaterFallJump() = default;

bool ZoraHeroWaterFallJump::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ZoraHeroWaterFallJump::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* as_list = mActor->getASList();
    auto* model = mActor->getModel();
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    if (as_list && model)
        as_list->setAnimDrivenBoneName("Root");
}

void ZoraHeroWaterFallJump::leave_() {
    ksys::act::ai::Action::leave_();
}

void ZoraHeroWaterFallJump::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
}

void ZoraHeroWaterFallJump::calc_() {
    auto* actor = mActor;
    auto* as_list = actor->getASList();
    auto* cc = actor->getCharacterController();
    auto velocity = sead::Vector3f::zero;
    auto angular_velocity = sead::Vector3f::zero;
    const auto pos = actor->getMtx().getTranslation();
    if (as_list) {
        velocity.set(as_list->getAnimDrivenMoveVec());
        angular_velocity.set(as_list->getAnimDrivenRotVec());
    }
    velocity.rotate(actor->getMtx());
    angular_velocity.rotate(actor->getMtx());

    // Preserve the animation's vertical speed but catch up to the player horizontally.
    auto offset = act::getPlayerPosition();
    offset -= pos;
    offset.y = 0.0f;
    const f32 distance = offset.length();
    if (ksys::VFR::instance()->getDeltaFrame() > 0.0f) {
        const f32 limit = distance / ksys::VFR::instance()->getDeltaFrame();
        if (offset.squaredLength() > limit * limit) {
            const f32 length = offset.length();
            if (length > 0.0f)
                offset *= limit / length;
        }
    }
    velocity.x = offset.x;
    velocity.z = offset.z;
    if (cc) {
        act::setCharacterControllerFrameVelocity(cc, velocity);
        act::setCharacterControllerFrameAngularVelocity(cc, angular_velocity);
    }
    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
