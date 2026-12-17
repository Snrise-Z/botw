#include "Game/Actor/Action/actionForkSetComebackPosition.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

ForkSetComebackPosition::ForkSetComebackPosition(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkSetComebackPosition::~ForkSetComebackPosition() = default;

bool ForkSetComebackPosition::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkSetComebackPosition::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkSetComebackPosition::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkSetComebackPosition::loadParams_() {}

// NON_MATCHING: the register allocation and instruction scheduling of the transform, the cross
// product, the length and atan2 differ; the values passed to setRestartBuf and every call are
// identical. Codegen only.
void ForkSetComebackPosition::calc_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!uking::act::PlayerInfo::getPlayerMaybe(&accessor))
        return;

    if (!mActor->getInWater())
        return;

    sead::Vector3f pos = accessor.getActorMtx().getTranslation();
    const sead::Vector3f forward = mActor->getMtx().getBase(2);
    const sead::Vector3f cross = forward.cross(sead::Vector3f::ez);

    f32 angle = sead::Mathf::atan2(
        sead::Mathf::sqrt(cross.x * cross.x + cross.y * cross.y + cross.z * cross.z),
        forward.dot(sead::Vector3f::ez));
    if (cross.y > 0.0f)
        angle = -angle;

    uking::act::PlayerBase::setRestartBuf(accessor, &pos, sead::Mathf::rad2deg(angle));
}

}  // namespace uking::action
