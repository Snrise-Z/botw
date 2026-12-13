#include "Game/Actor/Damage/actMasterSwordEvilSourceList.h"

#include <algorithm>

#include "Game/Actor/Damage/actMasterSwordEvilSource.h"
#include "Game/Actor/Player/actIPlayer.h"
#include "KingSystem/ActorSystem/actActorSystem.h"

namespace uking {

// NON_MATCHING: the vtable pointer loads are hoisted ahead of the moved this pointer and the
// member stores are scheduled differently; the initialised values are identical.
MasterSwordEvilSourceList::MasterSwordEvilSourceList() = default;

MasterSwordEvilSourceList::~MasterSwordEvilSourceList() = default;

// NON_MATCHING: the address of the list node is folded into a single member access (and the
// null check the original emitted around it is absent), and temporaries are allocated
// differently; the logic is identical.
void MasterSwordEvilSourceList::add(MasterSwordEvilSource* source) {
    const u32 idx = source->mCategory < 3 ? source->mCategory : 0;

    Bucket& bucket = mBuckets[idx];
    source->mOrder = 0;

    bucket.mLock.lock();

    bucket.mList.pushBack(&source->mListNode);
    if (auto* prev = bucket.mList.prev(&source->mListNode)) {
        if (prev->mData)
            source->mOrder = prev->mData->mOrder + 1;
    }

    source->mListId = mNextId;
    source->mBucketId = bucket.mNextId;
    ++mNextId;
    ++bucket.mNextId;

    bucket.mLock.unlock();
}

// NON_MATCHING: the early return shares the function epilogue and decrementing an order uses a
// subtract instead of adding a negative constant; the values are identical.
void MasterSwordEvilSourceList::remove(MasterSwordEvilSource* source) {
    const s32 idx = source->mCategory;
    if (idx > 2)
        return;

    Bucket& bucket = mBuckets[idx];
    bucket.mLock.lock();

    for (auto* node = bucket.mList.next(&source->mListNode); node; node = bucket.mList.next(node)) {
        MasterSwordEvilSource* s = node->mData;
        if (!s)
            break;
        --s->mOrder;
    }

    bucket.mList.erase(&source->mListNode);

    bucket.mLock.unlock();
}

// NON_MATCHING: the loop over the three buckets is lowered with a different instruction
// schedule; the result and control flow are identical.
f32 MasterSwordEvilSourceList::getNearestDist(bool useAll) {
    f32 distance = sead::Mathf::maxNumber();

    for (s32 i = 0; i < 3; ++i) {
        Bucket& bucket = mBuckets[i];
        bucket.mLock.lock();

        MasterSwordEvilSource* nearest = nullptr;
        if (useAll) {
            if (auto* node = bucket.mList.front())
                nearest = node->mData;
        } else {
            for (auto* node = bucket.mList.front(); node; node = bucket.mList.next(node)) {
                MasterSwordEvilSource* s = node->mData;
                if (!s)
                    break;
                if (!s->mInactive) {
                    nearest = s;
                    break;
                }
            }
        }

        if (nearest)
            distance = sead::Mathf::min(distance, nearest->mDistance);

        bucket.mLock.unlock();
    }

    return distance;
}

// NON_MATCHING: instruction scheduling and register allocation differ slightly; the computed
// distances, swaps and ordering are identical.
void MasterSwordEvilSourceList::updateDistance(const sead::Vector3f& pos,
                                               MasterSwordEvilSource* source) {
    const sead::Vector3f& player_pos =
        ksys::act::ActorSystem::instance()->getPlayerIPlayer()->getPlayerPosForPostCalc();

    const f32 dx = pos.x - player_pos.x;
    const f32 dy = pos.y - player_pos.y;
    const f32 dz = pos.z - player_pos.z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

    const u32 idx = source->mCategory < 3 ? source->mCategory : 0;

    Bucket& bucket = mBuckets[idx];
    bucket.mLock.lock();

    auto* prev = bucket.mList.prev(&source->mListNode);
    if (prev && prev->mData && prev->mData->mDistance > distance) {
        bucket.mList.swap(&source->mListNode, prev);
        std::swap(source->mOrder, prev->mData->mOrder);
    } else {
        auto* next = bucket.mList.next(&source->mListNode);
        if (next && next->mData && next->mData->mDistance < distance) {
            bucket.mList.swap(&source->mListNode, next);
            std::swap(source->mOrder, next->mData->mOrder);
        }
    }

    source->mDistance = distance;

    // The original asserts that the order values are consecutive.
    s32 index = 0;
    for (auto* node = bucket.mList.front(); node; node = bucket.mList.next(node)) {
        auto* s = node->mData;
        if (!s || s->mOrder != index)
            break;
        ++index;
    }

    bucket.mLock.unlock();
}

}  // namespace uking
