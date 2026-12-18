#include "Game/Actor/Area/Action/actionOwnedHorseObserveAction.h"

#include "Game/Actor/Horse/actHorseMgr.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

OwnedHorseObserveAction::OwnedHorseObserveAction(const InitArg& arg) : AreaActionBase(arg) {}

// The SafeString member is destroyed explicitly so that the class vtable is materialised before
// the base destructor runs, matching the original; its destructor is otherwise a no-op.
OwnedHorseObserveAction::~OwnedHorseObserveAction() {
    mSaveFlag_m.~SafeStringBase();
}

bool OwnedHorseObserveAction::init_(sead::Heap* heap) {
    if (!mContactLayers.tryAllocBuffer(1, heap))
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorHorse;
    return true;
}

void OwnedHorseObserveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AreaActionBase::enter_(params);
    mSaveFlagState = -1;
}

void OwnedHorseObserveAction::loadParams_() {
    getMapUnitParam(&mSaveFlag_m, "SaveFlag");
}

bool OwnedHorseObserveAction::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    auto* rideable = ksys::act::acc::getHorseOptions(*accessor);
    if (!rideable)
        return false;

    if (!rideable->getProcLink().isActiveHorse())
        return false;

    mIsObservingOwnedHorse = true;
    return true;
}

const sead::Buffer<uking::act::ObserverContactLayer>*
OwnedHorseObserveAction::getContactLayers() const {
    return &mContactLayers;
}

void OwnedHorseObserveAction::calc_() {
    mIsObservingOwnedHorse = false;

    if (auto* horse_mgr = act::HorseMgr::instance()) {
        // 1 when the horse is being calculated, 0 otherwise. The original keeps the result of
        // isStateCalc() in an integer, which normalises it to 0 or 1.
        s32 is_calc;
        bool proceed;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&horse_mgr->getOwnedHorseLink(), &accessor)) {
                if (accessor.isStateSleep()) {
                    sendContactLayers();
                    is_calc = 0;
                    proceed = false;
                } else {
                    is_calc = accessor.isStateCalc();
                    proceed = true;
                }
            } else {
                is_calc = 0;
                proceed = true;
            }
        }

        if (!proceed)
            return;

        if (is_calc)
            AreaActionBase::calc_();
        else
            sendContactLayers();
    } else {
        sendContactLayers();
    }

    if (mIsObservingOwnedHorse) {
        if (mSaveFlagState != 1) {
            ksys::gdt::Manager::instance()->setBool(true, mSaveFlag_m);
            mSaveFlagState = 1;
        }
    } else if (mSaveFlagState != 0) {
        ksys::gdt::Manager::instance()->setBool(false, mSaveFlag_m);
        mSaveFlagState = 0;
    }
}

}  // namespace uking::action
