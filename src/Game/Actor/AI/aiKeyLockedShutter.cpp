#include "Game/Actor/AI/aiKeyLockedShutter.h"

#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

KeyLockedShutter::KeyLockedShutter(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KeyLockedShutter::~KeyLockedShutter() = default;

void KeyLockedShutter::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    ksys::act::Actor* actor = mActor;
    if (actor->checkLinkBasicSig() || actor->isWaitRevivalForUsed())
        changeChild("プリオープン");
    else
        changeChild("クローズ待機");

    mReceiver.mReceived = false;
    mReceiver.mLink.reset();
    // Call resetPayload() through the base interface: the original dispatches it virtually.
    static_cast<uking::act::MessageReceiverLink&>(mReceiver).resetPayload();
    ksys::act::disableAttClient(actor, "Open");
}

void KeyLockedShutter::calc_() {
    ksys::act::Actor* actor = mActor;
    auto* child = getCurrentChild();
    const s32 key_num = ksys::gdt::getSmallKeyNum(uking::StageInfo::getCurrentMapName(), false);

    if (key_num < 1 || !isCurrentChild("クローズ待機"))
        ksys::act::disableAttClient(actor, "Open");
    else
        ksys::act::enableAttClient(actor, "Open");

    if (isCurrentChild("クローズ待機") && child->isChangeable() && key_num >= 1 &&
        mReceiver.mReceived) {
        mReceiver.mReceived = false;
        mReceiver.mLink.reset();
        static_cast<uking::act::MessageReceiverLink&>(mReceiver).resetPayload();
        ksys::gdt::incrementSmallKeyNum(uking::StageInfo::getCurrentMapName(), -1, false);
        changeChild("オープン");
        return;
    }

    if (isCurrentChild("オープン") && child->isFinished()) {
        changeChild("オープン待機");
    } else if (isCurrentChild("プリオープン") &&
               // The original re-checks the child's finished state in this branch.
               (child->isFinished() || child->isFinished())) {
        changeChild("オープン待機");
    }
}

// NON_MATCHING: identical control flow, but the true and false return blocks of the final
// receive() bit test are emitted in the opposite order (the test is inverted).
bool KeyLockedShutter::handleMessage_(const ksys::Message& message) {
    if (isCurrentChild("クローズ待機") &&
        ksys::gdt::getSmallKeyNum(uking::StageInfo::getCurrentMapName(), false) >= 1) {
        if (mReceiver.receive(message) & 1)
            return true;
    }
    return false;
}

void KeyLockedShutter::loadParams_() {}

}  // namespace uking::ai
