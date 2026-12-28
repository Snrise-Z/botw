#include "Game/Actor/Action/actionWeaponTrueFormEftCtrl.h"

#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Util.h>
#include "Game/Actor/actWeapon.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

namespace {

constexpr s32 cTrueFormEvent = 0x1c;

// ELink and SLink use separate pools; one handle can expire before the other.
template <typename Stop>
void stopLink(xlink2::Handle& handle, const char* format, Stop stop) {
    auto* event = handle.getEvent();
    if (!event || event->getCreateId() != u32(handle.getCreateId()))
        return;

    auto* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        format, xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle.getEvent(), format,
        xlink2::solveOffset<char>(handle.getEvent()->getAssetCallTable()->keyNamePos));
    stop(handle.getEvent());
}

}  // namespace

WeaponTrueFormEftCtrl::WeaponTrueFormEftCtrl(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WeaponTrueFormEftCtrl::~WeaponTrueFormEftCtrl() = default;

bool WeaponTrueFormEftCtrl::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WeaponTrueFormEftCtrl::enter_(ksys::act::ai::InlineParamPack*) {
    auto* weapon = sead::DynamicCast<act::Weapon>(mActor);
    if (!weapon || !weapon->isHeld()) {
        if (!isRootAiParamINot5()) {
            ksys::xlink::xlinkSearchAndEmit(mActor, mTransformKey_s.cstr(),
                                            ksys::xlink::SearchType::Both, nullptr);
        }
        ksys::xlink::xlinkSearchAndEmit(mActor, mTrueFormKey_s.cstr(),
                                        ksys::xlink::SearchType::Both, &mTrueFormEffect);
    }
    mActor->xlinkEventOn(cTrueFormEvent, true, false);
    mFlags.set(Flag::Changeable);
}

void WeaponTrueFormEftCtrl::leave_() {
    mTrueFormEffect.fadeXLink();
    mActor->xlinkEventOn(cTrueFormEvent, false, false);
}

void WeaponTrueFormEftCtrl::loadParams_() {
    getStaticParam(&mTransformKey_s, "TransformKey");
    getStaticParam(&mTrueFormKey_s, "TrueFormKey");
}

void WeaponTrueFormEftCtrl::calc_() {
    auto* weapon = sead::DynamicCast<act::Weapon>(mActor);
    const bool held = weapon && weapon->isHeld();
    const bool active = mTrueFormEffect.isValid();
    if (held) {
        if (!active)
            return;

        stopLink(mTrueFormEffect.mELink, "HandleELink::kill(%s)",
                 [](xlink2::Event* event) { event->kill(); });
        stopLink(mTrueFormEffect.mSLink, "HandleSLink::fade(%s)",
                 [](xlink2::Event* event) { event->fade(-1); });
    } else if (!active) {
        ksys::xlink::xlinkSearchAndEmit(mActor, mTrueFormKey_s.cstr(),
                                        ksys::xlink::SearchType::Both, &mTrueFormEffect);
    }
}

}  // namespace uking::action
