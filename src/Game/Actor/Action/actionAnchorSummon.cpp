#include "Game/Actor/Action/actionAnchorSummon.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorInstParams.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

AnchorSummon::AnchorSummon(const InitArg& arg) : StopBase(arg) {}

AnchorSummon::~AnchorSummon() {
    mSenders.freeBuffer();
    mProcs.freeBuffer();
}

// NON_MATCHING: the message sender initialisation loop is compiled with an extra empty-range test
// and a different register allocation; the logic is identical.
bool AnchorSummon::init_(sead::Heap* heap) {
    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return true;

    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return true;

    const s32 num = link_data->mObjects.size();
    if (num < 1)
        return true;

    auto** objects = link_data->mObjects.getBufferPtr();
    s32 count = 0;
    for (s32 i = 0; i < num; ++i) {
        if (sead::SafeString(objects[i]->getUnitConfigName()) == "EnemySummonPoint")
            ++count;
    }

    if (count < 1)
        return true;

    mSenders.tryAllocBuffer(count, heap);
    for (s32 i = 0; i < count; ++i)
        mSenders[i].mTransceiver = &mActor->getMessageTransceiver();

    mProcs.tryAllocBuffer(count, heap);
    return true;
}

// NON_MATCHING: register allocation and instruction scheduling differ; the logic is identical.
void AnchorSummon::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
    mFlags.reset(Flag::Changeable);
    mAnyActorCreated = false;

    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return;

    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return;

    const s32 num = link_data->mObjects.size();
    if (num < 1)
        return;

    auto** objects = link_data->mObjects.getBufferPtr();
    s32 index = 0;
    for (s32 i = 0; i < num; ++i) {
        auto* object = objects[i];
        if (sead::SafeString(object->getUnitConfigName()) == "EnemySummonPoint") {
            sead::Vector3f pos = object->getTranslate();
            requestCreateSummonActor(pos, index);
            ++index;
        }
    }
}

void AnchorSummon::leave_() {
    StopBase::leave_();
}

void AnchorSummon::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mSummonActor_d, "SummonActor");
    getDynamicParam(&mSummonActorEquip1_d, "SummonActorEquip1");
    getDynamicParam(&mSummonActorEquip2_d, "SummonActorEquip2");
}

// NON_MATCHING: register allocation, stack frame layout and instruction scheduling differ;
// the logic is identical.
void AnchorSummon::calc_() {
    StopBase::calc_();

    if (!isFinishedAS(0, 0))
        return;

    const s32 num = mProcs.size();
    auto* map_object = mActor->getMapObject();
    auto* link_data = map_object ? map_object->getLinkData() : nullptr;

    for (s32 i = 0; i < num; ++i) {
        if (mProcs[i].isProcReady()) {
            auto* proc = mProcs[i].releaseAndWakeProc();
            auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
            if (!actor)
                continue;

            actor->clearFadeInCreate();

            auto& sender = mSenders[i];
            sender.mPayload.lock.lock();
            sender.mPayload.link.acquire(actor, false);
            sender.mPayload.lock.unlock();

            if (link_data) {
                auto& objects = link_data->mObjects;
                auto** object_list = objects.getBufferPtr();
                for (s32 j = 0, n = objects.size(); j < n; ++j) {
                    ksys::act::ActorLinkConstDataAccess accessor;
                    object_list[j]->getActorWithAccessor(accessor);
                    if (accessor.hasProc())
                        sender.sendMessageToAccessor(accessor, true);
                }
            }

            mAnyActorCreated = true;
        } else if (!mProcs[i].hasProcCreationFailed()) {
            if (mProcs[i].isAllocatedOrFailed())
                return;
        }
    }

    if (mAnyActorCreated)
        setFinished();
    else
        setFailed();
}

// NON_MATCHING: the helper that builds the rotation matrix is called without its unused fifth
// argument and the register allocation around the instance parameter pack differs; the logic is
// identical.
void AnchorSummon::requestCreateSummonActor(const sead::Vector3f& pos, s32 index) {
    sead::Vector3f dir = *uking::ai::getEnemyTargetPos(mActor);
    dir -= pos;
    dir.normalize();

    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, dir, sead::Vector3f::ey, pos);

    sead::Vector3f rotation;
    mtx.getRotation(rotation);

    uking::act::ActorInstParams pack;
    pack->addPosition(pos);
    pack->addRotation(rotation);
    pack->add(6, "@I");

    if (!mSummonActorEquip1_d.isEmpty())
        pack->add(mSummonActorEquip1_d, "EquipItem1");
    if (!mSummonActorEquip2_d.isEmpty())
        pack->add(mSummonActorEquip2_d, "EquipItem2");

    ksys::act::ActorCreator::instance()->requestCreateActor(
        mSummonActor_d.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mProcs[index], &pack, nullptr, 1);
}

}  // namespace uking::action
