#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadPtrArray.h>
#include <container/seadTreeNode.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"
#include "aal/IDuckingSource.h"
#include "aal/SoundParam.h"

namespace sead {
class Heap;
}

namespace aal {

class GroupCallback;
class GroupDucker;
class GroupLimiter;

/// A node in the sound group tree. The concrete group kinds derive from this class and implement
/// the sound bookkeeping and the tree ordering hooks.
class Group : public FixedNamedObj<32>,
              public IDuckingSource,
              public sead::TTreeNode<Group*>,
              public sead::hostio::Node {
public:
    SEAD_RTTI_BASE(Group);

    /// How the ducking volume is combined with the volumes of other groups.
    enum class DuckingMode : s32 {
        Multiply = 0,
        Min = 1,
    };

    Group();
    ~Group() override;

    // Virtual functions implemented by the concrete group kinds.
    virtual void stopAllSound(f32 fade_time) = 0;
    virtual void pauseAllSound(bool, f32) = 0;
    virtual void pauseAllSound(sead::BitFlag<u8>, bool, f32) = 0;
    virtual void allowEmit(bool) = 0;
    virtual void allowEmit(sead::BitFlag<u8>, bool) = 0;
    virtual void silence(bool, f32) = 0;
    virtual void calcActiveSoundLimit();
    virtual void calcRequestSoundLimit();
    virtual void calcNumSounds();
    virtual bool isSoundGroup() const = 0;
    virtual bool isGroupFolder() const = 0;
    virtual s32 getStartWaitSoundNum() const = 0;

    bool isOnDucking() const override;
    const sead::SafeStringBase<char>& getDuckingSourceName() const override;
    void invalidateORNode() override;

    virtual void initialize(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    virtual void finalize();
    virtual bool pushFrontChild_(Group*) = 0;
    virtual bool pushBackChild_(Group*) = 0;
    virtual bool insertBeforeChild_(Group*, Group*) = 0;
    virtual bool insertAfterChild_(Group*, Group*) = 0;
    virtual void removeChild_(Group*) = 0;
    virtual void calcSilence_();

    s32 calcTreeDepth() const;
    Group* getParent() const;
    void pushDescendantGroupArray(sead::PtrArray<Group>* array);
    void setDefaultParam(const SoundParam& param);
    void setDuckingVolumeFloor(f32 floor);

private:
    friend class GroupDucker;
    friend class GroupLimiter;
    friend class GroupMgr;
    friend class SoundGroup;
    friend class SoundSource;
    friend class SoundSourceUnifierTarget;

    void pushDescendantGroupArrayChild_(sead::PtrArray<Group>* array);
    void calcInit_();
    void calcParam_();
    void calcDucker_();
    void aggregateDuckingVolumeFromDucker_(f32 volume);
    void calcDuckingVolume_();

    bool mInitialized;           // 0x88
    GroupDucker* mDucker;        // 0x90
    GroupCallback* mCallback;    // 0x98
    SoundParam mDefaultParam;    // 0xa0
    SoundParam mParam;           // 0xe0
    SoundParam* mComputedParam;  // 0x120
    void* mParamBuffer;          // 0x128
    f32 mDuckingVolume;          // 0x130
    f32 mDuckingVolumeFloor;     // 0x134
    DuckingMode mDuckingMode;    // 0x138
    s32 mAttribute;              // 0x13c (set from the group resource, not read back yet)
    bool mIsDefaultParamSet;     // 0x140
    GroupLimiter* mLimiter;      // 0x148
    s32 mActiveSoundNum;         // 0x150
    s32 mChannelNum;             // 0x154
    s32 mVirtualizedSoundNum;    // 0x158
    s32 mMutedSoundNum;          // 0x15c
    s32 mNumSounds;              // 0x160
    sead::ListNode mGroupListNode;  // 0x168
};
KSYS_CHECK_SIZE_NX150(Group, 0x178);

}  // namespace aal
