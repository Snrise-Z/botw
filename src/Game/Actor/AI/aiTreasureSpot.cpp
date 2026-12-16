#include "Game/Actor/AI/aiTreasureSpot.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacementActors.h"

namespace uking::ai {

TreasureSpot::TreasureSpot(const InitArg& arg) : CommonPickedItem(arg) {}

TreasureSpot::~TreasureSpot() {
    // The explicit member destruction makes this destructor user-provided, which forces the
    // compiler to emit the vtable pointer update that the original destructor performs; the
    // member destruction itself is elided because sead::SafeString is trivial.
    mGetAttKeyForGuardian_s.~SafeStringBase();
}

bool TreasureSpot::init_(sead::Heap* heap) {
    return CommonPickedItem::init_(heap);
}

void TreasureSpot::enter_(ksys::act::ai::InlineParamPack* params) {
    CommonPickedItem::enter_(params);
}

// NON_MATCHING: pure codegen difference. The number of objects in the link data is reloaded on
// every iteration of the loop in this build while the original keeps it in a register; the loop
// visits the same objects and makes the same calls.
void TreasureSpot::calc_() {
    if (auto* obj = mActor->getMapObject()) {
        if (auto* link_data = obj->getLinkData()) {
            for (s32 i = 0; i < link_data->mObjects.size(); ++i) {
                auto* other = link_data->mObjects[i];
                if (other != nullptr &&
                    other->checkRevivalFlag(ksys::map::ActorData::Flag::RevivalForDrop)) {
                    ksys::act::disableAllAttClients(mActor);
                    break;
                }
            }
        }
    }

    CommonPickedItem::calc_();
}

void TreasureSpot::updateAttClients() {
    auto* actor = mActor;
    disableAttClient(actor, mGetAttKeyName_s);
    disableAttClient(actor, mGetAttKeyForGuardian_s);
    CommonPickedItem::updateAttClients();
}

// NON_MATCHING: pure codegen difference. The compiler normalises the two fallback returns with a
// compare-and-select (and tests the type against 0 first) instead of branching on the guardian
// case first and selecting the other two; the returned string is the same.
const sead::SafeString& TreasureSpot::getAttClientNameMaybe() {
    if (*mTresasureSpotType_m == 1)
        return mGetAttKeyForGuardian_s;
    if (*mTresasureSpotType_m != 0)
        return sead::SafeString::cEmptyString;
    return mGetAttKeyName_s;
}

void TreasureSpot::updateNoticeDoAttClient() {
    auto* actor = mActor;
    if (ksys::act::isAttentionTargetActor(actor) && *mTresasureSpotType_m != 1)
        enableAttClient(actor, "NoticeDo");
    else
        disableAttClient(actor, "NoticeDo");
}

void TreasureSpot::leave_() {
    CommonPickedItem::leave_();
}

void TreasureSpot::loadParams_() {
    CommonPickedItem::loadParams_();
    getStaticParam(&mGetAttKeyForGuardian_s, "GetAttKeyForGuardian");
    getMapUnitParam(&mTresasureSpotType_m, "TresasureSpotType");
}

}  // namespace uking::ai
