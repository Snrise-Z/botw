#include "Game/Actor/AI/aiNPCClerkRoot.h"

#include "Game/UI/UiShopMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actInfoCommon.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/Actor/resResourceShop.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSystem.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

/// Returns the price adjustment that the shop's "Market" table applies to @a name, or 0 if the
/// table has no matching item.
// NON_MATCHING: register allocation and the formulation of the item-count check differ; the search
// logic is identical.
[[gnu::noinline]] s32 getPriceAdjustment(const NPCClerkRoot& clerk, const sead::SafeString& name) {
    const auto* shop = clerk.getActor()->getParam()->getRes().mShopData;
    if (!shop)
        return 0;

    const s32 idx = shop->findTableIndexOrNormal("Market");
    if (idx < 0)
        return 0;

    const auto& items = shop->getTables()[idx].items;
    for (s32 i = 0; i < items.size(); ++i) {
        const auto& item = items[i];
        if (item.name.ref() == name)
            return item.price_adjustment.ref();
    }

    return 0;
}

}  // namespace

NPCClerkRoot::NPCClerkRoot(const InitArg& arg) : NPCRoot(arg) {}

NPCClerkRoot::~NPCClerkRoot() = default;

bool NPCClerkRoot::init_(sead::Heap* heap) {
    if (!NPCRoot::init_(heap))
        return false;

    mResidentEvent.initWithName(mActor, mActor->getName(), "ClerkAsk");
    return true;
}

void NPCClerkRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCRoot::enter_(params);

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        const bool has_tag = ksys::act::hasTag(mActor, ksys::act::tags::GroupingDisplayItem);
        mIsGroupingDisplayItem =
            ksys::act::updateGroupingDisplayItem(mActor, &accessor, has_tag, nullptr, nullptr);
    }

    mActor->resetConnectedCalcChild(false);
    mIsEventCalled = false;

    if (mResidentEvent.isLoaded())
        return;

    auto* obj = mActor->getMapObject();
    if (!obj)
        return;

    auto* link_data = obj->getLinkData();
    if (!link_data)
        return;

    const auto& links = link_data->mLinksToSelf.links;
    for (s32 i = 0; i < links.size(); ++i) {
        if (links[i].type == ksys::map::MapLinkDefType::ForSale) {
            mResidentEvent.loadEvent();
            break;
        }
    }
}

void NPCClerkRoot::calc_() {
    NPCRoot::calc_();

    ksys::act::ActorLinkConstDataAccess accessor;
    const bool has_tag = ksys::act::hasTag(mActor, ksys::act::tags::GroupingDisplayItem);
    mIsGroupingDisplayItem =
        ksys::act::updateGroupingDisplayItem(mActor, &accessor, has_tag, nullptr, nullptr);
}

void NPCClerkRoot::leave_() {
    NPCRoot::leave_();

    if (mResidentEvent.isLoaded() && (isActorDeletedOrDeleting() || !isActorGoingBackToRootAi()))
        mResidentEvent.unloadEvent();

    if (auto* shop_mgr = uking::ui::UiShopMgr::instance())
        shop_mgr->resetClerkActor();
}

void NPCClerkRoot::onPreDelete() {
    NPCRoot::onPreDelete();

    if (mResidentEvent.isLoaded())
        mResidentEvent.unloadEvent();
}

bool NPCClerkRoot::hasPreDeleteCb() {
    return true;
}

// NON_MATCHING: the compiler assigns the SafeString/CallArg/Metadata stack slots in a different
// order, so the affected loads and stores use different frame-relative addressing, and a few stores
// are scheduled differently; the logic and the call sequence are identical.
bool NPCClerkRoot::handleMessage_(const ksys::Message& message) {
    if (NPCRoot::handleMessage_(message))
        return true;

    if (mIsEventCalled)
        return false;

    // The clerk only reacts to the message sent when the player asks to trade a placed item.
    if (message.getType().value != 0x8000070)
        return false;

    auto* actor = static_cast<ksys::act::Actor*>(message.getUserData());
    if (!actor)
        return false;

    // A mannequin shows the item named by its "SameGroupActorName" GParam; every other actor just
    // shows its own name.
    sead::SafeString item_name = actor->getName();
    if (ksys::act::hasTag(actor, ksys::act::tags::Mannequin)) {
        const auto& same_group_name =
            actor->getParam()->getRes().mGParamList->getSystem()->mSameGroupActorName.ref();
        if (!same_group_name.isEmpty())
            item_name = same_group_name;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    accessor.acquire(actor);
    const s32 stock_num = ksys::act::getPlacedItemStockNum(mActor, &accessor, nullptr, false);
    const s32 price =
        ksys::act::getItemBuyingPrice(ksys::act::InfoData::instance(), item_name.cstr()) +
        getPriceAdjustment(*this, item_name);

    ksys::gdt::setFlag_IsBuyPlacedItem(false);
    ksys::gdt::setFlag_IsOpenShopInfo_Demo(true);
    ksys::gdt::setFlag_ShopTradePrice(price);
    ksys::gdt::setFlag_Shop_PlacedItemStockNum(stock_num);
    ksys::gdt::setFlag_Shop_TradeItemNum(1);

    ksys::gdt::setStr64ByKey(actor->getName().cstr(), "PlacedItemName");
    ksys::gdt::setS32ByKey(price, "PlacedItemPrice");

    bool called = false;
    {
        ksys::evt::Metadata metadata(mActor->getName().cstr(), "ClerkAsk", "");
        metadata.setCurrentActor(actor);

        ksys::evt::CallArg arg;
        arg.mUserData = nullptr;
        arg.mIsAsync = true;
        arg.mMetadata = &metadata;
        arg.mActor = mActor;
        if (auto* event_mgr = ksys::evt::Manager::instance())
            called = event_mgr->callEvent(&arg);
    }
    mIsEventCalled = called;

    if (mIsEventCalled) {
        if (auto* shop_mgr = uking::ui::UiShopMgr::instance())
            shop_mgr->setClerkActor(actor);
    }

    return true;
}

void NPCClerkRoot::loadParams_() {
    NPCRoot::loadParams_();
}

}  // namespace uking::ai
