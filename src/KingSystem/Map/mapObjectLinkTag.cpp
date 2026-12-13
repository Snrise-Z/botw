#include "KingSystem/Map/mapObjectLinkTag.h"

#include <basis/seadNew.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Framework/frmMCMgr.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/System/SystemTimers.h"
#include "KingSystem/ksys.h"

namespace ksys::map {

// NON_MATCHING: the compiler merges the adjacent byte stores for _1dd/_1de into a single
// halfword store; register allocation also differs.
LinkTag* LinkTag::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) LinkTag(arg);
}

LinkTag::LinkTag(const CreateArg& arg) : act::BaseProc(arg) {
    mJobHandlers[u32(act::JobType::Calc3)] = &mJobHandler;
}

LinkTag::~LinkTag() {
    if (ksys::getSceneStatus() != 4)
        mJobTypeMask.load();
}

// NON_MATCHING: instruction scheduling and register allocation differ; the mType load is hoisted
// above the frame update and uses a zero- rather than sign-extending load.
void LinkTag::calc() {
    if (mState == State::Delete)
        return;
    if (_1de)
        return;

    const s32 idx = act::BaseProcMgr::instance()->getCurrentExtraJobArrayIdx();
    const u32 frame =
        SystemTimers::instance() != nullptr ? SystemTimers::instance()->mFrameCounter : 0;
    const u32 prev_frame = mPrevFrame;
    mPrevFrame = frame;
    const bool changed = frame != prev_frame;
    const Type type = mType;

    switch (type) {
    case Type::Count:
        calcCount(changed);
        break;
    case Type::Pulse:
        calcPulse(changed);
        break;
    case Type::None:
        break;
    default:
        calcOther(changed);
        break;
    }

    if (mFlags.isOff(Flag::_1)) {
        mFlags.set(Flag::_1);
        if (mObject != nullptr && mObject->getLinkData() != nullptr)
            mObject->getLinkData()->setNumExecLinkTagTo1();
    }

    mFlags.reset(Flag::_1000);
    mJobTypeMask &= ~(1u << (idx ^ 1));
}

// NON_MATCHING: register allocation and stack frame size differ, and the count accumulation is
// expressed as and/add instead of tst/csinc.
void LinkTag::calcCount(bool changed) {
    if (mFlags.isOff(Flag::_1) || mObject == nullptr)
        return;

    ObjectLinkData* data = mObject->getLinkData();
    s8 count = 0;
    if (data != nullptr) {
        const s32 num = data->mLinksToSelf.links.size();
        if (num > 0) {
            const s32 limit = num < 0x60 ? num : 0x60;
            for (s32 i = 0; i < limit; ++i) {
                if (data->mLinksToSelf.links[i].type < MapLinkDefType::Create &&
                    isTriggered(&data->mLinksToSelf.links[i], i))
                    ++count;
            }
        }
    }

    mFlags.reset(Flag::_10);
    if (count != mCount) {
        mCount = count;
        gdt::Manager::instance()->setS32ByIdxForLinkTag(mCount,
                                                        mObject->getRevivalGameDataFlagHash());
        updateIsFlagSetFlag(mCount > 0, false, changed);
    }
}

