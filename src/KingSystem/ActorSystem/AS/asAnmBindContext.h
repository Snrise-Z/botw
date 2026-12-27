#pragma once

#include <container/seadSafeArray.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "gsys/gsysAnimationAccessKey.h"
#include "gsys/gsysSkeletalAnmType.h"

namespace ksys::as {

/// Shared by all sequences during one ASList::updateAnmBindTargets call. Material slots are
/// assigned immediately; skeletal requests are collected before choosing which ones fit.
class AnmBindContext {
public:
    using SkeletalKey = gsys::AnimationAccessKey<gsys::SkeletalAnmType>;
    enum class BoneBlendPhase : s32 { None, FirstChild, SecondChild };

    AnmBindContext();

    void requestSkeletalAnm(const SkeletalKey* key, WorkEntry::Slot* slot, f32 frame,
                            bool retarget_no_correct);
    void beginBoneBlend(res::ASSetting::BoneParams* params);
    void endBoneBlend();
    /// Returns the number of skeletal slots used. The original does not read @a list.
    s32 bindSkeletalAnms(gsys::Model* model, ASList* list);

    s32 mMaterialSlotCount = 0;
    f32 mSequenceWeight = 0.0f;
    const gsys::PartialSkeletalAnmBase* mPartialAnm = nullptr;
    Sequence* mSequence = nullptr;
    s32 mSourceIndex = 0;
    bool mForce = false;
    BoneBlendPhase mBoneBlendPhase = BoneBlendPhase::None;

private:
    /// Pointers are borrowed from the sequence, the asset and its work entry.
    struct Request {
        bool operator<(const Request& other) const { return mPriority < other.mPriority; }

        Sequence* mSequence;
        const SkeletalKey* mKey;
        WorkEntry::Slot* mSlot;
        f32 mWeight;
        f32 mPriority;
        f32 mFrame;
        s32 mSourceIndex;
        const gsys::PartialSkeletalAnmBase* mPartialAnm;
        res::ASSetting::BoneParams* mBoneParams;
        bool mRetargetNoCorrect;
        BoneBlendPhase mBoneBlendPhase;
    };
    KSYS_CHECK_SIZE_NX150(Request, 0x40);

    static constexpr s32 MaxRequests = 64;
    f32 mFirstChildMaxWeight = 0.0f;
    res::ASSetting::BoneParams* mBoneParams = nullptr;
    s32 mRequestCount = 0;
    sead::SafeArray<Request, MaxRequests> mRequests{};
};
KSYS_CHECK_SIZE_NX150(AnmBindContext, 0x1038);

}  // namespace ksys::as
