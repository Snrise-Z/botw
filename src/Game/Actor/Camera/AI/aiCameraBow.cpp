#include "Game/Actor/Camera/AI/aiCameraBow.h"

#include <prim/seadSafeString.h>
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

CameraBow::CameraBow(const InitArg& arg) : CameraAI(arg) {}

bool CameraBow::initImpl_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return true;
}

void CameraBow::calcImpl_() {
    if (!uking::act::getPlayerActorFromInfo())
        return;

    auto* attention = ksys::act::Attention::instance();
    if (!attention)
        return;

    if (!uking::act::getCamera(this))
        return;

    sead::FixedSafeString<64> name;
    ksys::act::BaseProcLink link;
    if (attention->getAttentionTargetActor(&link))
        name = "弓注目魔獣ガノンカメラ";
    else
        name = "弓ズームカメラ";

    if (!isCurrentChild(name.cstr()))
        changeChild(name.cstr(), nullptr);
}

}  // namespace uking::ai
