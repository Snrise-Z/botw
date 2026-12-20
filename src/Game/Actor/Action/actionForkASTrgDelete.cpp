#include "Game/Actor/Action/actionForkASTrgDelete.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkASTrgDelete::ForkASTrgDelete(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASTrgDelete::~ForkASTrgDelete() = default;

bool ForkASTrgDelete::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASTrgDelete::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkASTrgDelete::leave_() {}

void ForkASTrgDelete::loadParams_() {}

void ForkASTrgDelete::calc_() {
    if (mActor->getASList()->invokeSequenceCallback(0x43, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true))
        deleteTarget();
}

void ForkASTrgDelete::deleteTarget() {}

}  // namespace uking::action
