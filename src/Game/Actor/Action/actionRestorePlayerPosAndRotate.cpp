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

// NON_MATCHING: codegen only; the matrix multiply is vectorised differently. The original builds
// each result row from the three rows of the scaled matrix and adds the translation as whole rows,
// while here the rows are stored first and the translation column is filled in afterwards, which is
// why our frame and code are smaller. The transform applied to the player is the same.
bool RestorePlayerPosAndRotate::oneShot_() {
    mScale = mActor->getScale();

    sead::Vector3f pos = sead::Vector3f::zero;
    if (!ksys::gdt::Manager::instance()->getParam().get().getVec3f(&pos, mGameDataVec3fPlayerPos_d))
        return false;

    // The direction the player was facing, in radians around the up axis.
    f32 direction_y = 0.0f;
    if (!ksys::gdt::Manager::instance()->getParam().get().getF32(&direction_y,
                                                                 mGameDataFloatPlayerDirectionY_d))
        return false;

    mMatrix.makeS(mScale);

    // Only the rotation around the up axis is restored.
    sead::Vector3f rotation = sead::Vector3f::zero;
    rotation.y = direction_y;

    sead::Matrix34f rotation_mtx;
    rotation_mtx.makeR(rotation);
    mMatrix.setMul(rotation_mtx, mMatrix);
    mMatrix.setTranslation(pos);

    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return false;

    act::PlayerBase::setMtx(accessor, mMatrix);
    return true;
}

}  // namespace uking::action
