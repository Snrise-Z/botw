#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace gsys {
class ModelUnitCallbackArg;
}

namespace uking::ai {

class ClusterRenderCheckTag : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ClusterRenderCheckTag, ksys::act::ai::Ai)
public:
    explicit ClusterRenderCheckTag(const InitArg& arg);
    ~ClusterRenderCheckTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Callback the clustered renderer invokes for each model unit of the actor. When the
    /// argument's @a mIsVisible flag is set, it reports whether the actor has not been marked as
    /// visible yet; otherwise it marks the actor as visible.
    bool checkVisible_(const gsys::ModelUnitCallbackArg& arg);

    // 0x38
    sead::Delegate1R<ClusterRenderCheckTag, const gsys::ModelUnitCallbackArg&, bool> mCallback;
    /// Set by @a checkVisible_ when the clustered renderer reports one of the actor's model
    /// units; @a calc_ switches to the on child once this is set.
    // 0x58
    bool mIsVisible{};
    // 0x59: only cleared by the constructor (together with @a mIsVisible); no code in the binary
    // reads it, so the original field cannot be named.
    bool _59{};
};

KSYS_CHECK_SIZE_NX150(ClusterRenderCheckTag, 0x60);

}  // namespace uking::ai