// NON_MATCHING: register allocation and loop strength reduction differ.
void LinkTag::calcPulse(bool changed) {
    if (mFlags.isOff(Flag::_1)) {
        ObjectLinkData* data = nullptr;
        if (mObject != nullptr)
            data = mObject->getLinkData();

        if (data != nullptr) {
            const s32 num = data->mLinksToSelf.links.size();
            if (num > 0) {
                const s32 limit = num < 0x60 ? num : 0x60;
                for (s32 i = 0; i < limit; ++i) {
                    if (data->mLinksToSelf.links[i].type < MapLinkDefType::Create &&
                        isTriggered(&data->mLinksToSelf.links[i], i))
                        ++mCount;
                }
            }
        }

        mFlags.reset(Flag::_10);
        return;
    }

    const bool pulse_flag = mFlags.isOn(Flag::_80);
    ObjectLinkData* data = nullptr;
    if (mObject != nullptr)
        data = mObject->getLinkData();

    s8 count = 0;
    if (data != nullptr) {
        const s32 num = data->mLinksToSelf.links.size();
        if (num > 0) {
            const s32 limit = num < 0x60 ? num : 0x60;
            for (s32 i = 0; i < limit; ++i) {
                if (data->mLinksToSelf.links[i].type < MapLinkDefType::Create &&
                    isTriggered(&data->mLinksToSelf.links[i], i))
                    ++count;
            }
        }
    }

    const s8 old_count = mCount;
    mFlags.reset(Flag::_10);
    mCount = count;

    bool pulse = pulse_flag;
    if (changed) {
        const bool count_changed = count != old_count;
        if (count_changed == mFlags.isOn(Flag::IsFlagSet)) {
            pulse = mFlags.isOn(Flag::_80);
        } else {
            pulse = true;
            updateIsFlagSetFlag(count_changed, false, true);
        }

        if (count == old_count) {
            mFlags.reset(Flag::_2000);
        } else {
            mFlags.set(Flag::_2000);
            pulse = pulse != 0;

            if (mObject != nullptr) {
                ObjectLinkData* ld = mObject->getLinkData();
                if (ld != nullptr) {
                    const s32 num = ld->mLinksOther.links.size();
                    if (num > 0) {
                        ObjectLink* links = ld->mLinksOther.links.getBufferPtr();
                        for (s32 i = 0; i < num; ++i) {
                            if (links[i].type == MapLinkDefType::OffWaitRevival &&
                                links[i].other_obj != nullptr)
                                gdt::Manager::instance()->setBoolNoCheck(
                                    false, links[i].other_obj->getRevivalGameDataFlagHash());
                        }
                    }
                }
            }
        }
    }

    if (!pulse)
        return;

    triggerLinkedActors();
}

void LinkTag::triggerLinkedActors() {
    if (mObject != nullptr) {
        ObjectLinkData* data = mObject->getLinkData();
        const gdt::FlagHandle handle = mObject->getRevivalGameDataFlagHash();
        if (data != nullptr) {
            const s32 num = data->mLinksOther.links.size();
            if (num != 0) {
                ObjectLink* links = data->mLinksOther.links.getBufferPtr();
                for (s32 i = 0; i < num; ++i) {
                    act::ActorLinkConstDataAccess accessor;
                    links[i].getObjectProcWithAccessor(accessor);
                    accessor.triggerLink();
                }
            }
        }
        if (handle != gdt::InvalidHandle)
            act::BaseProcMgr::instance()->setPushActorJobType3(true);
    }
    mFlags.reset(Flag::_80);
}

// NON_MATCHING: register allocation, instruction scheduling and loop strength reduction differ.
void LinkTag::calcOther(bool changed) {
    if (changed)
        _1e3 = 0;

    bool flag_set = false;
    if (isFlagSet(&flag_set, true, mObject) && flag_set != mFlags.isOn(Flag::IsFlagSet)) {
        updateIsFlagSetFlag(flag_set, false, changed);
        triggerLinkedActors();
        return;
    }

    Object* obj = mObject;
    if (obj == nullptr)
        return;

    ObjectLinkData* data = obj->getLinkData();
    if (data == nullptr)
        return;

    const s32 num = data->mLinksToSelf.links.size();
    if (num == 0)
        return;

    const Type type = mType;
    const u16 old_flags = mFlags.getDirect();

    bool triggered;
    u16 new_flags = old_flags;
    bool compute_flags = true;
    {
        ObjectLink* links = data->mLinksToSelf.links.getBufferPtr();
        const s32 limit = num < 0x60 ? num : 0x60;

        switch (type) {
        case Type::And:
        case Type::NAnd:
            triggered = true;
            for (s32 i = 0; i < limit; ++i) {
                if (links[i].type < MapLinkDefType::Create)
                    triggered = isTriggered(&links[i], i) && triggered;
            }
            break;
        case Type::Or:
        case Type::NOr:
            triggered = false;
            for (s32 i = 0; i < limit; ++i) {
                if (links[i].type < MapLinkDefType::Create)
                    triggered = isTriggered(&links[i], i) || triggered;
            }
            break;
        case Type::XOr: {
            bool prev = false;
            triggered = false;
            for (s32 i = 0; i < limit; ++i) {
                if (links[i].type < MapLinkDefType::Create) {
                    const bool t = isTriggered(&links[i], i);
                    triggered = prev != t;
                    prev = triggered;
                }
            }
            break;
        }
        default:
            triggered = false;
            compute_flags = false;
            break;
        }
    }

    if (compute_flags) {
        new_flags = triggered ? (old_flags | 0x10) : (old_flags & ~0x10);
        mFlags.setDirect(new_flags);
    }

    const gdt::FlagHandle handle = obj->getRevivalGameDataFlagHash();
    const bool increment_save = obj->getFlags().isOn(Object::Flag::IncrementSave);

    if (triggered != ((new_flags & 0x8) != 0)) {
        if (_1e3 == 0) {
            if (increment_save) {
                const bool was_off = (old_flags & 0x8) == 0;
                triggered = true;
                if (was_off)
                    _1e3 = 1;
            } else if ((new_flags & 0x100) != 0) {
                triggered = true;
            } else {
                const bool bit9_off = (new_flags & 0x200) == 0;
                const bool was_off = (old_flags & 0x8) == 0;
                triggered = triggered && bit9_off;
                if ((new_flags & 0x200) != 0 && was_off) {
                    triggered = false;
                    _1e3 = 1;
                }
            }
        } else {
            _1e3 = 0;
        }
    }

    if (obj->getFlags().isOn(Object::Flag::_8)) {
        mFlags.reset(Flag::_80);
        return;
    }

    bool trigger_links = false;
    bool reset_flag = false;
    if (triggered != ((new_flags & 0x8) != 0)) {
        updateIsFlagSetFlag(triggered, false, changed);

        if (handle == gdt::InvalidHandle) {
            trigger_links = true;
        } else if (!increment_save) {
            gdt::Manager::instance()->setBoolNoCheck(triggered, handle);
            requestJobPush();
            trigger_links = true;
        } else if (!triggered) {
            trigger_links = true;
        } else {
            gdt::Manager::instance()->setS32ByIdxForLinkTag(1, handle);
            trigger_links = true;
        }
    } else if (!increment_save || (old_flags & 0x10) != 0 || (new_flags & 0x10) == 0) {
        reset_flag = true;
    } else {
        auto* mgr = gdt::Manager::instance();
        s32 value = 0;
        mgr->getS32(handle, &value, true);
        ++value;
        mgr->setS32ByIdxForLinkTag(value, handle);
        trigger_links = (new_flags & 0x80) != 0;
    }

    if (trigger_links)
        triggerLinkedActors();
    else if (reset_flag)
        mFlags.reset(Flag::_80);
}

