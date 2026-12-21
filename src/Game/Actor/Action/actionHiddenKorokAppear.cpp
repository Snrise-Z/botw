#include "Game/Actor/Action/actionHiddenKorokAppear.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/gamePlayReport.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

HiddenKorokAppear::HiddenKorokAppear(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HiddenKorokAppear::~HiddenKorokAppear() = default;

bool HiddenKorokAppear::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: register allocation and stack frame layout differ; the calls,
// conditions and stored values are identical.
bool HiddenKorokAppear::oneShot_() {
    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
    const sead::Matrix34f& mtx = mActor->getMtx();

    sead::Vector3f dir{player_pos.x - mtx(0, 3), 0.0f, player_pos.z - mtx(2, 3)};
    sead::Vector3f forward{mtx(0, 2), 0.0f, mtx(2, 2)};

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, forward, dir, sead::Vector3f::ey);

    // The rotation is built from the vertical axis only. The original scales the
    // Y component by a runtime zero, so the resulting rotation is the identity.
    sead::Matrix34f rot;
    rot.makeR(sead::Vector3f(0.0f, axis.y * 0.0f, 0.0f));

    sead::Matrix34f new_mtx;
    new_mtx.setMul(mtx, rot);
    mActor->setMtx(new_mtx, false, true);

    mActor->updateTalkAndLockOnAttention();
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);

    uking::act::addTgtRigidBodiesToWorld(mActor);
    if (auto* cc = mActor->getCharacterController()) {
        cc->setContactNone();
        cc->setRigidBodyState(true, -1);
    }

    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);
    uking::reportKorok(home_pos);

    return true;
}

void HiddenKorokAppear::loadParams_() {}

}  // namespace uking::action
