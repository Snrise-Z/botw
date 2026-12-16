#include "Game/Actor/Action/actionForkMultiSleep.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

ForkMultiSleep::ForkMultiSleep(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkMultiSleep::~ForkMultiSleep() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mNum_s; ++i) {
            name.format("%s%d", mPartsBaseName_s.cstr(), i);
            ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), name);
        }
    }
}

bool ForkMultiSleep::init_(sead::Heap* heap) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mNum_s; ++i) {
            name.format("%s%d", mPartsBaseName_s.cstr(), i);
            ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), name, heap);
        }
    }
    return true;
}

void ForkMultiSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mNum_s; ++i) {
            name.format("%s%d", mPartsBaseName_s.cstr(), i);
            auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name.cstr());
            if (link.hasProcInCalcState()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&link, &accessor);
                accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
            }
        }
    }
    setFinished();
}

void ForkMultiSleep::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkMultiSleep::loadParams_() {
    getStaticParam(&mNum_s, "Num");
    getStaticParam(&mPartsBaseName_s, "PartsBaseName");
}

void ForkMultiSleep::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
