#include "Game/Actor/Action/actionRestorePlayerPosAndRotate.h"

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

// NON_MATCHING: codegen only; the compiler keeps the three translation vectors in vector registers
// while the original spills them to the stack, which makes the frame smaller and reorders the
// scale/rotation product. The resulting matrix, and therefore the transform applied to the
// player, is identical.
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

    mMatrix.makeS(mScale);
    sead::Vector3f euler = sead::Vector3f::zero;
    euler.y = direction_y;
    sead::Matrix34f rot;
    rot.makeRT(euler, player_pos);
    mMatrix.setMul(rot, mMatrix);

    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return false;

    act::PlayerBase::setMtx(accessor, mMatrix);
    return true;
}

}  // namespace uking::action
