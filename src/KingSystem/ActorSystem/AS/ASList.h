#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/AS/ASEventList.h"
#include "KingSystem/ActorSystem/AS/asElement.h"
#include "KingSystem/ActorSystem/AS/asFrameCtrl.h"
#include "KingSystem/ActorSystem/AS/asPoseBuffer.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysIModelAnimationCallback.h"

#include <nn/g3d/g3d_AnimObj.h>

namespace gsys {
class Model;
}  // namespace gsys

namespace ksys {
namespace res {
class AS;
}  // namespace res

namespace as {

/// One entry of ASList's work table. Holds the animation slots, their frame controllers and the
/// slot index table of one sequence set.
class WorkEntry {
public:
    WorkEntry();
    ~WorkEntry();

private:
    friend class ASList;
    friend void finalizeASWorkTable(WorkEntry* entry);

    /// One slot of the work table. Only the size is known so far.
    struct Slot {
        u8 _0;   // 0x00
        u8 _1;   // 0x01
        u8 _2;   // 0x02
        u8 _3;   // 0x03
        u32 _4;  // 0x04
        u32 _8;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Slot, 0x0c);

    u32 mSlotNum;            // 0x00
    Slot* mSlots;            // 0x08
    u32 mFrameCtrlNum;       // 0x10
    FrameCtrl* mFrameCtrls;  // 0x18
    u32 mSlotIndexNum;       // 0x20
    u8* mSlotIndices;        // 0x28
    u64 _30;                 // 0x30
};
KSYS_CHECK_SIZE_NX150(WorkEntry, 0x38);

/// Frees the resources of one entry of ASList's work table.
void finalizeASWorkTable(WorkEntry* entry);

/// Walks the list of objects pointed to by @a list and deletes them.
void destroyObjectList(void** list);

/// Links the animation of the sequence at (@a anim_set_idx, @a anim_seq_idx) in @a anim_list to
/// the frame range of the sequence at (@a range_set_idx, @a range_seq_idx) in @a range_list.
void linkSequences(ASList* anim_list, ASList* range_list, s32 anim_set_idx, s32 range_set_idx,
                   s32 anim_seq_idx, s32 range_seq_idx);

/// Constructs the names of the eight slots stored at @a names.
void initSlotNames(void* names);

/// Callback used by ASList::getSequenceValue to read the current frame of a sequence slot.
f32 getSlotFrame(void* slot);
/// Callback used by ASList::getSequenceValue to read the start frame of a sequence slot.
f32 getSlotStartFrame(void* slot);
/// Callback used by ASList::getSequenceValue to read the frame rate of a sequence slot.
f32 getSlotFrameRate(void* slot);
/// Callback used by ASList::getSequenceValue to read the end frame of a sequence slot.
f32 getSlotEndFrame(void* slot);

/// Callback used by ASList::invokeSequenceCallback to test the state of an AS entry.
bool isEntryState(void* entry, const void* arg, s32 id, bool only_active);

/// Callbacks used by ASList::collectASEvents to collect the animation events of a sequence into a
/// list. Each variant only collects the events with the given @a id whose flag mask has the flag
/// bit the variant is named after set (FirstSlot = bit 0, SecondSlot = bit 1, ThirdSlot = bit 2,
/// FourthSlot = bit 3); what those flag bits stand for is not known yet. Every matching event is
/// appended to @a list as an ASEvent, and the function returns whether any event was collected.
/// When @a only_active is set, sequences whose animation weight is zero are skipped.
/// Matches the events whose flag mask has bit 0 set.
bool collectASEventsForFirstSlot(void* entry, const void* list, s32 id, bool only_active);
/// Matches the events whose flag mask has bit 1 set.
bool collectASEventsForSecondSlot(void* entry, const void* list, s32 id, bool only_active);
/// Matches the events whose flag mask has bit 2 set.
bool collectASEventsForThirdSlot(void* entry, const void* list, s32 id, bool only_active);
/// Matches the events whose flag mask has bit 3 set.
bool collectASEventsForFourthSlot(void* entry, const void* list, s32 id, bool only_active);

/// Callbacks used by ASList::invokeSequenceCallback to look up the animation event with the given
/// @a id on a sequence. Each variant only matches the events whose flag mask has the flag bit the
/// variant is named after set (FirstSlot = bit 0, SecondSlot = bit 1, ThirdSlot = bit 2,
/// FourthSlot = bit 3); what those flag bits stand for is not known yet. If a matching event
/// exists, its name and value are copied into @a arg and the function returns true. When
/// @a only_active is set, sequences whose animation weight is zero are skipped.
/// Matches the events whose flag mask has bit 0 set.
bool getASEventForFirstSlot(void* entry, const void* arg, s32 id, bool only_active);
/// Matches the events whose flag mask has bit 1 set.
bool getASEventForSecondSlot(void* entry, const void* arg, s32 id, bool only_active);
/// Matches the events whose flag mask has bit 2 set.
bool getASEventForThirdSlot(void* entry, const void* arg, s32 id, bool only_active);
/// Matches the events whose flag mask has bit 3 set.
bool getASEventForFourthSlot(void* entry, const void* arg, s32 id, bool only_active);

class ASList : public gsys::IModelAnimationCallback {
public:
    // ASList is registered as the callback of the actor's gsys::ModelAnimation
    // (ModelAnimation::mCallback). The model animation invokes these functions while it applies
    // the model's animations; only the blend weight calculation does anything, the notifications
    // are ignored.

