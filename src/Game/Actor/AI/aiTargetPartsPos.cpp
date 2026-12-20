#include "Game/Actor/AI/aiTargetPartsPos.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetPartsPos::TargetPartsPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetPartsPos::~TargetPartsPos() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString& name = mPartsName_s;
        ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), name);
    }
}

bool TargetPartsPos::init_(sead::Heap* heap) {
    if (!TargetActorPos::init_(heap))
        return false;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString& name = mPartsName_s;
        ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), name, heap);
    }

    return true;
}

void TargetPartsPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetPartsPos::calc_() {
    TargetActorPos::calc_();
}

void TargetPartsPos::leave_() {
    TargetActorPos::leave_();
}

void TargetPartsPos::loadParams_() {
    TargetActorPos::loadParams_();
    getStaticParam(&mPartsName_s, "PartsName");
}

void TargetPartsPos::getTargetPos(sead::Vector3f* pos) const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    const sead::SafeString& name = mPartsName_s;
    ksys::act::BaseProcLink& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);
    if (!link.hasProcInCalcState())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    accessor.getActorMtx().getTranslation(*pos);
}

}  // namespace uking::ai
