#include "Game/Actor/Action/actionInitPouchForQuest.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

InitPouchForQuest::InitPouchForQuest(const InitArg& arg) : ksys::act::ai::Action(arg) {}

InitPouchForQuest::~InitPouchForQuest() = default;

bool InitPouchForQuest::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool InitPouchForQuest::oneShot_() {
    ui::initPouchForQuest();
    return true;
}

void InitPouchForQuest::loadParams_() {}

}  // namespace uking::action