    void onSkeletalAnmApplied(gsys::ModelAnimation* animation, gsys::ModelNW* model,
                              gsys::AnimationAccessKey<gsys::SkeletalAnmType> key,
                              nn::g3d::SkeletalAnimObj* anim_obj) override;
    void onSkeletalAnmBlended(gsys::ModelAnimation* animation, gsys::ModelNW* model,
                              nn::g3d::SkeletalAnimBlender* blender) override;
    /// Adds the blend weights that the actor's partial animations assign to the bone
    /// @a arg.mBoneIndex of the skeletal animation in the slot @a skeletal_anm_index.
    void
    calculateBlendBoneWeight(gsys::ModelAnimation* animation, gsys::ModelNW* model,
                             u16 skeletal_anm_index,
                             nn::g3d::ICalculateBlendWeightCallback::CallbackArg& arg) override;
    void onMaterialAnmApplied(gsys::ModelAnimation* animation,
                              gsys::AnimationAccessKey<gsys::MaterialAnmType> key, s32 index,
                              nn::g3d::AnimObj* anim_obj) override;
    void onFvbAnmApplied(gsys::ModelAnimation* animation,
                         gsys::AnimationAccessKey<gsys::MaterialAnmType> key, s32 index,
                         nn::g3d::AnimObj* anim_obj) override;

    ASList();
    virtual ~ASList();

    /// Returns the name of the AS currently assigned to the sequence at the given indices, or an
    /// empty string if there is no such sequence.
    const sead::SafeString& getCurrentASName(s32 set_idx, s32 seq_idx) const;

    /// Returns the string currently stored on the object registered under @a object_id, or an
    /// empty string if no such object exists. The original implementation ignores @a flags.
    const char* getObjectName(s32 object_id, bool flags) const;

    /// Invokes @a func on the sequence at (@a seq_set_idx, @a seq_idx) with @a value as its
    /// argument.
    void invokeSequenceFunction(s32 seq_set_idx, s32 seq_idx, void (Sequence::*func)(f32),
                                f32 value);

    /// Returns the number of sequences in the sequence set @a set_idx, or 0 if there is no such
    /// sequence set.
    s32 getNumSequences(s32 set_idx) const {
        if (set_idx < mSequenceSets.size())
            return mSequenceSets[set_idx].mSequences.size();
        return 0;
    }

    /// Returns the name of the animation currently playing on the sequence at the given indices,
    /// or nullptr if the sequence does not exist or has no animation loaded.
    const sead::SafeString* getPlayingASName(s32 set_idx, s32 seq_idx) const {
        const SequenceSet* sets = mSequenceSets.getBufferPtr();
        if (!sets)
            return nullptr;

        const Sequence* seqs = sets[set_idx].mSequences.getBufferPtr();
        if (!seqs)
            return nullptr;

        const AnimationAssetHeader* animation = seqs[seq_idx].mSkeletalAnm;
        if (!animation)
            return nullptr;

        return &animation->mPlayingName;
    }

    /// Finds the sequence at (@a seq_set_idx, @a seq_idx) and invokes @a func on it.
    /// Returns whether the sequence exists and @a func returned true.
    bool invokeSequenceFunction(s32 seq_set_idx, s32 seq_idx, bool (Sequence::*func)() const) const;

    /// Whether the animation on the sequence at (@a set_idx, @a seq_idx) has finished.
    /// No such sequence also counts as finished.
    bool isASFinished(s32 set_idx, s32 seq_idx) const;

    /// Returns whether the state flag @a flag is set on the object registered under the actor's
    /// state index. The state key is unused by the original implementation.
    bool isObjectState(s32 /*state*/, s32 flag) const;

