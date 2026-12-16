#include "Game/Actor/AI/aiCommonPickedItem.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Resource/Actor/resResourceDrop.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

CommonPickedItem::CommonPickedItem(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CommonPickedItem::~CommonPickedItem() {
    mGetActorNames.freeBuffer();
}

// NON_MATCHING: semantically identical; only the block layout and return-block merging differ from
// the original (the cold default-drop fallback block is placed inline instead of after the return
// block, and the two return-true blocks are merged).
bool CommonPickedItem::init_(sead::Heap* heap) {
    ksys::act::Actor* actor = getActor();

    // Items that were not dropped by another actor always stay a single item.
    if (!ksys::act::hasTag(actor, ksys::act::tags::GetAnotherActor)) {
        mNumLeft = 1;
        mNumRepeat = 1;
        return true;
    }

    if (mDropActor_m.isEmpty()) {
        ksys::res::Drop* drop = actor->getParam()->getRes().mDropTable;
        if (!drop)
            return false;

        const s32 table_idx = drop->findTableIndex(mDropTable_m);
        if (table_idx < 0)
            return false;

        const s32 repeat_num = drop->getRepeatNum(table_idx);
        mNumLeft = repeat_num;
        mNumRepeat = repeat_num;
        if (repeat_num < 1)
            return false;

        mGetActorNames.tryAllocBuffer(repeat_num, heap);
        if (!mGetActorNames.isBufferReady())
            return false;

        for (s32 i = 0; i < mNumRepeat; ++i)
            mGetActorNames[i].copy(drop->getRandomDropFromTable(table_idx));
    } else {
        mNumLeft = 1;
        mNumRepeat = 1;
        mGetActorNames.tryAllocBuffer(1, heap);
        if (!mGetActorNames.isBufferReady())
            return false;
        mGetActorNames[0].copy(mDropActor_m);
    }

    if (mGetActorNames.isBufferReady())
        return true;

    // No drop was set up; fall back to a single default drop actor.
    mNumLeft = 1;
    mNumRepeat = 1;
    mGetActorNames.tryAllocBuffer(1, heap);
    if (!mGetActorNames.isBufferReady())
        return false;

    mGetActorNames[0].copy(ksys::act::getDefaultDropActor());
    return true;
}

void CommonPickedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mGetActorNames.isBufferReady()) {
        mNumLeft = 1;
        mNumRepeat = 1;
    }

    mAttentionBinder.setActionCode(ksys::act::AttActionCode::Dummy);
    resetPickedItemLink();

    updateAttClients();
    updateNoticeDoAttClient();
    changeToNormalChild();
}

void CommonPickedItem::leave_() {
    ksys::act::disableAllAttClients(getActor());
}

void CommonPickedItem::calc_() {
    ksys::act::Actor* actor = getActor();
    mAttentionBinder.selectActionCodeFromClients(actor);

    // While the player's attention is not on the item, the "通常" child runs on its own; the item
    // only follows it once the child is done.
    if (!mAttentionBinder.mReceived && isCurrentChild("通常")) {
        if (ksys::act::ai::ActionBase* child = getCurrentChild()) {
            if (child->isFinished()) {
                setFinished();
                return;
            }
            if (child->isFailed()) {
                setFailed();
                return;
            }
        }
    }

    if (uking::act::isActorDeadOrDying(actor))
        disableAllAttClients();

    if (mNumLeft >= 1) {
        updateNoticeDoAttClient();

        // Stop being pickable as soon as the player looks away or the item was picked up.
        if (!ksys::act::isAttentionTargetActor(actor) && !isCurrentChild("通常")) {
            changeToNormalChild();
            return;
        }

        if (!mAttentionBinder.mReceived)
            return;

        // The get-item demo was started or the shop was notified; wait until that is done.
        if (mAttentionBinder.mIsGetItemDemoTriggered || mAttentionBinder.mIsBuyMessageSent)
            return;

        if (mAttentionBinder.getAttendingState() == 1) {
            ksys::act::Actor* picked_actor = getActor();
            resetPickedItemLink();

            if (--mNumLeft <= 0)
                ksys::act::disableAttClient(picked_actor, "NoticeDo");

            changeChild("サブボタン", nullptr);
            return;
        }

        changeToMainButtonChild();
        return;
    }

    // Every item has been picked up; only leave once the current child is done.
    if (!getCurrentChild()->isChangeable() && !getCurrentChild()->isFinished())
        return;
    if (isCurrentChild("消滅"))
        return;

    resetPickedItemLink();
    ksys::act::disableAllAttClients(getActor());
    changeChild("消滅", nullptr);
}

