#include "Game/Actor/AI/aiSiteBossBowRoot.h"

#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai {

static constexpr const char* cUnitNames[] = {"Unit_A", "Unit_B", "Unit_C", "Unit_D"};

SiteBossBowRoot::SiteBossBowRoot(const InitArg& arg) : SiteBossRoot(arg) {}

SiteBossBowRoot::~SiteBossBowRoot() = default;

bool SiteBossBowRoot::init_(sead::Heap* heap) {
    return SiteBossRoot::init_(heap);
}

void SiteBossBowRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    SiteBossRoot::enter_(params);
}

void SiteBossBowRoot::leave_() {
    SiteBossRoot::leave_();
}

void SiteBossBowRoot::loadParams_() {
    SiteBossRoot::loadParams_();
    getStaticParam(&mArrowRainAttackPower_s, "ArrowRainAttackPower");
    getStaticParam(&mAtMinPower_s, "AtMinPower");
    getStaticParam(&mReflectArrowAttackPower_s, "ReflectArrowAttackPower");
    getStaticParam(&mDemoName_s, "DemoName");
}

void SiteBossBowRoot::deletePartsActor(s32 index) {
    const sead::SafeString name = u32(index) < 4 ? cUnitNames[index] : "";
    auto* boss = sead::DynamicCast<act::SiteBoss>(mActor);
    if (!boss)
        return;

    auto* parts = boss->getPartsActorList();
    if (ksys::act::getActorPartsActor(parts, name).hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &accessor);
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
    ksys::act::removeActorPartsActorRef(parts, name);
}

void SiteBossBowRoot::wakeUpPartsActor(s32 index) {
    const sead::SafeString name = u32(index) < 4 ? cUnitNames[index] : "";
    auto* boss = sead::DynamicCast<act::SiteBoss>(mActor);
    if (!boss)
        return;

    auto* parts = boss->getPartsActorList();
    if (ksys::act::getActorPartsActor(parts, name).hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, name), &accessor);
        if (accessor.isStateSleep())
            accessor.wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
    }
}

}  // namespace uking::ai
