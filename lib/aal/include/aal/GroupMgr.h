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

/// Manages the sound group tree and its breadth-first update order.
class GroupMgr : public sead::hostio::Node {
public:
    GroupMgr();
    virtual ~GroupMgr();
    void initialize(sead::Heap* heap, IGroupFactory* factory);
    void setup(const void* data, sead::Heap* heap);
    void calc();
    void resetDuckingVolume();

    void updateActiveSoundLimiterStructure();
    void updateRequestSoundLimiterStructure();
    void updateRequestIntervalLimiterStructure();

    Group* findGroup(const sead::SafeStringBase<char>& name) const;
    GroupFolder* findGroupFolder(const sead::SafeString& name) const;
    SoundGroup* findSoundGroup(const sead::SafeString& name) const;
    SoundGroup* findSoundGroupOrDefault(const sead::SafeString& name) const;

    static void pushDescendantsAndSelfGroupArray(sead::PtrArray<Group>* array, Group* group);
    static bool isUnderAncestorOrSelf(const Group* group, const Group* ancestor);

    /// Name of the placeholder group that a group is temporarily attached to.
    static const sead::SafeStringBase<char>& getDummyGroupName();

    GroupFolder* getDefaultGroupFolder() const { return mDefaultGroupFolder; }

    /// Group used when a sound source is not explicitly assigned to one.
    SoundGroup* getDefaultGroup() const { return mDefaultGroup; }

private:
    void destroyGroupAll_();
    bool setupWithResource_(const void* data, sead::Heap* heap);
    void createDefaultGroupFolder_(sead::Heap* heap);
    void createDefaultGroup_(sead::Heap* heap);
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

    /// Reverse passes visit children before parents. Insertion sorting also needs to be able to
    /// move a group immediately after the sentinel, before the first element.
    class GroupList : public sead::OffsetList<Group> {
    public:
        template <typename Proc>
        void forEachReverse(Proc proc) {
            for (auto* node = mStartEnd.prev(); node != &mStartEnd; node = node->prev())
                proc(*listNodeToObj(node));
        }

        sead::ListNode* endNode() { return &mStartEnd; }
        sead::ListNode* nodeAt(s32 index) { return ListImpl::nth(index); }
        const Group* groupOf(sead::ListNode* node) const { return listNodeToObj(node); }
        void moveNodeAfter(sead::ListNode* position, sead::ListNode* node) {
            ListImpl::erase(node);
            ListImpl::insertAfter(position, node);
        }
    };

    bool mInitialized;                   // 0x08
    bool mIsSetup;                       // 0x09
    GroupFolder* mDefaultGroupFolder;    // 0x10
    SoundGroup* mDefaultGroup;           // 0x18
    GroupList mGroupList;                // 0x20
    IGroupFactory* mFactory;             // 0x38
    u8 _40[0x70];  // 0x40 (default group factory, hash table, default sound param)
};
KSYS_CHECK_SIZE_NX150(GroupMgr, 0xb0);

}  // namespace aal
