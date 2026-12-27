#include "Game/Actor/AI/aiForSaleOrNot.h"

#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

ForSaleOrNot::ForSaleOrNot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ForSaleOrNot::~ForSaleOrNot() = default;

bool ForSaleOrNot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ForSaleOrNot::enter_(ksys::act::ai::InlineParamPack*) {
    if (ksys::act::itemIsForSale(mActor))
        changeChild("オン");
    else
        changeChild("オフ");
}

// The placement link selects the child on entry, not on subsequent frames.
void ForSaleOrNot::calc_() {}

void ForSaleOrNot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ForSaleOrNot::loadParams_() {}

}  // namespace uking::ai
