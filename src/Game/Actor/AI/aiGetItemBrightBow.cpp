#include "Game/Actor/AI/aiGetItemBrightBow.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

GetItemBrightBow::GetItemBrightBow(const InitArg& arg) : GetItemNormal(arg) {}

GetItemBrightBow::~GetItemBrightBow() = default;

bool GetItemBrightBow::init_(sead::Heap* heap) {
    return GetItemNormal::init_(heap);
}

void GetItemBrightBow::enter_(ksys::act::ai::InlineParamPack* params) {
    GetItemNormal::enter_(params);
}

void GetItemBrightBow::calc_() {
    GetItemNormal::calc_();
}

void GetItemBrightBow::leave_() {
    GetItemNormal::leave_();
}

void GetItemBrightBow::loadParams_() {
    GetItemNormal::loadParams_();
    getStaticParam(&mGetRadius_s, "GetRadius");
}

bool GetItemBrightBow::shouldGetItem() {
    const sead::Vector3f diff = mActor->getMtx().getTranslation() - uking::act::getPlayerPosition();
    return diff.squaredLength() < *mGetRadius_s * *mGetRadius_s;
}

// NON_MATCHING: codegen only; the compiler merges the two return statements into a single return
// block and combines the boolean before the epilogue, so the negated result of the virtual call is
// materialised differently and the function is 4 bytes shorter.
bool GetItemBrightBow::shouldKeepActorAfterGetDemo() {
    auto* player = uking::act::PlayerInfo::instance()->getPlayer();
    if (!player)
        return true;
    return !player->isBowEquipped();
}

}  // namespace uking::ai
