#include "aal/GroupMgr.h"

#include <basis/seadNew.h>
#include <cstddef>

#include "aal/ActiveSoundLimiter.h"
#include "aal/Arbiter.h"
#include "aal/Group.h"
#include "aal/GroupCallback.h"
#include "aal/GroupDucker.h"
#include "aal/GroupFolder.h"
#include "aal/GroupLimiter.h"
#include "aal/IGroupFactory.h"
#include "aal/LimiterUtil.h"
#include "aal/RequestIntervalLimiter.h"
#include "aal/RequestSoundLimiter.h"
#include "aal/SoundGroup.h"
#include "aal/SoundParam.h"
#include "aal/SystemAccessor.h"

namespace aal {

namespace {

/// Name of the root group folder that is created when no group resource is available.
const sead::SafeStringBase<char> cRootGroupFolderName("Root");
const sead::SafeString cDefaultGroupName("Default");
const sead::SafeString cDummyGroupName("@aalDummy");

}  // namespace

inline void GroupMgr::createDefaultGroupFolder_(sead::Heap* heap) {
    if (mIsSetup || mDefaultGroupFolder)
        return;

    GroupFolder* root = nullptr;
    if (!cRootGroupFolderName.isEmpty()) {
        root = mFactory->createGroupFolder(cRootGroupFolderName, heap);
        if (root)
            root->initialize(cRootGroupFolderName, heap);
    }
    mDefaultGroupFolder = root;
    if (root)
        mGroupList.pushBack(root);
}

void GroupMgr::setup(const void* data, sead::Heap* heap) {
    if (mIsSetup) {
        destroyGroupAll_();
        mIsSetup = false;
    }
    if (!setupWithResource_(data, heap)) {
        destroyGroupAll_();
        createDefaultGroupFolder_(heap);
        createDefaultGroup_(heap);
    }
    mIsSetup = true;
}

void GroupMgr::destroyGroupAll_() {
    if (Arbiter* arbiter = SystemAccessor::getArbiter()) {
        arbiter->detachGroupFromSoundSourceAll();
        arbiter->stopAllSound();
    }
    for (Group& group : mGroupList.robustRange()) {
        mGroupList.erase(&group);
        mFactory->destroyGroup(&group);
    }
    mGroupList.clear();
    mDefaultGroupFolder = nullptr;
    mDefaultGroup = nullptr;
}

bool GroupMgr::setupWithResource_(const void* data, sead::Heap* heap) {
    if (!data)
        return false;
    GroupReader reader(data);
    if (!reader.isValid() || !createGroupWithResource_(reader, nullptr, nullptr, 0, heap))
        return false;

    // The full tree must exist before the parameters can resolve ducking targets by name.
    setupGroupParamWithResource_(reader, nullptr, 0, heap);
    SoundGroup* group = findSoundGroup(reader.getDefaultGroupName());
    if (!group)
        return false;
    mDefaultGroup = group;
    return true;
}

void GroupMgr::createDefaultGroup_(sead::Heap* heap) {
    if (mIsSetup || mDefaultGroup)
        return;

    SoundGroup* group = nullptr;
    if (!cDefaultGroupName.isEmpty()) {
        group = mFactory->createSoundGroup(cDefaultGroupName, heap);
        if (group)
            group->initialize(cDefaultGroupName, heap);
    }
    mDefaultGroup = group;
    if (group && mDefaultGroupFolder) {
        mDefaultGroupFolder->pushBackChild_(group);
        mGroupList.pushBack(mDefaultGroup);
        sortGroupsBreadthFirst_();
    }
}

// NON_MATCHING: The reverse passes keep the list node instead of the group in a register,
// reloading the node offset at each call rather than caching it for the whole pass.
void GroupMgr::calc() {
    if (!mInitialized)
        return;

    for (Group& group : mGroupList) {
        if (group.mCallback)
            group.mCallback->preCalc();
    }
    for (Group& group : mGroupList)
        group.calcInit_();

    // Each child contributes to its parent, so these passes run from the leaves up.
    mGroupList.forEachReverse([](Group& group) { group.calcRequestSoundLimit(); });
    mGroupList.forEachReverse([](Group& group) { group.calcActiveSoundLimit(); });
    mGroupList.forEachReverse([](Group& group) { group.calcNumSounds(); });

    for (Group& group : mGroupList) {
        group.calcParam_();
        group.calcDucker_();
    }
    for (Group& group : mGroupList)
        group.calcDuckingVolume_();
    for (Group& group : mGroupList) {
        if (group.mCallback)
            group.mCallback->postCalc();
    }
}

void GroupMgr::resetDuckingVolume() {
    for (Group& group : mGroupList)
        group.mDuckingVolume = 1.0f;
}

GroupFolder* GroupMgr::findGroupFolder(const sead::SafeString& name) const {
    if (!mInitialized)
        return nullptr;
    Group* group = findGroup(name);
    if (!group)
        return nullptr;
    return sead::DynamicCast<GroupFolder>(group);
}

// NON_MATCHING: The public list operations decrement and restore the count during a move,
// and the compiler reloads the group node offset during the depth comparisons.
void GroupMgr::sortGroupsBreadthFirst_() {
    if (!mInitialized || mGroupList.size() < 2)
        return;

    // The original uses stable insertion by depth, not the merge sort in this version of sead.
    auto* node = mGroupList.nodeAt(1);
    while (node != mGroupList.endNode()) {
        auto* next = node->next();
        const Group* group = mGroupList.groupOf(node);
        auto* position = node->prev();
        const Group* prev = mGroupList.groupOf(position);
        if (group && prev && prev->calcTreeDepth() > group->calcTreeDepth()) {
            position = position->prev();
            while (position != mGroupList.endNode()) {
                prev = mGroupList.groupOf(position);
                if (!prev || prev->calcTreeDepth() <= group->calcTreeDepth())
                    break;
                position = position->prev();
            }
            mGroupList.moveNodeAfter(position, node);
        }
        node = next;
    }
}

// NON_MATCHING: The compiler selects the result of the RTTI check directly instead of testing
// the already non-null group pointer a second time.
SoundGroup* GroupMgr::findSoundGroup(const sead::SafeString& name) const {
    if (!mInitialized || name.isEmpty())
        return nullptr;
    Group* group = findGroup(name);
    if (!group)
        return nullptr;
    return sead::DynamicCast<SoundGroup>(group);
}

SoundGroup* GroupMgr::findSoundGroupOrDefault(const sead::SafeString& name) const {
    SoundGroup* group = findSoundGroup(name);
    return group ? group : mDefaultGroup;
}

const sead::SafeString& GroupMgr::getDummyGroupName() {
    return cDummyGroupName;
}

void GroupMgr::pushDescendantsAndSelfGroupArray(sead::PtrArray<Group>* array, Group* group) {
    if (!array || !group)
        return;
    array->pushBack(group);
    group->pushDescendantGroupArray(array);
}

bool GroupMgr::isUnderAncestorOrSelf(const Group* group, const Group* ancestor) {
    if (group == ancestor)
        return true;
    if (!group || !ancestor)
        return false;
    while ((group = group->getParent())) {
        if (group == ancestor)
            return true;
    }
    return false;
}

void GroupMgr::updateActiveSoundLimiterStructure() {
    for (Group& group : mGroupList)
        group.mLimiter->updateUpperActiveSoundLimitList();
}

void GroupMgr::updateRequestSoundLimiterStructure() {
    for (Group& group : mGroupList)
        group.mLimiter->updateUpperRequestSoundLimitList();
}

void GroupMgr::updateRequestIntervalLimiterStructure() {
    for (Group& group : mGroupList)
        group.mLimiter->updateUsingRequestIntervalLimiter();
}

void GroupMgr::setupWithResourceDefaultSoundParam_(
    Group* group, const GroupReader::GroupParam::DefaultSoundParam& default_param) {
    SoundParam param(group->mDefaultParam);

    param.setVolume(default_param.mVolume);
    param.setPitch(default_param.mPitch);
    param.setLfe(default_param.mLfe);
    param.setLpf(default_param.mLpf);
    param.setBiquadFilter(default_param.mBiquadType, default_param.mBiquadValue);
    param.setAngleIdx(default_param.mAngleIdx);
    param.setSpread(default_param.mSpread);
    param.setDeviceVolume(DeviceType::TV, default_param.mDeviceVolume[DeviceType::TV]);
    param.setBusVolume(BusType::Main, default_param.mBusVolume[BusType::Main]);
    param.setBusVolume(BusType::AuxA, default_param.mBusVolume[BusType::AuxA]);
    param.setBusVolume(BusType::AuxB, default_param.mBusVolume[BusType::AuxB]);
    param.setBusVolume(BusType::AuxC, default_param.mBusVolume[BusType::AuxC]);

    group->setDefaultParam(param);
}

// NON_MATCHING: the inline sead::ListImpl default constructor used when allocating the two sound
// source lists stores the sentinel's self pointers, element count and offset in a different order
// (the same sead library difference as in aal::Emitter::initialize); every other instruction and
// the written data are identical.
void GroupMgr::setupWithResourceGroupLimiterParam_(
    Group* group, const GroupReader::GroupParam::GroupLimiterParam& param, sead::Heap* heap) {
    GroupLimiter* limiter = group->mLimiter;
    if (!limiter)
        return;

    if (ActiveSoundLimiter* active_limiter =
            LimiterUtil::createActiveSoundLimiter(param.mActiveSoundLimiterType, heap)) {
        sead::OffsetList<SoundSource>* active_list = new (heap, 8) sead::OffsetList<SoundSource>();
        if (active_list) {
            active_list->initOffset(offsetof(SoundSource, mSoundGroupListNode));
            group->mLimiter->setActiveSoundLimiter(active_limiter, active_list);

            ActiveSoundLimiter::Settings settings;
            settings.mIgnoreStopOrVirtual = false;
            settings.mLimit = param.mActiveSoundLimit;
            settings.mStopInsteadOfVirtualize = param.mActiveStopInsteadOfVirtualize != 0;
            active_limiter->setup(settings);
        } else {
            delete active_limiter;
        }
    }
    limiter->mActiveSoundLimiterType = param.mActiveSoundLimiterType;

    if (param.mHasRequestSoundLimiter) {
        RequestSoundLimiter* request_limiter = new (heap, 8) RequestSoundLimiter();
        if (request_limiter) {
            sead::OffsetList<SoundSource>* request_list =
                new (heap, 8) sead::OffsetList<SoundSource>();
            if (request_list) {
                request_list->initOffset(offsetof(SoundSource, mSoundGroupListNode));
                group->mLimiter->setRequestSoundLimiter(request_limiter, request_list);

                RequestSoundLimiter::Settings settings;
                settings.ignoreStopOrVirtual = false;
                settings.requestSoundLimit = param.mRequestSoundLimit;
                settings.startDelayCount = param.mRequestStartDelayCount;
                settings.startDelayTime = param.mRequestStartDelayTime;
                settings.volumeRatio = param.mRequestVolumeRatio;
                settings.priorityRatio = param.mRequestPriorityRatio;
                request_limiter->setup(settings);
            } else {
                delete request_limiter;
            }
        }
    }
    limiter->mHasRequestSoundLimiter = param.mHasRequestSoundLimiter != 0;

    if (param.mHasRequestIntervalLimiter) {
        RequestIntervalLimiter* interval_limiter = new (heap, 8) RequestIntervalLimiter();
        if (interval_limiter) {
            group->mLimiter->setRequestIntervalLimiter(interval_limiter);

            RequestIntervalLimiter::Settings settings;
            settings.interval = param.mRequestInterval;
            interval_limiter->setup(settings);
        }
    }
    limiter->mHasRequestIntervalLimiter = param.mHasRequestIntervalLimiter != 0;
}

// NON_MATCHING: the compiler assigns the name and the target settings of the loop body to the
// opposite stack slots; the instructions are otherwise identical.
void GroupMgr::setupWithResourceDuckingParam_(Group* group,
                                              const GroupReader::GroupParam::DuckingParam& param,
                                              const GroupReader& reader, sead::Heap* heap) {
    GroupDucker::Settings settings;
    settings.mDuckDelay = param.mDuckDelay;
    settings.mRestoreDelay = param.mRestoreDelay;
    settings.mDuckDuration = param.mDuckDuration;

    group->setDuckingVolumeFloor(param.mDuckingVolumeFloor);
    group->mDuckingMode = param.mDuckingMode;

    GroupDucker* ducker = group->mDucker;
    if (!ducker)
        return;

    if (!ducker->mInitialized)
        ducker->initialize(heap);
    ducker->setup(settings);

    for (s32 i = 0; i < param.mNumTargets; ++i) {
        const GroupReader::GroupParam::DuckingParam::Target& target = param.mTargets[i];

        sead::SafeStringBase<char> name(reader.getString(target.mNameStringIndex));
        GroupDucker::TargetSettings target_settings;
        target_settings.mDuckVolume = target.mDuckVolume;
        target_settings.mDuckFadeTime = target.mDuckFadeTime;
        target_settings.mRestoreFadeTime = target.mRestoreFadeTime;
        target_settings.mCurveType = target.mCurveType;
        ducker->createAndAddTarget(name, target_settings, heap);
    }
}

// NON_MATCHING: the compiler recomputes the address of the group parameter's type field from the
// parameter pointer instead of keeping the field address in a register across the calls, and it
// materialises the name temporary for the second group lookup later; the conditions, calls and
// stores are identical.
void GroupMgr::setupGroupParamWithResource_(const GroupReader& reader,
                                            const GroupReader::GroupTreeNode* node, s32 index,
                                            sead::Heap* heap) {
    const GroupReader::GroupTreeNode* tree_node = reader.getGroupTreeNode(node, index);
    const GroupReader::GroupParam* param = reader.getGroupParam(tree_node->mGroupParamIndex);
    const char* name = reader.getString(param->mNameStringIndex);

    if (Group* group = findGroup(name)) {
        group->mAttribute = param->mAttribute;
        setupWithResourceDefaultSoundParam_(group, param->mDefaultSoundParam);
        setupWithResourceGroupLimiterParam_(group, param->mGroupLimiterParam, heap);
        setupWithResourceDuckingParam_(group, param->mDuckingParam, reader, heap);
    }

    if (param->mType == GroupReader::GroupParam::Type::SoundGroup) {
        if (mInitialized && !sead::SafeStringBase<char>(name).isEmpty()) {
            Group* group = findGroup(name);
            if (group) {
                if (SoundGroup* sound_group = sead::DynamicCast<SoundGroup>(group))
                    sound_group->setReleaseTime(param->mReleaseTime);
            }
        }
    }

    if (param->mType == GroupReader::GroupParam::Type::GroupFolder && tree_node->mNumChildren > 0) {
        for (s32 i = 0; i < tree_node->mNumChildren; ++i)
            setupGroupParamWithResource_(reader, tree_node, i, heap);
    }
}

bool GroupMgr::createGroupWithResource_(const GroupReader& reader, GroupFolder* parent,
                                        const GroupReader::GroupTreeNode* node, s32 index,
                                        sead::Heap* heap) {
    const GroupReader::GroupTreeNode* tree_node = reader.getGroupTreeNode(node, index);
    if (!tree_node)
        return false;

    const GroupReader::GroupParam* param = reader.getGroupParam(tree_node->mGroupParamIndex);
    if (!param)
        return false;

    Group* group = nullptr;
    GroupFolder* folder = nullptr;
    if (!node) {
        createDefaultGroupFolder_(heap);
        folder = mDefaultGroupFolder;
    } else if (param->mType == GroupReader::GroupParam::Type::SoundGroup) {
        const sead::SafeStringBase<char> name(reader.getString(param->mNameStringIndex));
        if (!name.isEmpty()) {
            SoundGroup* sound_group = mFactory->createSoundGroup(name, heap);
            if (sound_group)
                sound_group->initialize(name, heap);
            group = sound_group;
        }
    } else {
        const sead::SafeStringBase<char> name(reader.getString(param->mNameStringIndex));
        if (!name.isEmpty()) {
            group = mFactory->createGroupFolder(name, heap);
            if (group)
                group->initialize(name, heap);
        }
        folder = static_cast<GroupFolder*>(group);
    }

    if (group && mInitialized && !findGroup(group->getObjName())) {
        if (!parent)
            parent = mDefaultGroupFolder;
        if (parent->pushBackChild_(group)) {
            mGroupList.pushBack(group);
            sortGroupsBreadthFirst_();
        }
    }

    if (folder) {
        for (s32 i = 0; i < tree_node->mNumChildren; ++i) {
            if (!createGroupWithResource_(reader, folder, tree_node, i, heap))
                return false;
        }
    }
    return true;
}

}  // namespace aal
