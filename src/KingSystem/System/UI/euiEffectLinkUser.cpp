#include "KingSystem/System/UI/euiEffectLinkUser.h"

#include <basis/seadNew.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <xlink2/xlink2SystemELink.h>
#include <xlink2/xlink2UserInstanceELink.h>

#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

namespace {

// Fixed-length name comparison used to locate a bone by its pane name.
bool isBoneNameMatch(const char* name_a, const char* name_b) {
    for (s32 i = 0; i < 128; ++i) {
        if (name_a[i] != name_b[i])
            return false;
        if (name_a[i] == '\0')
            return true;
    }
    return true;
}

}  // namespace

// NON_MATCHING: the compiler emits a virtual call to getActionSlotName instead of devirtualising
// and inlining it, and the bone/action-slot allocations and the collector setup are scheduled with
// a different register allocation; the function size is within 1% of the original.
void EffectLinkUser::initialize(sead::Heap* heap, s32 count, LayoutEx* layout, const char* name) {
    if (count >= 1) {
        mBones.mData = new (heap, 0x10, std::nothrow) Bone[count];
        if (mBones.mData)
            mBones.mCount = count;
    }

    {
        BoneCollector collector;
        initializeBoneCollector(&collector, layout, heap, &mBones);
        const s32 num_action_slots = collectBones(layout->GetPane(), 0, &collector);
        if (num_action_slots >= 1) {
            mActionSlots.mData = new (heap, 8, std::nothrow) ActionSlot[num_action_slots];
            if (mActionSlots.mData)
                mActionSlots.mCount = num_action_slots;
        }
    }

    mNumActiveActionSlots = buildActionSlots(&mActionSlots, &mBones, heap);

    const s32 name_size = sead::SafeString(name).calcLength() + 5;
    auto* buffer = static_cast<char*>(heap->alloc(name_size, 8));
    sead::BufferedSafeString user_name(buffer, name_size);
    user_name.format("[UI]%s", name);

    xlink2::UserInstance::CreateArg arg(user_name.cstr(), this);
    arg.rootMtx.reset();
    arg.numActionSlot = mNumActiveActionSlots;
    arg.actionSlotNames = new (heap, 8) const char*[mNumActiveActionSlots];
    for (s32 i = 0; i < mNumActiveActionSlots; ++i)
        arg.actionSlotNames[i] = getActionSlotName(i);

    mUserInstance = xlink2::SystemELink::instance()->createUserInstance(arg, heap, 0);
    mUserInstance->setupResource(heap);

    static_cast<xlink2::UserInstanceELink*>(mUserInstance)
        ->setDefaultGroup(getEffectLinkType(layout));

    mUserInstance->setIsActive(false);
}

// NON_MATCHING: only the register allocation and the width of the loop-index comparison differ; the
// instruction sequence and size are otherwise identical.
sead::Matrix34f* EffectLinkUser::getBoneWorldMtxPtr(const char* bone_name) const {
    const u32 count = mBones.mCount;
    Bone* bones = mBones.mData;
    for (u32 i = 0; i != count; ++i) {
        if (isBoneNameMatch(bone_name, bones[i].mName))
            return reinterpret_cast<sead::Matrix34f*>(&bones[i].mWorldMtx);
    }
    return nullptr;
}

// NON_MATCHING: only the register allocation and the inlined bounds-checked pointer expression
// differ (the compiler selects the slot pointer in a different order).
const char* EffectLinkUser::getActionSlotName(s32 action_slot_idx) const {
    ActionSlot* slot = mActionSlots.mData;
    if (static_cast<u32>(action_slot_idx) < static_cast<u32>(mActionSlots.mCount))
        slot += action_slot_idx;
    return slot->mName;
}

void EffectLinkUser::getReservedAssetName(xlink2::ToolConnectionContext* ctx) const {
    const s32 count = mNumActiveActionSlots;
    const ActionSlot* slots = mActionSlots.mData;
    for (s32 i = 0; i < count; ++i)
        ctx->addLabel(slots[i].mName);
}

u32 EffectLinkUser::getNumBone() const {
    return mBones.mCount;
}

// NON_MATCHING: only the register allocation of the inlined bounds check differs.
const char* EffectLinkUser::getBoneName(s32 bone_idx) const {
    Bone* bone = mBones.mData;
    if (static_cast<u32>(bone_idx) < static_cast<u32>(mBones.mCount))
        bone += bone_idx;
    return bone->mName;
}

u32 EffectLinkUser::getNumAction([[maybe_unused]] s32 action_slot_idx) const {
    return 2;
}

char* EffectLinkUser::getActionName([[maybe_unused]] s32 action_slot_idx, s32 action_idx) const {
    if (action_idx == 0)
        return const_cast<char*>("normal");
    if (action_idx == 1)
        return const_cast<char*>("reverse");
    return const_cast<char*>("");
}

void EffectLinkUser::captureScreen([[maybe_unused]] const char* name) {}

f32 EffectLinkUser::getSortKey([[maybe_unused]] const sead::Vector3f& pos) const {
    return 0.0f;
}

// NON_MATCHING: only the instruction scheduling and register allocation of the action-slot walk
// differ; the logic is identical.
void EffectLinkUser::updateActionsFromAnimators() {
    const s32 count = mNumActiveActionSlots;
    ActionSlot* slots = mActionSlots.mData;
    for (s32 i = 0; i < count; ++i) {
        ActionSlot& slot = slots[i];
        Animator* animator = slot.mAnimator;
        if (!animator)
            continue;

        if (!animator->mEnabled) {
            if (slot.mIsActive)
                mUserInstance->stopAction(i);
            slot.mIsActive = false;
            continue;
        }

        const s32 frame =
            static_cast<s32>(animator->mRate >= 0.0f ?
                                 animator->mFrame :
                                 static_cast<f32>(animator->GetFrameSize()) - animator->mFrame);

        if (slot.mIsActive) {
            mUserInstance->setActionFrame(frame, i);
        } else {
            const char* action_name = getActionName(0, animator->mRate < 0.0f);
            mUserInstance->changeAction(action_name, frame, i);
        }
        slot.mIsActive = true;
    }
}

void EffectLinkUser::destroy() {
    mUserInstance->destroy();
}

// NON_MATCHING: the compiler does not vectorise the pane-matrix transpose loop, so the copy is
// emitted element by element instead of with wide loads and stores.
void EffectLinkUser::calc() {
    const s32 count = mBones.mCount;
    Bone* bones = mBones.mData;
    for (s32 i = 0; i < count; ++i) {
        Bone& bone = bones[i];
        const nn::util::MatrixT4x3fType& src = bone.mPane->GetMtx();
        sead::Matrix44f& dst = bone.mWorldMtx;
        for (s32 row = 0; row < 4; ++row) {
            dst.m[row][0] = src.m[0][row];
            dst.m[row][1] = src.m[1][row];
            dst.m[row][2] = src.m[2][row];
            dst.m[row][3] = 0.0f;
        }
    }

    mUserInstance->preCalc();
    mUserInstance->postCalc();
}

void EffectLinkUser::activate() {
    mUserInstance->setIsActive(true);

    const s32 count = mNumActiveActionSlots;
    ActionSlot* slots = mActionSlots.mData;
    for (s32 i = 0; i < count; ++i)
        slots[i].mIsActive = false;
}

void EffectLinkUser::setIsActive([[maybe_unused]] bool is_active) {
    mUserInstance->setIsActive(false);
}

}  // namespace eui
