#include "Game/Actor/AI/aiTargetDirLRSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetDirLRSelect::TargetDirLRSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetDirLRSelect::~TargetDirLRSelect() = default;

void TargetDirLRSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    switch (getTargetDirLR()) {
    case 0:
        changeChild("左側", params);
        break;
    case 1:
        changeChild("右側", params);
        break;
    default:
        changeChild("左側", params);
        setFailed();
        break;
    }
}

u8 TargetDirLRSelect::getTargetDirLR() {
    if (!hasEnemyTarget(mActor))
        return 0xff;

    const auto target = *getEnemyTargetPos(mActor);
    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir{target.x - pos.x, 0.0f, target.z - pos.z};
    dir.normalize();
    const auto forward = mActor->getMtx().getBase(2);
    return forward.x * dir.z - forward.z * dir.x > 0.0f;
}

}  // namespace uking::ai
