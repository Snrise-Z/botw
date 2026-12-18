#include "Game/Actor/AI/aiDragonIceWaitRunel.h"

#include "Game/Actor/actDragon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DragonIceWaitRunel::DragonIceWaitRunel(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DragonIceWaitRunel::~DragonIceWaitRunel() = default;

bool DragonIceWaitRunel::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DragonIceWaitRunel::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* dragon = sead::DynamicCast<uking::act::Dragon>(mActor)) {
        if (dragon->isGrudgeAlive())
            changeChild("怨念待機");
        else
            changeChild("正常待機");
    }

    mFlags.set(Flag::Changeable);
}

void DragonIceWaitRunel::calc_() {}

void DragonIceWaitRunel::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DragonIceWaitRunel::loadParams_() {}

}  // namespace uking::ai