    /// Finds the sequence at (@a seq_set_idx, @a seq_idx) and invokes @a func on it.
    /// @a id, @a arg and @a only_active are forwarded to @a func, which operates on one AS entry
    /// of that sequence. @a sequence_offset adjusts the object @a func is called on; when its low
    /// bit is set @a func is a vtable offset rather than a function pointer.
    /// Returns whether the sequence exists and @a func returned true.
    bool invokeSequenceCallback(s32 id, const void* arg, s32 seq_set_idx, s32 seq_idx,
                                bool (*func)(void*, const void*, s32, bool), s64 sequence_offset,
                                bool only_active) const;

    /// Invokes @a func on every sequence and returns whether any invocation returned true.
    /// @a id, @a arg and @a only_active are forwarded to @a func, which operates on one AS entry
    /// of a sequence. @a sequence_offset adjusts the object @a func is called on like in
    /// invokeSequenceCallback().
    bool invokeSequenceCallbackOnAnySequence(s32 id, const void* arg,
                                             bool (*func)(void*, const void*, s32, bool),
                                             s64 sequence_offset, bool only_active) const;

    /// Clears @a events and collects the events of the sequence at (@a seq_set_idx, @a seq_idx)
    /// into it by invoking @a func on the sequence's AS entries. The remaining arguments work as in
    /// invokeSequenceCallback(). Returns whether the sequence exists and @a func returned true.
    bool collectASEvents(ASEventList* events, s32 id, s32 seq_set_idx, s32 seq_idx,
                         bool (*func)(void*, const void*, s32, bool), s64 sequence_offset,
                         bool only_active) const;

    /// Invokes the f32-returning callback @a callback on the sequence at (@a seq_set_idx,
    /// @a seq_idx) and returns its result, or 0 if the sequence does not exist.
    /// @a sequence_offset adjusts the object the callback is invoked on; when its low bit is set
    /// @a callback is a vtable offset rather than a function pointer.
    f32 getSequenceValue(s32 seq_set_idx, s32 seq_idx, f32 (*callback)(void*), s64 sequence_offset);
    /// Returns the progress (0..1) of the animation sequence at the given indices.
    f32 getSequenceProgress(s32 set_idx, s32 seq_idx, bool use_loop);
    /// Refreshes and returns the velocity (the accumulated animation root motion) that the current
    /// animation is driving the object with.
    sead::Vector3f& getAnimDrivenMoveVec();
    /// Refreshes and returns the rotation (the accumulated animation root rotation) that the
    /// current animation is driving the object with.
    sead::Vector3f& getAnimDrivenRotVec();
    /// Computes the animation-driven transform of the sequence set at @a frame into @a out.
    /// @a use_loop is forwarded to the sequence's anim-driven motion computation.
    /// The body (0x710115d4a4) has not been decompiled yet; only its signature is known.
    void getAnimDrivenMtx(sead::Matrix34f* out, bool use_loop, f32 frame);

    /// Resolves the bone named by @a key on the model and stores its name and index.
    void setBone(const gsys::BoneAccessKey& key);

    /// Attaches the AS list to the bone named @a bone_name, so that the anim-driven motion of the
    /// AS is applied relative to that bone. The first attachment remembers the current bone name,
    /// which resetBone() restores; every attachment increments a reference count.
    /// The body (0x710115ce44) has not been decompiled yet; only its signature is known.
    void setBone(const sead::SafeString& bone_name);

    /// Detaches the AS list from the bone it was attached to by setBone(const sead::SafeString&).
    /// Once the last attachment has been detached, the bone name and index that were saved by
    /// setBone() are restored.
    /// The body (0x710115d0ac) has not been decompiled yet; only its signature is known.
    void resetBone();

    /// Re-resolves #mBoneIndex from the saved bone name, or sets it to -1 if the name is empty.
    /// The body (0x710115cd0c) has not been decompiled yet; only its signature is known.
    void updateBoneIndex();

    /// Collects the animation bind targets of every sequence set, applies them to the model's
    /// animation and drops the bind entries that are no longer targeted. @a force is stored in the
    /// bind target context; its meaning is not known yet.
    /// The body (0x710115c7a8) has not been decompiled yet; only its signature is known.
    void updateAnmBindTargets(bool force);

    /// Applies the animations of the sequence sets to the model. When @a material_anm_only is set
    /// only the material animations are applied, otherwise the skeletal animations are applied as
    /// well and the AS list is flagged as having partially animated the model. The first argument
    /// is unused by the original implementation.
    /// The body (0x710115c8d8) has not been decompiled yet; only its signature is known.
    void applyAnimationToModel(s32 unused, bool material_anm_only);

