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

// NON_MATCHING: purely a codegen difference, the code is semantically identical. Register
// allocation differs, and the compiler emits the two adjacent mPushedJobQueueCount/mSkipCalc
// byte initialisers as a single halfword store.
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
    if (mSkipCalc)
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

    if (mFlags.isOff(Flag::IsActivated)) {
        mFlags.set(Flag::IsActivated);
        if (mObject != nullptr && mObject->getLinkData() != nullptr)
            mObject->getLinkData()->setNumExecLinkTagTo1();
    }

    mFlags.reset(Flag::NeedsJobPush);
    mJobTypeMask &= ~(1u << (idx ^ 1));
}

// NON_MATCHING: register allocation and stack frame size differ, and the count accumulation is
// expressed as and/add instead of tst/csinc.
void LinkTag::calcCount(bool changed) {
    if (mFlags.isOff(Flag::IsActivated) || mObject == nullptr)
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

    mFlags.reset(Flag::Triggered);
    if (count != mCount) {
        mCount = count;
        gdt::Manager::instance()->setS32ByIdxForLinkTag(mCount,
                                                        mObject->getRevivalGameDataFlagHash());
        updateIsFlagSetFlag(mCount > 0, false, changed);
    }
}

// NON_MATCHING: register allocation and loop strength reduction differ.
void LinkTag::calcPulse(bool changed) {
    if (mFlags.isOff(Flag::IsActivated)) {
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

        mFlags.reset(Flag::Triggered);
        return;
    }

    const bool pulse_flag = mFlags.isOn(Flag::Pulse);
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
    mFlags.reset(Flag::Triggered);
    mCount = count;

    bool pulse = pulse_flag;
    if (changed) {
        const bool count_changed = count != old_count;
        if (count_changed == mFlags.isOn(Flag::IsFlagSet)) {
            pulse = mFlags.isOn(Flag::Pulse);
        } else {
            pulse = true;
            updateIsFlagSetFlag(count_changed, false, true);
        }

        if (count == old_count) {
            mFlags.reset(Flag::CountChanged);
        } else {
            mFlags.set(Flag::CountChanged);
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
    mFlags.reset(Flag::Pulse);
}

// NON_MATCHING: register allocation and instruction scheduling differ; the original rematerialises
// the link limit inside each switch case while ours hoists it before the switch.
void LinkTag::calcOther(bool changed) {
    if (changed)
        mSaveFlagLatch = 0;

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
        new_flags = triggered ? (old_flags | u16(Flag::Triggered)) :
                                (old_flags & u16(~u16(Flag::Triggered)));
        mFlags.setDirect(new_flags);
    }

    const gdt::FlagHandle handle = obj->getRevivalGameDataFlagHash();
    const bool increment_save = obj->getFlags().isOn(Object::Flag::IncrementSave);

    const u16 is_flag_set_bit = u16(Flag::IsFlagSet);
    if (triggered != ((new_flags & is_flag_set_bit) != 0)) {
        if (mSaveFlagLatch == 0) {
            if (increment_save) {
                triggered = true;
            } else if ((new_flags & u16(Flag::SaveFlagOnOffType1)) != 0) {
                triggered = true;
                if ((new_flags & is_flag_set_bit) == 0)
                    mSaveFlagLatch = 1;
            } else {
                triggered = triggered && (new_flags & u16(Flag::SaveFlagOnOffType2)) == 0;
                if ((new_flags & u16(Flag::SaveFlagOnOffType2)) != 0 &&
                    (new_flags & is_flag_set_bit) != 0) {
                    triggered = false;
                    mSaveFlagLatch = 1;
                }
            }
        } else {
            mSaveFlagLatch = 0;
        }
    }

    if (obj->getFlags().isOn(Object::Flag::IsRevivalFlagInherited)) {
        if ((new_flags & u16(Flag::Pulse)) != 0)
            triggerLinkedActors();
        return;
    }

    bool trigger_links = false;
    if (triggered != ((new_flags & is_flag_set_bit) != 0)) {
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
    } else if (!increment_save || (old_flags & u16(Flag::Triggered)) != 0 ||
               (new_flags & u16(Flag::Triggered)) == 0) {
        trigger_links = (new_flags & u16(Flag::Pulse)) != 0;
    } else {
        auto* mgr = gdt::Manager::instance();
        s32 value = 0;
        mgr->getS32(handle, &value, true);
        ++value;
        mgr->setS32ByIdxForLinkTag(value, handle);
        trigger_links = (new_flags & u16(Flag::Pulse)) != 0;
    }

    if (trigger_links)
        triggerLinkedActors();
}

// NON_MATCHING: register allocation and instruction scheduling differ; in the compare-exchange
// loop that updates mJobTypeMask, the shifting of the job bit is scheduled at a different point.
void LinkTag::requestJobPush() {
    s32 count = 0;
    if (act::BaseProcMgr::instance()->getJobType() == act::JobType::Calc3) {
        auto* mcmgr = ksys::frm::MCMgr::instance();
        if (mcmgr != nullptr) {
            count = mcmgr->getNumPushedJobQueues();
            if (count > 0)
                act::BaseProcMgr::instance()->setPushActorJobType3(true);
        }
    }

    if (mState == State::Calc) {
        const s32 idx = act::BaseProcMgr::instance()->getCurrentExtraJobArrayIdx();
        if (!isDeleteRequested()) {
            const u32 mask = 1u << idx;
            if ((mJobTypeMask.fetchOr(mask) & mask) == 0)
                act::BaseProcMgr::instance()->queueExtraJobPush(&mJobHandler.getLink());
        }
    }

    mPushedJobQueueCount = count;
}

// NON_MATCHING: register allocation and basic block layout differ.
bool LinkTag::isTriggered(ObjectLink* link, s32 index) {
    Object* obj = link->other_obj;
    if (obj == nullptr)
        return (mTriggeredBits[u32(index) >> 5] & (1u << (u32(index) & 0x1f))) != 0;

    enum { None, Set, Clear } action = None;

    act::BaseProc* proc = obj->getProc();
    if (proc != nullptr && (proc->getState() == State::Calc || proc->getState() == State::Delete)) {
        if (sead::IsDerivedFrom<LinkTag>(proc)) {
            const u16 proc_flags = static_cast<LinkTag*>(proc)->mFlags.getDirect();
            if ((proc_flags & u16(Flag::NoChangeSignal)) == 0) {
                if (link->type == MapLinkDefType::BasicSigOnOnly) {
                    action = (proc_flags & u16(Flag::IsOn)) != 0 ? Set : Clear;
                } else {
                    action = ((proc_flags & u16(Flag::IsFlagSet)) != 0) !=
                                     ((proc_flags & u16(Flag::IsNegated)) != 0) ?
                                 Set :
                                 Clear;
                }
            } else {
                action = ((proc_flags & u16(Flag::IsFlagSetSaved)) != 0) !=
                                 ((proc_flags & u16(Flag::IsNegated)) != 0) ?
                             Set :
                             Clear;
            }
        } else if (sead::IsDerivedFrom<act::Actor>(proc)) {
            action =
                static_cast<act::Actor*>(proc)->getSignals().isOnBit(s32(link->type)) ? Set : Clear;
        } else {
            action = Clear;
        }
    } else if (u32(link->type) - u32(MapLinkDefType::DeadUp) < 2) {
        if (obj->getFlags0().isOn(Object::Flag0::RevivalLink) ||
            obj->checkRevivalFlag(ActorData::Flag::RevivalEnable))
            action = Set;
    }

    if (action != None && index < 0x60) {
        if (action == Set)
            mTriggeredBits[u32(index) >> 5] |= 1u << (u32(index) & 0x1f);
        else
            mTriggeredBits[u32(index) >> 5] &= ~(1u << (u32(index) & 0x1f));
    }

    if (mFlags.isOn(Flag::TrackMtxCopyLink) && obj->getFlags().isOff(Object::Flag::IsLinkTag))
        mTriggeredLinkIndex = u8(index);

    return (mTriggeredBits[u32(index) >> 5] & (1u << (u32(index) & 0x1f))) != 0;
}

// NON_MATCHING: instruction scheduling and register allocation differ.
void LinkTag::updateIsFlagSetFlag(bool is_flag_set, bool skip_link_update, bool changed) {
    if (mObject == nullptr)
        return;

    mFlags.change(Flag::IsFlagSet, is_flag_set);
    if (mFlags.isOff(Flag::NoChangeSignal) || skip_link_update) {
        if (is_flag_set)
            mObject->setFlags0(Object::Flag0::LinkFlagSet);
        else
            mObject->resetFlags0(Object::Flag0::LinkFlagSet);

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
                    for (u32 i = 0; i < num; ++i) {
                        ObjectLink& link = links[i];
                        if (link.other_obj == nullptr)
                            continue;

                        if (same_polarity) {
                            switch (link.type) {
                            case MapLinkDefType::Create:
                            case MapLinkDefType::MtxCopyCreate:
                                if (link.other_obj->getFlags0().isOff(
                                        Object::Flag0::CreateLinkRequested)) {
                                    link.other_obj->setFlags0(Object::Flag0::CreateLinkRequested);
                                    mFlagFrame = frame;
                                }
                                break;
                            case MapLinkDefType::Delete:
                                if (mFlagFrame == frame)
                                    link.other_obj->resetFlags0(Object::Flag0::DeleteLinkRequested);
                                break;
                            default:
                                break;
                            }
                        } else {
                            switch (link.type) {
                            case MapLinkDefType::Create:
                            case MapLinkDefType::MtxCopyCreate:
                                if (mFlagFrame == frame)
                                    link.other_obj->resetFlags0(Object::Flag0::CreateLinkRequested);
                                break;
                            case MapLinkDefType::Delete:
                                if (link.other_obj->getFlags0().isOff(
                                        Object::Flag0::DeleteLinkRequested)) {
                                    link.other_obj->setFlags0(Object::Flag0::DeleteLinkRequested);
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
    const bool different = is_flag_set != ((flags & u16(Flag::IsNegated)) != 0);
    if (changed) {
        flags &= u16(~u16(Flag::IsOnEdge));
        mFlags.setDirect(flags);
    }
    if (different) {
        if ((flags & u16(Flag::IsOn)) == 0) {
            flags |= u16(Flag::IsOnEdge);
            mFlags.setDirect(flags);
        }
        flags |= u16(Flag::IsOn);
        mFlags.setDirect(flags);
    } else if ((flags & u16(Flag::IsOnEdge)) != 0) {
        flags &= u16(~(u16(Flag::IsOn) | u16(Flag::IsOnEdge)));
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

    return mFlags.isOff(Flag::NeedsJobPush) && mFlags.isOff(Flag::CountChanged);
}

}  // namespace ksys::map
