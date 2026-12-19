#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/GroupReader.h"

namespace sead {
class Heap;
}

namespace aal {

class Group;
class GroupFolder;
class IGroupFactory;
class SoundGroup;

/// Manages the sound groups. Only the methods called from decompiled code are modelled.
class GroupMgr : public sead::hostio::Node {
public:
    void calc();
    void resetDuckingVolume();

    void updateActiveSoundLimiterStructure();
    void updateRequestSoundLimiterStructure();
    void updateRequestIntervalLimiterStructure();

    Group* findGroup(const sead::SafeStringBase<char>& name) const;

    /// Name of the placeholder group that a group is temporarily attached to.
    static const sead::SafeStringBase<char>& getDummyGroupName();

    /// Group used when a sound source is not explicitly assigned to one.
    SoundGroup* getDefaultGroup() const { return mDefaultGroup; }

private:
    bool createGroupWithResource_(const GroupReader& reader, GroupFolder* parent,
                                  const GroupReader::GroupTreeNode* node, s32 index,
                                  sead::Heap* heap);
    void setupGroupParamWithResource_(const GroupReader& reader,
                                      const GroupReader::GroupTreeNode* node, s32 index,
                                      sead::Heap* heap);
    void
    setupWithResourceDefaultSoundParam_(Group* group,
                                        const GroupReader::GroupParam::DefaultSoundParam& param);
    void setupWithResourceGroupLimiterParam_(
        Group* group, const GroupReader::GroupParam::GroupLimiterParam& param, sead::Heap* heap);
    void setupWithResourceDuckingParam_(Group* group,
                                        const GroupReader::GroupParam::DuckingParam& param,
                                        const GroupReader& reader, sead::Heap* heap);
    void sortGroupsBreadthFirst_();

    bool mInitialized;                   // 0x08
    bool mIsSetup;                       // 0x09
    u8 _0a[0x06];                        // 0x0a
    GroupFolder* mDefaultGroupFolder;    // 0x10
    SoundGroup* mDefaultGroup;           // 0x18
    sead::OffsetList<Group> mGroupList;  // 0x20
    IGroupFactory* mFactory;             // 0x38
    u8 _40[0x70];  // 0x40 (default group factory, hash table, default sound param)
};
KSYS_CHECK_SIZE_NX150(GroupMgr, 0xb0);

}  // namespace aal
