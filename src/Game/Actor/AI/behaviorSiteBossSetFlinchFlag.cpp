#include "Game/Actor/AI/behaviorSiteBossSetFlinchFlag.h"

#include "Game/Actor/actSiteBoss.h"

namespace uking::behavior {

static constexpr s32 cFlinchFlag = 21;

SiteBossSetFlinchFlag::SiteBossSetFlinchFlag(const InitArg& arg) : Behavior(arg) {}

SiteBossSetFlinchFlag::~SiteBossSetFlinchFlag() = default;

bool SiteBossSetFlinchFlag::init_(sead::Heap*) {
    return true;
}

void SiteBossSetFlinchFlag::enter() {
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor))
        boss->mFlags.setBit(cFlinchFlag);
}

void SiteBossSetFlinchFlag::calc() {}

void SiteBossSetFlinchFlag::leave() {
    if (auto* boss = sead::DynamicCast<act::SiteBoss>(mActor))
        boss->mFlags.resetBit(cFlinchFlag);
}

void SiteBossSetFlinchFlag::loadParams() {}

}  // namespace uking::behavior
