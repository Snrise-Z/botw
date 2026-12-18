#include "Game/Actor/AI/aiRememberMesOneActorEnemyRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

RememberMesOneActorEnemyRoot::RememberMesOneActorEnemyRoot(const InitArg& arg) : EnemyRoot(arg) {}

RememberMesOneActorEnemyRoot::~RememberMesOneActorEnemyRoot() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        // The key is materialised before the parts list, as in the original.
        const sead::SafeString& key = mRememberKey_s;
        auto* parts = enemy->getPartsActorList();
        ksys::act::removeActorPartsActorRef(parts, key);
    }
}

bool RememberMesOneActorEnemyRoot::init_(sead::Heap* heap) {
    if (!EnemyRoot::init_(heap))
        return false;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString& key = mRememberKey_s;
        auto* parts = enemy->getPartsActorList();
        ksys::act::addActorPartsActorRef(parts, key, heap);
    }

    return true;
}

void RememberMesOneActorEnemyRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRoot::enter_(params);
}

void RememberMesOneActorEnemyRoot::leave_() {
    EnemyRoot::leave_();
}

void RememberMesOneActorEnemyRoot::calc_() {
    EnemyRoot::calc_();
}

void RememberMesOneActorEnemyRoot::loadParams_() {
    EnemyRoot::loadParams_();
    getStaticParam(&mRememberKey_s, "RememberKey");
}

// NON_MATCHING: pure codegen difference. The compiler places the shared epilogue directly after
// the first exit block and branches back to it, instead of placing it at the end of the function
// after a separate "return false" block, so the function is one branch shorter. Every call,
// branch and value is identical.
bool RememberMesOneActorEnemyRoot::handleMessage_(const ksys::Message& message) {
    if (EnemyRoot::handleMessage_(message))
        return true;

    if (!mReceiver.receive(message))
        return false;

    // The actor that asked to be remembered, delivered by the broadcast, becomes the parts actor
    // registered under this root's key.
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString& key = mRememberKey_s;
        const ksys::act::BaseProcLink& link = mReceiver.mPayload.link;
        auto* parts = enemy->getPartsActorList();
        ksys::act::setActorPartsActorLink(parts, key, link);
    }

    return true;
}

}  // namespace uking::ai