void CommonPickedItem::changeToMainButtonChild() {
    ksys::act::Actor* actor = getActor();

    resetPickedItemLink();

    if (--mNumLeft <= 0)
        ksys::act::disableAttClient(actor, "NoticeDo");

    disableAllAttClients();
    actor->emitBasicSigOn();

    if (mGetActorNames.isBufferReady()) {
        ksys::act::ai::InlineParamPack params;
        sead::FixedSafeString<64>& name = mGetActorNames[mNumRepeat - 1 - mNumLeft];
        const sead::SafeString key("GetActorName");
        params.addPointer(name.getBuffer(), key, ksys::AIDefParamType::String, -1);
        changeChild("メインボタン", &params);
    } else {
        changeChild("メインボタン", nullptr);
    }
}

void CommonPickedItem::changeToNormalChild() {
    resetPickedItemLink();
    updateAttClients();
    changeChild("通常", nullptr);
}

void CommonPickedItem::resetPickedItemLink() {
    mAttentionBinder.mReceived = false;
    mAttentionBinder.mLink.reset();

    // The resetPayload() call has to stay virtual as in the original; calling it directly on
    // mAttentionBinder would be devirtualised.
    uking::act::AttentionBinder& binder = mAttentionBinder;
    binder.resetPayload();
}

void CommonPickedItem::updateNoticeDoAttClient() {
    ksys::act::Actor* actor = getActor();
    if (*mCanGetOnBurning_s) {
        ksys::act::enableAttClient(actor, "NoticeDo");
        return;
    }

    ksys::chm::Object* object = actor->getChemicalObject(0);
    if (!object)
        return;

    if (object->getElementState() == 2) {
        // The item is burning; it cannot be picked up right now.
        disableAllAttClients();
        ksys::act::disableAttClient(actor, "NoticeDo");
    } else {
        updateAttClients();
        if (*mIsControlNoticeDo_s)
            ksys::act::enableAttClient(actor, "NoticeDo");
    }
}

void CommonPickedItem::updateAttClients() {
    ksys::act::Actor* actor = getActor();
    if (actor->getFadeOutDeleteType() != 0)
        return;

    ksys::act::enableAttClient(actor, "NameBalloon");
    ksys::act::enableAttClient(actor, "AutoAim");

    if (ksys::act::itemIsForSale(actor)) {
        ksys::act::enableAttClient(actor, "Buy");
        ksys::act::disableAttClient(actor, getAttClientNameMaybe());
    } else {
        ksys::act::enableAttClient(actor, getAttClientNameMaybe());
        ksys::act::disableAttClient(actor, "Buy");
    }
}

void CommonPickedItem::disableAllAttClients() {
    ksys::act::disableAllAttClients(getActor());
}

sead::SafeString& CommonPickedItem::getAttClientNameMaybe() {
    return mGetAttKeyName_s;
}

bool CommonPickedItem::handleMessage_(const ksys::Message& message) {
    if (!isCurrentChild("通常"))
        return false;

    ksys::act::Actor* actor = getActor();
    if (uking::act::isActorDeadOrDying(actor))
        return true;

    return uking::ai::handleGetItemMessage(message, mAttentionBinder, actor, nullptr);
}

void CommonPickedItem::loadParams_() {
    getStaticParam(&mCanGetOnBurning_s, "CanGetOnBurning");
    getStaticParam(&mIsControlNoticeDo_s, "IsControlNoticeDo");
    getStaticParam(&mGetAttKeyName_s, "GetAttKeyName");
    getMapUnitParam(&mIsPlayerPut_m, "IsPlayerPut");
    getMapUnitParam(&mDropTable_m, "DropTable");
    getMapUnitParam(&mDropActor_m, "DropActor");
    getAITreeVariable(&mGetNumLeft_a, "GetNumLeft");
}

}  // namespace uking::ai
