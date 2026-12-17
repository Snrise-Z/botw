#include "Game/Actor/Action/actionOffMiss.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

OffMiss::OffMiss(const InitArg& arg) : Off(arg) {}

OffMiss::~OffMiss() = default;

bool OffMiss::init_(sead::Heap* heap) {
    return Off::init_(heap);
}

void OffMiss::enter_(ksys::act::ai::InlineParamPack* params) {
    Off::enter_(params);
    mActor->emitMessage(ksys::MessageType(0x08000080), nullptr);
}

void OffMiss::leave_() {
    Off::leave_();
}

void OffMiss::loadParams_() {
    Off::loadParams_();
}

void OffMiss::calc_() {
    Off::calc_();
}

}  // namespace uking::action
