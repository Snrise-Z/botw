#include "Game/Actor/AI/aiGambleTreasureBoxRoot.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GambleTreasureBoxRoot::GambleTreasureBoxRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GambleTreasureBoxRoot::~GambleTreasureBoxRoot() = default;

bool GambleTreasureBoxRoot::init_(sead::Heap* heap) {
    *mIsOpenTreasureBox_a = false;
    return true;
}

void GambleTreasureBoxRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsOpenTreasureBox_a) {
        ksys::act::disableAttClient(mActor, "Open");
        changeChild("オープン待機");
    } else {
        ksys::act::enableAttClient(mActor, "Open");
        mReceiver.mReceived = false;
        mReceiver.mLink.reset();
        // Call resetPayload() through the base interface: the original dispatches it virtually.
        static_cast<uking::act::MessageReceiverLink&>(mReceiver).resetPayload();
        changeChild("クローズ待機");
    }
}

void GambleTreasureBoxRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GambleTreasureBoxRoot::calc_() {
    ksys::act::Actor* actor = mActor;
    if (isCurrentChild("クローズ待機")) {
        if (mReceiver.mReceived && ksys::gdt::Manager::instance()) {
            bool is_activated = false;
            ksys::gdt::Manager::instance()->getParam().get().getBool(
                &is_activated, "MiniGame_GambleTreasureBox_Activated");

            if (is_activated) {
                const bool can_get_pouch = uking::act::actorHasTagCanGetPouch(*mDropActorName_a);
                uking::act::triggerGetAnotherItemDemo(actor, *mDropActorName_a, can_get_pouch, true,
                                                      nullptr);
                if (can_get_pouch)
                    ksys::act::disableAttClient(mActor, "Open");
            } else if (auto* evt_mgr = ksys::evt::Manager::instance()) {
                mReceiver.mReceived = false;
                mReceiver.mLink.reset();
                static_cast<uking::act::MessageReceiverLink&>(mReceiver).resetPayload();
                ksys::evt::Metadata metadata("MiniGame_GambleTreasureBox", "OpenWithoutPermission",
                                             "");
                evt_mgr->callEvent(metadata, mActor, nullptr);
            }
        }
    } else if (getCurrentChild()->isFinished()) {
        ksys::act::disableAttClient(mActor, "Open");
        changeChild("オープン待機");
    }
}

// NON_MATCHING: the original tests bit 0 of receive()'s result and falls through into the
// "return true" block, while this build tests the same bit with the opposite branch polarity and
// places the "return false" block first; the returned value is the same in both cases.
bool GambleTreasureBoxRoot::handleMessage_(const ksys::Message& message) {
    if (isCurrentChild("クローズ待機") && (mReceiver.receive(message) & 1))
        return true;
    return false;
}

void GambleTreasureBoxRoot::loadParams_() {
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
}

}  // namespace uking::ai
