#include "Game/Actor/Action/actionStrangeBeacon.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

StrangeBeacon::StrangeBeacon(const InitArg& arg) : ksys::act::ai::Action(arg) {}

StrangeBeacon::~StrangeBeacon() = default;

bool StrangeBeacon::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void StrangeBeacon::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    // Emit the xlink effect unless the actor's linked object is in the calc state and its save
    // flag is off.
    bool state_calc = false;
    if (auto* map_object = mActor->getMapObject()) {
        if (auto* link_data = map_object->getLinkData()) {
            if (link_data->mObjects.size() >= 1) {
                if (auto* obj = link_data->mObjects[0]) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    obj->getActorWithAccessor(accessor);
                    if (accessor.hasProc())
                        state_calc = accessor.isStateCalc();
                }
            }
        }
    }

    if (state_calc && !ksys::gdt::getBoolByKey(mSaveFlag_s, false))
        return;

    ksys::xlink::xlinkSearchAndEmit(mActor, mKeyName_s.cstr(), ksys::xlink::SearchType::Both,
                                    &mEffect);
}

void StrangeBeacon::leave_() {
    mEffect.fadeXLink();
}

void StrangeBeacon::loadParams_() {
    getStaticParam(&mSaveFlag_s, "SaveFlag");
    getStaticParam(&mCalcStartFlag_s, "CalcStartFlag");
    getStaticParam(&mKeyName_s, "KeyName");
}

void StrangeBeacon::calc_() {
    bool state_calc = false;
    if (auto* map_object = mActor->getMapObject()) {
        if (auto* link_data = map_object->getLinkData()) {
            if (link_data->mObjects.size() >= 1) {
                if (auto* obj = link_data->mObjects[0]) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    obj->getActorWithAccessor(accessor);
                    if (accessor.hasProc())
                        state_calc = accessor.isStateCalc();
                }
            }
        }
    }

    if (state_calc) {
        if (ksys::gdt::getBoolByKey(mSaveFlag_s, false)) {
            if (mEffect.isValid())
                return;
        } else {
            mEffect.fadeXLink();
            return;
        }
    } else {
        if (mActor->isInTimeAndWeather()) {
            if (mEffect.isValid())
                mEffect.fadeXLink();
            return;
        }
        if (mEffect.isValid())
            return;
        if (mActor->isInInvalidTimeAndWeather())
            return;
    }

    ksys::xlink::xlinkSearchAndEmit(mActor, mKeyName_s.cstr(), ksys::xlink::SearchType::Both,
                                    &mEffect);
}

}  // namespace uking::action
