#include "Game/Actor/AI/aiZoraHeroSoulGiftRoot.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
// Sent to the root once the gift may be activated.
constexpr u32 cActivateMessageType = 0x0800007b;
}  // namespace

ZoraHeroSoulGiftRoot::ZoraHeroSoulGiftRoot(const InitArg& arg) : HeroSoulGiftRoot(arg) {
    mActivateDelay = 0;
    mCanActivate = true;
}

ZoraHeroSoulGiftRoot::~ZoraHeroSoulGiftRoot() = default;

bool ZoraHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return HeroSoulGiftRoot::init_(heap);
}

void ZoraHeroSoulGiftRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mCanActivate = uking::ui::isPauseMenuScreenNotClosed();
    mActivateDelay = 0x1e;
    HeroSoulGiftRoot::enter_(params);
}

void ZoraHeroSoulGiftRoot::calc_() {
    HeroSoulGiftRoot::calc_();

    if (mActivateDelay) {
        --mActivateDelay;
        if (mActivateDelay == 1)
            mCanActivate = true;
    }
}

void ZoraHeroSoulGiftRoot::leave_() {
    HeroSoulGiftRoot::leave_();

    if (auto* as_list = mActor->getASList())
        as_list->resetSequence(0, 0, false);
}

void ZoraHeroSoulGiftRoot::loadParams_() {
    HeroSoulGiftRoot::loadParams_();
}

bool ZoraHeroSoulGiftRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cActivateMessageType) {
        mCanActivate = true;
        return true;
    }

    return HeroSoulGiftRoot::handleMessage_(message);
}

bool ZoraHeroSoulGiftRoot::canActivate() {
    return mCanActivate;
}

}  // namespace uking::ai
