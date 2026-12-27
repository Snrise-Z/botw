#include "KingSystem/Effect/eftXLinkEffect.h"

#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2Util.h>

#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace eft {

namespace {

bool isHandleValid(const xlink2::Handle& handle) {
    const auto* event = static_cast<const xlink2::Event*>(handle.getResource());
    // The xlink2 handle's ID getter is read-only but not const-qualified.
    return event && event->getCreateId() == u32(const_cast<xlink2::Handle&>(handle).getCreateId());
}

void fadeHandle(xlink2::Handle& handle, const char* message) {
    if (!isHandleValid(handle))
        return;

    auto* event = handle.getEvent();
    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        message, xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), message,
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    handle.getEvent()->fade(-1);
}

}  // namespace

void Effect::setPos(const sead::Vector3f& pos) {
    if (isHandleValid(mELink)) {
        auto* event = static_cast<xlink2::EventELink*>(mELink.getEvent());
        auto& param = event->getDelayEmitParam();
        param.position = pos;
        param.scale = {1.0f, 1.0f, 1.0f};
        param.flag1.setBit(2);
    }

    if (isHandleValid(mSLink))
        static_cast<xlink2::EventSLink*>(mSLink.getEvent())->setPos(pos);
}

void Effect::setMtx(const sead::Matrix34f& mtx) {
    setMtxELink(mtx);
    if (isHandleValid(mSLink))
        static_cast<xlink2::EventSLink*>(mSLink.getEvent())->setPos(mtx.getTranslation());
}

bool Effect::isValid(s32 link_type) const {
    using ksys::xlink::SearchType;
    switch (static_cast<SearchType>(link_type)) {
    case SearchType::ELink:
        return isHandleValid(mELink);
    case SearchType::SLink:
        return isHandleValid(mSLink);
    case SearchType::Both:
        return isHandleValid(mELink) && isHandleValid(mSLink);
    default:
        return false;
    }
}

bool Effect::isValid() const {
    return isHandleValid(mELink) || isHandleValid(mSLink);
}

void Effect::fadeXLink() {
    fadeHandle(mELink, "HandleELink::fade(%s)");
    fadeHandle(mSLink, "HandleSLink::fade(%s)");
}

}  // namespace eft
