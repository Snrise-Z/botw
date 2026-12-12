#include "KingSystem/Quest/qstQuest.h"
#include <new>
#include <utility/aglParameter.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Quest/qstActorData.h"
#include "KingSystem/Quest/qstStep.h"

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
    _8 = 0;
    _c = 0;
    _10 = 0;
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

void Quest::setField31() {
    _31 = 1;
}

bool Quest::x_1() const {
    bool result = false;

    if (gdt::Manager::instance() == nullptr || mCancelled == gdt::InvalidHandle)
        return result;

    gdt::Manager::instance()->getBool(mCancelled, &result, true);
    return result;
}

void Quest::x_3() {
    if (_c == 1 || _c == 2)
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
    _8 = _c;
    _c = 1;
    _10 = 0;
}

bool Quest::x_6(act::Actor* actor) const {
    if (!isStepUnderSize() || !mSteps[_140]->attention_off)
        return false;

    return mSteps[_140]->sub_7100FDB89C(actor);
}

bool Quest::x_7() const {
    if (!isStepUnderSize())
        return false;

    return mSteps[_140]->attention_off;
}

bool Quest::x_8(act::Actor* actor) {
    if (isStepUnderCapacity())
        mSteps[_140]->sub_7100FDB538(actor, mName);

    return true;
}

void Quest::x_9(act::Actor* actor) {
    if (isStepUnderCapacity())
        mSteps[_140]->sub_7100FDB794(actor);
}

const char* Quest::x_11() {
    if (!isNextStepUnderSize())
        return &sead::SafeString::cNullChar;

    return mSteps[_140 + 1]->name;
}

}  // namespace ksys::qst
