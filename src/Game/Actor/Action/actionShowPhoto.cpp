#include "Game/Actor/Action/actionShowPhoto.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

ShowPhoto::ShowPhoto(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ShowPhoto::~ShowPhoto() = default;

bool ShowPhoto::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ShowPhoto::oneShot_() {
    if (mActorName_d.getStringTop()[0] != sead::SafeString::cNullChar)
        uking::ui::showPhoto(mActorName_d);
    return true;
}

void ShowPhoto::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
}

}  // namespace uking::action