    /// Reads the local matrix of the bone the AS list is attached to into mMatrix and resets that
    /// bone's local rotation and translation to identity.
    /// The body (0x710115c934) has not been decompiled yet; only its signature is known.
    void updateMatrixFromBoneAndResetBone();

    /// Sets the model effect amount of the animation of every sequence of the AS list to @a amount.
    /// Negative values are ignored.
    /// The body (0x710115f228) has not been decompiled yet; only its signature is known.
    void setModelEffectAmountAll(f32 amount);

    /// Stores @a value on the AS object registered under @a object_id. Returns whether the object
    /// exists, i.e. whether the value was stored. The original implementation ignores the second
    /// argument (flags).
    bool setObjectValue(s32 object_id, s32 /*flags*/, f32 value);

    /// Like setObjectValue() but clamps @a value to 1.0 when @a clamp is set. The @a flags
    /// argument is ignored; it is present in the original signature.
    /// The body (0x710115efd0) has not been decompiled yet; only its signature is known.
    bool setObjectValueClamped(s32 object_id, f32 value, bool clamp, s32 flags);

    /// Sets @a value on the animation of the sequence at (@a set_idx, @a seq_idx).
    void setSequenceValue(s32 set_idx, s32 seq_idx, f32 value);

    /// Links the animation of the sequence at (@a anim_set_idx, @a anim_seq_idx) to the frame
    /// range of the sequence at (@a range_set_idx, @a range_seq_idx) of this list.
    void linkSequences(s32 anim_set_idx, s32 range_set_idx, s32 anim_seq_idx, s32 range_seq_idx);

    /// Sets the weight of the animation of the sequence at (@a set_idx, @a seq_idx). When the
    /// sequence set is bound to the bone pair of this list, the pending partial animation update
    /// is dropped.
    void setSequenceWeight(s32 set_idx, s32 seq_idx, f32 weight) const;

    /// Returns whether the frame @a frame of the animation at (@a set_idx, @a seq_idx) lies in the
    /// range of the sequence that the sequence was linked to. No such sequence also counts as
    /// being out of range.
    bool isFrameInRange(s32 set_idx, s32 seq_idx, f32 frame) const;

    /// Starts the animation @a animation on the sequence at (@a set_idx, @a seq_idx), starting at
    /// @a start_frame with blend weight @a blend. When @a save_pose is set, the current pose is
    /// saved before the sequence is reset so the new animation can blend from it.
    void startAnimationMaybe(f32 start_frame, f32 blend, const sead::SafeString& animation,
                             int set_idx, int seq_idx, bool save_pose);

    /// Plays the animation @a name on the sequence at (@a slot, @a seq_bank), synchronising its
    /// state with the sequence at (@a slot2, @a seq_bank2).
    void playAS(const sead::SafeString& name, s32 slot, s32 slot2, s32 seq_bank, s32 seq_bank2);

    /// Plays the animation @a name on the sequence that contains it, starting at @a start_frame.
    /// Returns the index of the sequence that was started, or 0 if none matched.
    s32 playAS(const sead::SafeString& name, f32 start_frame);
    /// Sets @a value on the object registered under @a object_id.
    bool goLimpFromHeadShotMaybe(u32 object_id, const sead::SafeString& value, u32 /*unused*/);

    /// Returns whether an animation with the given name exists in the animation list.
    bool hasAS(const sead::SafeString& name);

    /// Resets the animation sequence at the given indices. Returns whether it existed.
    bool resetSequence(s32 seq_set_idx, s32 seq_idx, bool flag);

    /// Resets the animation of every sequence of every sequence set to its initial state: the
    /// animation objects are released, the blend weights are set to 1 and the state flags are
    /// reset. Used before an action starts a new animation from scratch.
    /// The body (0x710115a9c0) has not been decompiled yet; only its signature is known.
    void resetAllSequences();

    /// Turns the state flag @a flag on or off on the object registered for the actor's AS state.
    /// Returns whether the object exists. The original implementation ignores the state key and
    /// the trailing argument.
    bool setObjectStateFlag(s32 /*state*/, s32 flag, bool on, s32 /*unused*/);

    /// A group of animation sequences belonging to one model.
    class SequenceSet {
    public:
        ~SequenceSet();

        /// Resets the partial animation bind flag index.
        void resetBindFlags();

