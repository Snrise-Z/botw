#include "Game/Actor/Action/actionRestorePlayerPosAndRotate.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

RestorePlayerPosAndRotate::RestorePlayerPosAndRotate(const InitArg& arg)
    : ksys::act::ai::Action(arg), mMatrix(sead::Matrix34f::ident), mScale(sead::Vector3f::ones) {}

RestorePlayerPosAndRotate::~RestorePlayerPosAndRotate() = default;

bool RestorePlayerPosAndRotate::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RestorePlayerPosAndRotate::loadParams_() {
    getDynamicParam(&mGameDataVec3fPlayerPos_d, "GameDataVec3fPlayerPos");
    getDynamicParam(&mGameDataFloatPlayerDirectionY_d, "GameDataFloatPlayerDirectionY");
}

// NON_MATCHING: codegen only; the scale/rotation matrix is built into a local and then assigned
// to the member, which makes the compiler use a different stack frame, register allocation and
// instruction scheduling than the original's in-place computation. The matrix applied to the
// player is identical.
bool RestorePlayerPosAndRotate::oneShot_() {
    mScale = mActor->getScale();

    sead::Vector3f player_pos = sead::Vector3f::zero;
    if (!ksys::gdt::Manager::instance()->getParam().get().getVec3f(&player_pos,
                                                                   mGameDataVec3fPlayerPos_d))
        return false;

    f32 direction_y = 0.0f;
    if (!ksys::gdt::Manager::instance()->getParam().get().getF32(&direction_y,
                                                                 mGameDataFloatPlayerDirectionY_d))
        return false;

    sead::Matrix34f mtx;
    mtx.makeS(mScale);
    sead::Vector3f euler = sead::Vector3f::zero;
    euler.y = direction_y;
    sead::Matrix34f rot;
    rot.makeR(euler);
    mtx.setMul(rot, mtx);
    mtx.setTranslation(player_pos);
    mMatrix = mtx;

    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return false;

    act::PlayerBase::setMtx(accessor, mMatrix);
    return true;
}

}  // namespace uking::action
