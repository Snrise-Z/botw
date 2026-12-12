#include "Game/Actor/actPlayerTrashCreateMgr.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actPlayerCreateUtils.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLimiter.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking {

// NON_MATCHING: the vtable store and the list self-links are ordered differently
SEAD_SINGLETON_DISPOSER_IMPL(CreatePlayerTrashActorMgr)

CreatePlayerTrashActorMgr::CreatePlayerTrashActorMgr() {
    mTracer.init("CreatePlayerTrashActorMgr");
}

CreatePlayerTrashActorMgr::~CreatePlayerTrashActorMgr() {
    mTracer.finish();
}

void CreatePlayerTrashActorMgr::init() {
    mDebugStub.init();
}

// NON_MATCHING: register allocation and the stack frame layout differ
void CreatePlayerTrashActorMgr::postCalc() {
    Slot* slot = slotFromNode(mUsedList.first());
    Slot* end = slotFromNode(mUsedList.endNode());
    while (slot != end) {
        sead::ListNode* node = &slot->mListNode;
        sead::ListNode* next = node->next();

        auto& handle = slot->mProcHandle;
        if (!handle.isAllocatedOrFailed()) {
            freeSlot(slot);
        } else if (handle.isProcReady()) {
            if (auto* actor = sead::DynamicCast<ksys::act::Actor>(handle.releaseAndWakeProc())) {
                ksys::act::ActorLimiter::instance()
                    ->get(ksys::act::ActorLimiter::Category::PlayerTrash)
                    .addActor(actor, true);

                sead::Matrix34f mtx = actor->getMtx();
                uking::act::dropActorFromPorchCalculateMtx(mtx, actor);
                actor->setMatrix(mtx, nullptr);
            }
            freeSlot(slot);
        } else if (handle.hasProcCreationFailed()) {
            handle.deleteProc();
            handle.isProcCreationCancelled();
            freeSlot(slot);
        }

        slot = slotFromNode(next);
    }
}

// NON_MATCHING: register allocation and the stack frame layout differ
void CreatePlayerTrashActorMgr::trashItem(const sead::SafeString& name, s32 life,
                                          const uking::act::WeaponModifierInfo* modifier,
                                          const sead::SafeString& caller, f32 offset_y,
                                          f32 offset_z) {
    auto scope = mTracer.trace()->makeScope("requestCreate", caller, 1);

    Slot* slot = nullptr;
    if (mUsedList.numUsed() < mPool.capacity())
        slot = allocSlot();
    if (!slot)
        slot = recycleSlot();
    if (!slot)
        return;

    ksys::act::ActorLinkConstDataAccess access;
    uking::act::PlayerInfo::getPlayerMaybe(&access);

    sead::Matrix34f mtx = access.getActorMtx();
    sead::Vector3f pos(0.0f, offset_y, offset_z);
    pos.mul(mtx);

    sead::Vector3f drop_pos;
    uking::act::adjustItemDropPosToGround(&drop_pos, pos);
    mtx.setTranslation(drop_pos);

    uking::act::requestCreateWeaponByRawLife(
        name.cstr(), mtx, 1.0, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &slot->mProcHandle, life, false, modifier, 2, 2);

    slot->mName.copy(name.cstr(), -1);
}

}  // namespace uking
