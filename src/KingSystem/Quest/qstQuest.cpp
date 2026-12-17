#include "KingSystem/Quest/qstQuest.h"
#include <new>
#include <utility/aglParameter.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Quest/qstActorData.h"
#include "KingSystem/Quest/qstManager.h"
#include "KingSystem/Quest/qstStep.h"
#include "KingSystem/System/UI/euiMessageMgr.h"
#include "KingSystem/System/UI/euiMessageSet.h"

namespace ksys::qst {

// chunks missing
Quest::~Quest() {
    mSteps.freeBuffer();
}

// NON_MATCHING: clang reserves a stack frame 0x10 bytes larger and outlines the ByamlIter
// allocation failure message and the "f32" type comparison into separate basic blocks, which
// shifts every branch target. The logic is identical to the original.
bool Quest::init(al::ByamlIter* iter) {
    sead::FixedSafeString<128> message;
    message.format("【チャレンジ: %s】生成に失敗しました。", mName.cstr());

    sead::FixedSafeString<128> out_message;

    gdt::Manager* gdm = gdt::Manager::instance();
    mSteps.freeBuffer();

    if (mDataIter) {
        delete mDataIter;
        mDataIter = nullptr;
    }
    mDataIter = new (mHeap, std::nothrow_t()) al::ByamlIter(*iter);
    if (!mDataIter) {
        out_message.format("メモリ不足のため、al::ByamlIterを割り当てる事ができませんでした。");
        return false;
    }

    sead::FixedSafeString<32> key;
    {
        const char* dep_flag = &sead::SafeString::cNullChar;
        const char* dep_flag_type = &sead::SafeString::cNullChar;

        key = "QuestDependencyFlag";
        if (iter->tryGetStringByKey(&dep_flag, key.cstr())) {
            key = "QuestDependencyFlagType";
            iter->tryGetStringByKey(&dep_flag_type, key.cstr());
        }
        mQuestDependencyFlag = dep_flag;

        sead::SafeString dep_type(dep_flag_type);
        if (dep_type == "bool")
            mQuestDependencyFlagType = 0;
        else if (dep_type == "s32")
            mQuestDependencyFlagType = 2;
        else if (dep_type == "f32")
            mQuestDependencyFlagType = 1;
    }

    initFlags(gdm);

    mLocation = &sead::SafeString::cNullChar;
    mOrderer = &sead::SafeString::cNullChar;
    mType = &sead::SafeString::cNullChar;

    key = "Location";
    if (iter->tryGetStringByKey(&mLocation, key.cstr())) {
        key = "Orderer";
        if (iter->tryGetStringByKey(&mOrderer, key.cstr())) {
            key = "Type";
            iter->tryGetStringByKey(&mType, key.cstr());
        }
    }

    bool not_post_note = false;
    iter->tryGetBoolByKey(&not_post_note, "NotPostNote");
    mNotPostNote = !not_post_note;

    s32 aoc_version = 0;
    if (iter->tryGetIntByKey(&aoc_version, "AocVersion") && aoc_version >= 0) {
        if (aoc_version == 2)
            mAocVersionFlags |= 4;
        else if (aoc_version == 1)
            mAocVersionFlags |= 2;
    }

    key = "Steps";
    al::ByamlIter steps_iter;
    iter->tryGetIterByKey(&steps_iter, key.cstr());
    const s32 num_steps = steps_iter.getSize();
    if (num_steps == 0)
        return true;

    if (!mSteps.tryAllocBuffer(num_steps + 1, mHeap, 8)) {
        out_message.format("ステップバッファの設定に失敗しました。（メモリ不足？）");
        return false;
    }

    key = "StepDependencyFlags";
    al::ByamlIter dep_flags_iter;
    iter->tryGetIterByKey(&dep_flags_iter, key.cstr());

    mNumPhotoTargets = 0;

    bool ok = true;
    for (s32 i = 0; i < num_steps; ++i) {
        al::ByamlIter step_iter;
        steps_iter.tryGetIterByIndex(&step_iter, i);

        const u8* iter_data = reinterpret_cast<const u8*>(&step_iter);
        Step* step = mSteps.emplaceBack(&iter_data, mHeap);
        if (step != nullptr && step->init(&step_iter, &dep_flags_iter, mName) &&
            step->initActorData(this, &out_message)) {
            mNumPhotoTargets += step->actor_data ? step->actor_data->targets.size() : 0;
            if (step->initIndicator(this, &out_message))
                continue;
        }

        // Failed to generate the step.
        const char* name = &sead::SafeString::cNullChar;
        step_iter.tryGetStringByKey(&name, "Name");
        out_message.format("ステップ (%s) の生成に失敗しました。", name);
        ok = false;
        break;
    }

    if (ok) {
        const u8* iter_data = nullptr;
        Step* step = mSteps.emplaceBack(&iter_data, mHeap);
        if (step != nullptr) {
            mHasTerminalStep = 1;
        } else {
            // Failed to generate the terminal step.
            out_message.format("末端ステップの生成に失敗しました。");
            ok = false;
        }
    }

    return ok;
}

// NON_MATCHING
Quest::Quest(const sead::SafeString& name, sead::Heap* heap) : mName(name), mHeap(heap) {
    mPrevState = 0;
    mState = 0;
    mStateFlags = 0;
    mNameHash = agl::utl::ParameterBase::calcHash(mName);
    mAocVersionFlags = 0;
}

void Quest::initFlags(gdt::Manager* gdm) {
    if (gdm == nullptr)
        return;

    mReady = gdm->getBoolHandle([&] {
        sead::FixedSafeString<64> ready;
        ready.format("%s_Ready", mName.cstr());
        return ready;
    }());

    mCancelled = gdm->getBoolHandle([&] {
        sead::FixedSafeString<64> cancelled;
        cancelled.format("%s_Cancelled", mName.cstr());
        return cancelled;
    }());

    switch (mQuestDependencyFlagType) {
    default:
        mDependencyFlag = gdt::InvalidHandle;
        break;
    case 0:
        mDependencyFlag = gdm->getBoolHandle(mQuestDependencyFlag);
        break;
    case 1:
        mDependencyFlag = gdm->getF32Handle(mQuestDependencyFlag);
        break;
    case 2:
        mDependencyFlag = gdm->getS32Handle(mQuestDependencyFlag);
        break;
    }
}

void Quest::setStepChangePending() {
    mStepChangePending = 1;
}

bool Quest::isCancelled() const {
    bool result = false;

    if (gdt::Manager::instance() == nullptr || mCancelled == gdt::InvalidHandle)
        return result;

    gdt::Manager::instance()->getBool(mCancelled, &result, true);
    return result;
}

void Quest::activate() {
    if (mState == 1 || mState == 2)
        return;

    auto handle = mReady;
    if (handle != ksys::gdt::InvalidHandle) {
        bool result = false;
        auto* gdm = gdt::Manager::instance();
        if (gdm != nullptr) {
            if (gdm->getBool(handle, &result, true); !result)
                gdm->setBoolNoCheck(true, handle);
        }
    }
    mPrevState = mState;
    mState = 1;
    mStateFlags = 0;
}

bool Quest::isActorInCurrentStep(act::Actor* actor) const {
    if (!isStepUnderSize() || !mSteps[mStepIndex]->attention_off)
        return false;

    return mSteps[mStepIndex]->isActorLinked(actor);
}

bool Quest::isAttentionOff() const {
    if (!isStepUnderSize())
        return false;

    return mSteps[mStepIndex]->attention_off;
}

bool Quest::linkActor(act::Actor* actor) {
    if (isStepUnderCapacity())
        mSteps[mStepIndex]->tryLinkActor(actor, mName);

    return true;
}

void Quest::acquireIndicatorActor(act::Actor* actor) {
    if (isStepUnderCapacity())
        mSteps[mStepIndex]->acquireIndicatorActor(actor);
}

const char* Quest::getNextStepName() {
    if (!isNextStepUnderSize())
        return &sead::SafeString::cNullChar;

    return mSteps[mStepIndex + 1]->name;
}

bool Quest::reset() {
    return changeStep(-1, true, false, false);
}

// NON_MATCHING: same logic; the string concatenations, the vtable assignments for the
// temporaries and the message lookup are scheduled and laid out differently.
bool Quest::getDisplayName(sead::BufferedSafeString* out) {
    sead::FixedSafeString<128> file_name;
    file_name = "QuestMsg/QL_";
    file_name.append(mName);

    sead::FixedSafeString<128> key;
    key = "QL_";
    key.append(mName);
    key.append("_Name");

    eui::MessageString msg;
    eui::MessageSet* set = eui::MessageMgr::instance()->getMessageSet(file_name);
    if (set != nullptr) {
        msg = set->tryFindMessage(key.cstr());
        if (msg.mString != nullptr) {
            if (eui::MessageString::getMessage(out, msg) > 0)
                return true;
            out->copy(mName);
            return false;
        }
    }

    out->copy("---");
    return false;
}

// NON_MATCHING: same logic; the compiler orders the initial flag checks and the string search
// slightly differently and keeps the string comparison temporaries in a different stack frame.
void Quest::update() {
    if (mStepChangePending == 0 && (mAocVersionFlags & 1) == 0) {
        if (static_cast<u32>(mState - 1) > 1)
            return;
        updateStepProgress();
        return;
    }

    if (mState == 1 || mState == 2) {
        for (s32 i = 0; i < mSteps.size(); ++i) {
            if (mRequestedStepName == mSteps[i]->name) {
                if (i >= 0)
                    changeStep(i, mHasTerminalStep == 0, mAllowStepForward != 0,
                               mForceRunTelop != 0);
                break;
            }
        }
    }

    mRequestedStepName.clear();
    mAocVersionFlags &= ~1u;
    mStepChangePending = 0;
    mAllowStepForward = 1;
}

// NON_MATCHING: same logic; the forward/backward scan loops and the step-state selection are
// scheduled and laid out differently and several locals are allocated differently.
bool Quest::changeStep(s32 idx, bool check_events, bool allow_forward, bool force_run_telop) {
    const s32 current = mStepIndex;
    if (current == idx)
        return true;

    const bool aoc_flag = (mAocVersionFlags & 1) != 0;

    s32 result;
    if (current < idx) {
        if (!allow_forward)
            return false;

        if (check_events) {
            s32 i = 0;
            for (;;) {
                if (current + i >= 0) {
                    bool next_start_event = false;
                    if (current + i + 1 < mSteps.size())
                        next_start_event = mSteps[current + i + 1]->has_step_start_event;

                    if (!mSteps[current + i]->trySetNextFlag(true, mName, aoc_flag,
                                                             next_start_event))
                        break;

                    mSteps[current + i]->deactivate(mName);
                }

                if (current + i + 1 >= idx)
                    break;
                ++i;
            }
            result = current + i + 1;
        } else {
            s32 i = current;
            for (;;) {
                if (i >= 0)
                    mSteps[i]->deactivate(mName);
                ++i;
                if (i == idx)
                    break;
            }
            result = idx;
        }
    } else {
        s32 i = current;
        for (;;) {
            result = i;
            if (i >= 0) {
                if (!mSteps[i]->reset(mName, check_events, aoc_flag))
                    break;
            }
            if (i <= idx)
                break;
            --i;
        }

        if (idx > 1 && check_events && mSteps[idx]->has_step_start_event)
            mSteps[idx - 1]->trySetNextFlag(true, mName, aoc_flag, true);
    }

    if (result < 0) {
        mPrevState = mState;
        mState = 3;
        mStateFlags = 0;
        mStepUpdated = 0;
        mStepIndex = -1;
        return true;
    }

    if (result == 0)
        mStepUpdated = 0;

    s32 state = 5;
    if (current < result && current >= 0 && mNotPostNote) {
        if (mSteps[current]->update_step) {
            if (mIsFinished != 0 || mHasTerminalStep != 0) {
                state = 5;
            } else {
                if (result == mSteps.size() - 1)
                    state = (mStepUpdated == 0) ? 4 : 3;
                else
                    state = (mStepUpdated != 0) ? 2 : 1;
            }
            mStepUpdated = 1;
        } else {
            state = 5;
        }
    }

    mSteps[result]->setState(mName, state, (mAocVersionFlags & 6) != 0);

    if (force_run_telop)
        mSteps[result]->run_telop = 1;

    if (mIsFinished == 0 && mHasTerminalStep == 0)
        Manager::instance()->mStepUpdated = 1;

    mPrevState = mState;
    mState = (result == mSteps.size() - 1) ? 2 : 1;
    mIndicator = mSteps[result]->indicator_info;
    mStepIndex = result >= 0 ? result : -1;
    mStateFlags = 0;

    return true;
}

void Quest::formatMessageFileName(sead::BufferedSafeString* out) const {
    out->format("%sQL_%s", "QuestMsg/", mName.cstr());
}
void Quest::formatQLNameKey(sead::BufferedSafeString* out) const {
    out->format("QL_%s_Name", mName.cstr());
}

// NON_MATCHING: the initialization of the local flag is scheduled into the function prologue
// instead of at the merge point; every other instruction is identical.
bool Quest::flagStuff() const {
    bool cancelled = false;
    bool flag = false;

    if (gdt::Manager::instance() != nullptr && mCancelled != gdt::InvalidHandle) {
        gdt::Manager::instance()->getBool(mCancelled, &cancelled, true);
        if (cancelled)
            return false;
    }

    gdt::Manager* gdm = gdt::Manager::instance();
    if (gdm == nullptr)
        return false;

    if (mDependencyFlag != gdt::InvalidHandle) {
        switch (mQuestDependencyFlagType) {
        case 0:
            gdm->getBool(mDependencyFlag, &flag, true);
            break;
        case 1: {
            f32 value = 0.0f;
            if (gdm->getF32(mDependencyFlag, &value, true))
                flag = value > 0.0f;
            break;
        }
        case 2: {
            s32 value = 0;
            if (gdm->getS32(mDependencyFlag, &value, true))
                flag = value > 0;
            break;
        }
        }
    }

    if (flag)
        return true;

    if (mReady != gdt::InvalidHandle)
        gdm->getBool(mReady, &flag, true);

    return flag;
}

}  // namespace ksys::qst
