#pragma once

#include <basis/seadNew.h>
#include <container/seadPtrArray.h>
#include "Game/Actor/Action/actionMessageReceiverBroadCastUnregister.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
namespace act {
class Actor;
namespace ai {
class ActionBase;
}  // namespace ai
}  // namespace act
}  // namespace ksys

namespace uking::ai {
class MoveAndFreeFallGondola;
}  // namespace uking::ai

namespace uking::action {

/// Creates the gondolas of the DLC gondola shrine quest.
///
/// The tag spawns a group of gondolas one after the other (the last one, at offset time 0, is
/// requested on entering the action and then re-requested whenever the interval has elapsed) and
/// forwards the messages the gondolas exchange with each other.
class DgnObjDlcGondolaCreateTag : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DgnObjDlcGondolaCreateTag, ksys::act::ai::Action)
public:
    explicit DgnObjDlcGondolaCreateTag(const InitArg& arg);
    ~DgnObjDlcGondolaCreateTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

private:
    /// Fixed-size pool of BaseProcLinks that are stored inline in the action.
    /// Unused slots are threaded into a free list through their first word.
    template <s32 N>
    class LinkPool {
    public:
        LinkPool() {
            mFreeList = mSlotStorage[0].get();
            for (s32 i = 0; i < N - 1; ++i)
                mSlotStorage[i].nextFree() = mSlotStorage[i + 1].get();
            mSlotStorage[N - 1].nextFree() = nullptr;
            mSlots = mSlotStorage[0].get();
            mLinks.setBuffer(N, mSlotPtrs);
        }

        s32 size() const { return mLinks.size(); }
        bool isFull() const { return mLinks.isFull(); }

        ksys::act::BaseProcLink* operator[](s32 index) const { return mLinks[index]; }

        /// Takes a slot from the free list and constructs a link in it.
        /// @return the new link, or nullptr if the pool is full.
        ksys::act::BaseProcLink* alloc() {
            if (mLinks.isFull())
                return nullptr;

            auto* link = mFreeList;
            if (link)
                mFreeList = *reinterpret_cast<ksys::act::BaseProcLink**>(link);
            return new (link) ksys::act::BaseProcLink();
        }

        /// Returns the @a count links starting at @a index to the free list and removes them
        /// from the link array.
        void release(s32 index, s32 count) {
            if (index < mLinks.size()) {
                for (s32 i = index; i < index + count; ++i) {
                    auto* link = mLinks.unsafeAt(i);
                    link->reset();
                    *reinterpret_cast<ksys::act::BaseProcLink**>(link) = mFreeList;
                    mFreeList = link;
                }
            }
            mLinks.erase(index, count);
        }

        sead::PtrArray<ksys::act::BaseProcLink> mLinks;  // 0x00

    private:
        /// Storage for one link. The link is only constructed while it is in the link array.
        struct Slot {
            alignas(ksys::act::BaseProcLink) u8 mData[sizeof(ksys::act::BaseProcLink)];

            ksys::act::BaseProcLink* get() {
                return reinterpret_cast<ksys::act::BaseProcLink*>(mData);
            }

            ksys::act::BaseProcLink*& nextFree() {
                return *reinterpret_cast<ksys::act::BaseProcLink**>(mData);
            }
        };

        ksys::act::BaseProcLink* mFreeList = nullptr;  // 0x10
        ksys::act::BaseProcLink* mSlots = nullptr;     // 0x18
        Slot mSlotStorage[N];                          // 0x20
        ksys::act::BaseProcLink* mSlotPtrs[N];
    };

    static constexpr s32 cNumGondolas = 5;

    /// Acquires links to the actors whose Reference link points at this actor.
    void acquireReferenceLinks();
    /// Requests the creation of a gondola with the given @a offset_time using @a handle.
    void requestCreateGondola(ksys::act::BaseProcHandle* handle, f32 offset_time);
    /// Registers the gondola created through @a handle, if it is ready.
    void registerCreatedGondola(ksys::act::BaseProcHandle* handle);
    /// Forwards @a message to the gondola that @a link points to.
    void forwardMessageToGondola(ksys::act::BaseProcLink* link, const ksys::Message& message);
    /// Returns the first descendant of @a action that is a MoveAndFreeFallGondola.
    uking::ai::MoveAndFreeFallGondola*
    findDescendantOfTypeRecursive(ksys::act::ai::ActionBase* action);

    // static_param at offset 0x20
    sead::SafeString mActorName_s{};
    // map_unit_param at offset 0x30
    const float* mIntervalTime_m{};
    // map_unit_param at offset 0x38
    const float* mRailMoveSpeed_m{};

    // 0x40: links to the gondolas that this tag created.
    LinkPool<32> mCreatedGondolaLinks;
    // 0x360: links to the gondolas placed in the map that reference this tag.
    LinkPool<64> mReferencingGondolaLinks;

    // 0x980: handles used to create the first five gondolas, and 0x9d0: the handle of the
    // gondola that is created at the end of each interval.
    ksys::act::BaseProcHandle mGondolaHandles[cNumGondolas + 1];
    // 0x9e0: receives the unregister messages sent by the gondolas.
    MessageReceiverBroadCastUnregister mReceiver;
    // 0xa30: time elapsed since the last gondola was requested.
    f32 mIntervalTimer = 0.0f;
};
KSYS_CHECK_SIZE_NX150(DgnObjDlcGondolaCreateTag, 0xa38);

}  // namespace uking::action