        /// Adds a bind flag for the bone referenced by @a key.
        void setBindFlag(const gsys::BoneAccessKey& key, nn::g3d::AnimObj::BindFlag flag,
                         bool recursible);

        /// Applies the bind flags that were added with setBindFlag().
        void applyBindFlags(bool recursible);

    private:
        friend class ASList;

        u8 _0[0x14];  // 0x00
        /// Progress (0..1) of the animation assigned to this sequence set; 1 means it has
        /// reached its end.
        f32 mProgress = 0.0f;               // 0x14
        u8 _18[8];                          // 0x18
        sead::Buffer<Sequence> mSequences;  // 0x20
        void* _30 = nullptr;                // 0x30
        u8 _38[0x18];                       // 0x38

    public:
        /// Progress (0..1) of the animation assigned to this sequence set; 1 means it has
        /// reached its end.
        f32 getProgress() const { return mProgress; }
    };
    static_assert(sizeof(SequenceSet) == 0x50);

    sead::Buffer<SequenceSet>& getSequenceSets() { return mSequenceSets; }
    const sead::Buffer<SequenceSet>& getSequenceSets() const { return mSequenceSets; }

    /// Resets the partial animation bind flags of the sequence set for @a anm_target_idx.
    void resetPartialBindFlags(s32 anm_target_idx);

    /// Applies the partial animation bone targets defined in the actor's ModelList to every
    /// sequence set.
    void applyPartialAnmBoneTargets();

    /// Applies the base partial animation bone targets to every sequence set.
    void applyBasePartialAnmBoneTargets(bool recursible);

private:
    /// Resets/tears down the sequence state. Defined out of line in the original.
    void reset(bool skipSequenceSets);

    /// One entry of the handle list.
    class ObjectHandle {
    public:
        /// Destroys the objects and releases their buffer.
        void clear() {
            for (auto& object : mObjects) {
                delete object;
                object = nullptr;
            }
            mObjects.freeBuffer();
        }

        ~ObjectHandle() { clear(); }

    private:
        friend class ASList;

        sead::Buffer<Element*> mObjects;  // 0x00
        u64 _10 = 0;                      // 0x10
    };
    static_assert(sizeof(ObjectHandle) == 0x18);

    /// A named slot of the sequence list.
    struct NameEntry {
        void* _0;                         // 0x00
        sead::FixedSafeString<32> mName;  // 0x08
    };
    static_assert(sizeof(NameEntry) == 0x40);

    /// Base of the objects stored in mObjects; only the virtual destructor is needed here.
    class Object {
    public:
        virtual ~Object() = default;
    };

public:
    gsys::Model* mModel = nullptr;             // 0x08
    u32 mFlags = 0;                            // 0x10
    s16 mBoneIndex = -1;                       // 0x14
    s16 mBoneIndex2 = -1;                      // 0x16
    sead::FixedSafeString<16> mBoneName;       // 0x18
    sead::FixedSafeString<16> mNodeName;       // 0x40
    sead::Vector3f mVecA;                      // 0x68
    sead::Vector3f mVecB;                      // 0x74
    sead::Matrix34f mMatrix;                   // 0x80
    PoseBuffer* mPoseBuffer = nullptr;         // 0xb0
    sead::Buffer<SequenceSet> mSequenceSets;   // 0xb8
    sead::Buffer<Sequence*> mSequences;        // 0xc8
    void* mRes = nullptr;                      // 0xd8
    sead::Buffer<void*> mObjects;              // 0xe0
    sead::SafeArray<s8, 0x43> mObjectIndices;  // 0xf0
    u8 _133[5];                                // 0x133
    sead::Buffer<ObjectHandle> mHandles;       // 0x138
    void* mList = nullptr;                     // 0x148
    sead::Buffer<WorkEntry> mWorkTable;        // 0x150
    u16 mFlag160 = 0;                          // 0x160
    u8 mFlag162 = 0;                           // 0x162
    u8 mFlag163 = 0;                           // 0x163
    u8 _164[4];                                // 0x164
    void* mList168 = nullptr;                  // 0x168
    u8 mFlag170 = 0;                           // 0x170
    u8 _171[7];                                // 0x171
    void* mList178 = nullptr;                  // 0x178
    u8 mFlag180 = 1;                           // 0x180
    u8 _181[7];                                // 0x181
    // Storage for the eight NameEntry slots; the name objects in it are constructed by
    // initSlotNames.
    alignas(8) u8 mNamesBuffer[0x200];  // 0x188
};
KSYS_CHECK_SIZE_NX150(ASList, 0x388);

}  // namespace as
}  // namespace ksys