void LinkTag::requestJobPush() {
    auto* mgr = act::BaseProcMgr::instance();

    s32 count = 0;
    auto* mcmgr = ksys::frm::MCMgr::instance();
    if (mgr->getJobType() == act::JobType::Calc3 && mcmgr != nullptr && mcmgr->getUnk1be4() > 0) {
        count = mcmgr->getUnk1be4();
        mgr->setPushActorJobType3(true);
    }

    if (mState == State::Calc && mFlags.isOff(Flag::_1)) {
        const s32 idx = mgr->getCurrentExtraJobArrayIdx();
        const u32 mask = 1u << idx;
        if ((mJobTypeMask.fetchOr(mask) & mask) == 0)
            mgr->queueExtraJobPush(&mJobHandler.getLink());
    }

    _1dd = count;
}

// NON_MATCHING: register allocation and basic block layout differ.
bool LinkTag::isTriggered(ObjectLink* link, s32 index) {
    Object* obj = link->other_obj;
    if (obj == nullptr)
        return (mTriggeredBits[u32(index) >> 5] & (1u << (u32(index) & 0x1f))) != 0;

    enum { None, Set, Clear } action = None;

    act::BaseProc* proc = obj->getProc();
    if (proc != nullptr && proc->getState() == State::Calc) {
        if (sead::IsDerivedFrom<LinkTag>(proc)) {
            const u16 proc_flags = static_cast<LinkTag*>(proc)->mFlags.getDirect();
            if ((proc_flags & 0x40) == 0) {
                if (link->type == MapLinkDefType::BasicSigOnOnly) {
                    action = (proc_flags & 0x400) != 0 ? Set : Clear;
                } else {
                    action = (((proc_flags >> 3) & 1) != ((proc_flags & 0x4) >> 2)) ? Set : Clear;
                }
            } else {
                action = (((proc_flags >> 5) & 1) != ((proc_flags & 0x4) >> 2)) ? Set : Clear;
            }
        } else if (sead::IsDerivedFrom<act::Actor>(proc)) {
            action =
                static_cast<act::Actor*>(proc)->getSignals().isOnBit(s32(link->type)) ? Set : Clear;
        } else {
            action = Clear;
        }
    } else if (u32(link->type) - u32(MapLinkDefType::DeadUp) < 2) {
        if ((obj->getFlags0().getDirect() & 0x100000) != 0 ||
            obj->checkRevivalFlag(ActorData::Flag::RevivalEnable))
            action = Set;
    }

    if (action != None && index < 0x60) {
        if (action == Set)
            mTriggeredBits[u32(index) >> 5] |= 1u << (u32(index) & 0x1f);
        else
            mTriggeredBits[u32(index) >> 5] &= ~(1u << (u32(index) & 0x1f));
    }

    if (mFlags.isOn(Flag::_2) && obj->getFlags().isOff(Object::Flag::IsLinkTag))
        _1df = u8(index);

    return (mTriggeredBits[u32(index) >> 5] & (1u << (u32(index) & 0x1f))) != 0;
}

