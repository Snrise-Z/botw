#include "Game/Actor/Action/actionOnCorrect.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

OnCorrect::OnCorrect(const InitArg& arg) : On(arg) {}

OnCorrect::~OnCorrect() = default;

bool OnCorrect::init_(sead::Heap* heap) {
    return On::init_(heap);
}

void OnCorrect::enter_(ksys::act::ai::InlineParamPack* params) {
    On::enter_(params);
    mActor->emitMessage(ksys::MessageType(0x0800007f), nullptr);
}

void OnCorrect::leave_() {
    On::leave_();
}

void OnCorrect::loadParams_() {
    On::loadParams_();
}

void OnCorrect::calc_() {
    On::calc_();
}

}  // namespace uking::action
