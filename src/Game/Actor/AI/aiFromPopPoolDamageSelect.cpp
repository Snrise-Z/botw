#include "Game/Actor/AI/aiFromPopPoolDamageSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

FromPopPoolDamageSelect::FromPopPoolDamageSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

FromPopPoolDamageSelect::~FromPopPoolDamageSelect() = default;

bool FromPopPoolDamageSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void FromPopPoolDamageSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(getActor()->getDamageMgr());
    if (mgr && mgr->getDamageCause() == 9)
        changeChild("ストップタイマー", params);
    else
        changeChild("非ストップタイマー", params);
}

bool FromPopPoolDamageSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool FromPopPoolDamageSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void FromPopPoolDamageSelect::calc_() {}

void FromPopPoolDamageSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void FromPopPoolDamageSelect::loadParams_() {}

}  // namespace uking::ai
