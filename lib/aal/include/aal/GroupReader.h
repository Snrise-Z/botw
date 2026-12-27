#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2ResourceAccessorSLink.h>

#include "KingSystem/Utils/Types.h"

#include "aal/ActiveSoundLimiter.h"
#include "aal/Group.h"

namespace aal {

/// Reads the group tree, the group parameters and the names out of a serialized group blob.
class GroupReader {
public:
    /// A node of the serialized group tree. The child nodes are stored inline after the node
    /// header and every node starts with the byte distance to its next sibling.
    struct GroupTreeNode {
        s32 mNextSiblingOffset;  // 0x00
        s32 mGroupParamIndex;    // 0x04
        s32 mNumChildren;        // 0x08
    };
    KSYS_CHECK_SIZE_NX150(GroupTreeNode, 0x0c);

    /// The parameters of a group.
    struct GroupParam {
        /// Kind of group the parameters describe.
        enum class Type : s32 {
            /// A leaf group that owns sound sources.
            SoundGroup = 0,
            /// A group that only holds other groups.
            GroupFolder = 1,
        };

        /// The sound parameters every sound source of the group starts with.
        struct DefaultSoundParam {
            f32 mVolume;           // 0x00
            f32 mPitch;            // 0x04
            f32 mLfe;              // 0x08
            f32 mLpf;              // 0x0c
            s32 mBiquadType;       // 0x10
            f32 mBiquadValue;      // 0x14
            u32 mAngleIdx;         // 0x18
            f32 mSpread;           // 0x1c
            f32 mDeviceVolume[6];  // 0x20 (one slot per output device)
            f32 mBusVolume[4];     // 0x38 (Main, AuxA, AuxB, AuxC)
        };
        KSYS_CHECK_SIZE_NX150(DefaultSoundParam, 0x48);

        /// The sound limits the group enforces on its sound sources.
        struct GroupLimiterParam {
            ActiveSoundLimiterType mActiveSoundLimiterType;  // 0x00
            s32 mActiveSoundLimit;                           // 0x04
            s32 mActiveStopInsteadOfVirtualize;              // 0x08
            s32 mHasRequestSoundLimiter;                     // 0x0c
            s32 mRequestSoundLimit;                          // 0x10
            s32 mRequestStartDelayCount;                     // 0x14
            f32 mRequestStartDelayTime;                      // 0x18
            f32 mRequestVolumeRatio;                         // 0x1c
            f32 mRequestPriorityRatio;                       // 0x20
            s32 mHasRequestIntervalLimiter;                  // 0x24
            f32 mRequestInterval;                            // 0x28
        };
        KSYS_CHECK_SIZE_NX150(GroupLimiterParam, 0x2c);

        /// The groups that are ducked while the group is active.
        struct DuckingParam {
            /// A single ducked group.
            struct Target {
                s32 mNameStringIndex;      // 0x00
                f32 mDuckVolume;           // 0x04
                f32 mDuckFadeTime;         // 0x08
                f32 mRestoreFadeTime;      // 0x0c
                FadeCurveType mCurveType;  // 0x10
            };
            KSYS_CHECK_SIZE_NX150(Target, 0x14);

            f32 mDuckDelay;                   // 0x00
            f32 mRestoreDelay;                // 0x04
            f32 mDuckDuration;                // 0x08
            f32 mDuckingVolumeFloor;          // 0x0c
            Group::DuckingMode mDuckingMode;  // 0x10
            s32 mNumTargets;                  // 0x14
            Target mTargets[];                // 0x18
        };

        s32 mNameStringIndex;                  // 0x00
        Type mType;                            // 0x04
        s32 _08;                               // 0x08
        s32 mAttribute;                        // 0x0c
        DefaultSoundParam mDefaultSoundParam;  // 0x10
        GroupLimiterParam mGroupLimiterParam;  // 0x58
        f32 mReleaseTime;                      // 0x84
        DuckingParam mDuckingParam;            // 0x88
    };

    GroupReader(const void* data);
    bool isValid() const { return mData != nullptr; }

    /// Name of the group that sound sources fall back to when they are not assigned to one.
    const char* getDefaultGroupName() const;

    /// Returns the @a index -th string of the blob's string table.
    const char* getString(s32 index) const;

    /// Returns the @a index -th child of @a node, or the root node if @a node is null.
    const GroupTreeNode* getGroupTreeNode(const GroupTreeNode* node, s32 index) const;

    /// Returns the parameters of the group with the given index.
    const GroupParam* getGroupParam(s32 index) const;

private:
    struct Header {
        u8 mMagic[4];
        u16 mBom;
        u16 mVersion;
        u32 mFileSize;
        u32 mGroupTreeOffset;
        u32 mGroupParamTableOffset;
        u32 mStringTableOffset;
    };

    struct BlockHeader {
        u32 mMagic;
        u32 mSize;
    };

    struct GroupTree {
        BlockHeader mHeader;
        s32 mDefaultGroupNameIndex;
        GroupTreeNode mRoot;
    };

    struct GroupParamTable {
        BlockHeader mHeader;
        s32 mCount;
        s32 mOffsets[];
    };

    struct StringTable {
        BlockHeader mHeader;
        char mStrings[];
    };

    const Header* mData;                      // 0x00
    const GroupTree* mGroupTree;              // 0x08
    const GroupParamTable* mGroupParamTable;  // 0x10
    const StringTable* mStringTable;          // 0x18
};
KSYS_CHECK_SIZE_NX150(GroupReader, 0x20);

}  // namespace aal
