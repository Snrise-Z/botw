#include "Game/Actor/AI/aiAssassinMiddleAzitoRootAccept.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::ai {

AssassinMiddleAzitoRootAccept::AssassinMiddleAzitoRootAccept(const InitArg& arg)
    : AssassinMiddleRoot(arg) {}

// NON_MATCHING: the original inlines MessageReceiverDemoCall::~MessageReceiverDemoCall() into
// this destructor; that destructor is defined out of line, so this one calls it instead.
// Codegen only.
AssassinMiddleAzitoRootAccept::~AssassinMiddleAzitoRootAccept() = default;

bool AssassinMiddleAzitoRootAccept::init_(sead::Heap* heap) {
    return AssassinMiddleRoot::init_(heap);
}

void AssassinMiddleAzitoRootAccept::enter_(ksys::act::ai::InlineParamPack* params) {
    AssassinMiddleRoot::enter_(params);
}

void AssassinMiddleAzitoRootAccept::calc_() {
    AssassinMiddleRoot::calc_();
}

void AssassinMiddleAzitoRootAccept::leave_() {
    AssassinMiddleRoot::leave_();
}

void AssassinMiddleAzitoRootAccept::loadParams_() {
    AssassinMiddleRoot::loadParams_();
    getStaticParam(&mEntryPoint_s, "EntryPoint");
    getStaticParam(&mDemoName_s, "DemoName");
}

// NON_MATCHING: register allocation only; the receive() result is tested with a zero compare
// instead of a bit test.
bool AssassinMiddleAzitoRootAccept::handleMessage_(const ksys::Message& message) {
    if (mReceiver.receive(message)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mReceiver.mLink, &accessor);

        if (mActor->getName() == accessor.getName()) {
            if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
                // The demo is only started once per AI instance.
                if (!enemy->mInterestTargetFlags.isOnBit(9)) {
                    ksys::evt::Metadata metadata(mDemoName_s.cstr(), mEntryPoint_s.cstr(), "");
                    ksys::evt::Manager::instance()->callEventMaybe(metadata, enemy);
                    enemy->mInterestTargetFlags.setBit(9);
                }
            }
        }
    }

    return AssassinMiddleRoot::handleMessage_(message);
}

}  // namespace uking::ai
