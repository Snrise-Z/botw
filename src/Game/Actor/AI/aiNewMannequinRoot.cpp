#include "Game/Actor/AI/aiNewMannequinRoot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

namespace {

void resetAttentionRequest(act::AttentionBinder& binder) {
    binder.mReceived = false;
    binder.mLink.reset();
    binder.resetPayload();
}

}  // namespace

NewMannequinRoot::NewMannequinRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NewMannequinRoot::~NewMannequinRoot() = default;

bool NewMannequinRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NewMannequinRoot::enter_(ksys::act::ai::InlineParamPack*) {
    auto* actor = mActor;
    mAttentionBinder.selectActionCodeFromClients(actor);
    if (actor->isWaitRevivalForUsed()) {
        ksys::act::disableAllAttClients(mActor);
        resetAttentionRequest(mAttentionBinder);
        changeChild("装備なし");
    } else {
        auto* mannequin = mActor;
        mannequin->emitBasicSigOff();
        ksys::act::enableAllAttClients(mannequin);
        resetAttentionRequest(mAttentionBinder);
        changeChild("装備あり");
    }
}

void NewMannequinRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NewMannequinRoot::loadParams_() {
    getMapUnitParam(&mArmorDyeColor_m, "ArmorDyeColor");
    getMapUnitParam(&mShopSellType_m, "ShopSellType");
}

}  // namespace uking::ai
