#include "Game/Actor/Action/actionShopFixedItemNum.h"

#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

ShopFixedItemNum::ShopFixedItemNum(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ShopFixedItemNum::~ShopFixedItemNum() = default;

bool ShopFixedItemNum::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ShopFixedItemNum::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::ui::setShopFixedItemNum(*mIsSelectAll_d);
}

void ShopFixedItemNum::leave_() {
    ksys::act::ai::Action::leave_();
}

void ShopFixedItemNum::loadParams_() {
    getDynamicParam(&mIsSelectAll_d, "IsSelectAll");
}

void ShopFixedItemNum::calc_() {
    uking::act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(mActor, 0.0f);

    if (ksys::gdt::getFlag_Shop_TradeItemNum() >= 1)
        setFinished();
}

}  // namespace uking::action