// NON_MATCHING: instruction scheduling and register allocation differ.
void LinkTag::updateIsFlagSetFlag(bool is_flag_set, bool skip_link_update, bool changed) {
    if (mObject == nullptr)
        return;

    mFlags.change(Flag::IsFlagSet, is_flag_set);
    if (mFlags.isOff(Flag::NoChangeSignal) || skip_link_update) {
        if (is_flag_set)
            mObject->setFlags0(Object::Flag0::_100);
        else
            mObject->resetFlags0(Object::Flag0::_100);

        if (mFlags.isOff(Flag::NoChangeSignal)) {
            const u32 frame =
                SystemTimers::instance() != nullptr ? SystemTimers::instance()->mFrameCounter : 0;
            ObjectLinkData* data = mObject->getLinkData();
            if (data != nullptr) {
                const u32 num = data->mLinksOther.links.size();
                if (num != 0) {
                    ObjectLink* links = data->mLinksOther.links.getBufferPtr();
                    const bool same_polarity =
                        is_flag_set == mObject->getFlags().isOn(Object::Flag::IsLinkTagNAndOrNOr);
                    for (s32 i = 0; i < s32(num); ++i) {
                        ObjectLink& link = links[i];
                        if (link.other_obj == nullptr)
                            continue;

                        if (same_polarity) {
                            switch (link.type) {
                            case MapLinkDefType::Create:
                            case MapLinkDefType::MtxCopyCreate:
                                if (link.other_obj->getFlags0().isOff(Object::Flag0::_10000000)) {
                                    link.other_obj->setFlags0(Object::Flag0::_10000000);
                                    mFlagFrame = frame;
                                }
                                break;
                            case MapLinkDefType::Delete:
                                if (mFlagFrame == frame)
                                    link.other_obj->resetFlags0(Object::Flag0::_20000000);
                                break;
                            default:
                                break;
                            }
                        } else {
                            switch (link.type) {
                            case MapLinkDefType::Create:
                            case MapLinkDefType::MtxCopyCreate:
                                if (mFlagFrame == frame)
                                    link.other_obj->resetFlags0(Object::Flag0::_10000000);
                                break;
                            case MapLinkDefType::Delete:
                                if (link.other_obj->getFlags0().isOff(Object::Flag0::_20000000)) {
                                    link.other_obj->setFlags0(Object::Flag0::_20000000);
                                    mFlagFrame = frame;
                                }
                                break;
                            default:
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    u16 flags = mFlags.getDirect();
    const bool different = is_flag_set != ((flags & 0x4) != 0);
    if (changed) {
        flags &= ~0x800;
        mFlags.setDirect(flags);
    }
    if (different) {
        if ((flags & 0x400) == 0) {
            flags |= 0x800;
            mFlags.setDirect(flags);
        }
        flags |= 0x400;
        mFlags.setDirect(flags);
    } else if ((flags & 0x800) != 0) {
        flags &= 0xf3ff;
        mFlags.setDirect(flags);
    }

    if (skip_link_update)
        return;

    ObjectLinkData* data = mObject->getLinkData();
    if (data != nullptr && data->isGenGroupInitState3() &&
        (data->findLinkWithType(MapLinkDefType::Create) != nullptr ||
         data->findLinkWithType(MapLinkDefType::Delete) != nullptr ||
         data->findLinkWithType(MapLinkDefType::MtxCopyCreate) != nullptr)) {
        data->requestGenGroupInit();
    }
}

bool LinkTag::shouldSkipJobPush_(act::JobType type) {
    const s32 idx = act::BaseProcMgr::instance()->getCurrentExtraJobArrayIdx();
    if (mJobTypeMask.load() & (1u << idx))
        return true;

    return mFlags.isOff(Flag::_1000) && mFlags.isOff(Flag::_2000);
}

}  // namespace ksys::map
