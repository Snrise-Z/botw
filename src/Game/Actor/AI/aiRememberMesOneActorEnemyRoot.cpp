#include "Game/Actor/AI/aiRememberMesOneActorEnemyRoot.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParts.h"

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
    return EnemyRoot::init_(heap);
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

}  // namespace uking::ai
