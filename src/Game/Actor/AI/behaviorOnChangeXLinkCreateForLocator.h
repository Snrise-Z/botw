#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/AI/behaviorOnChangeXLinkCreate.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class StaticCompoundRigidBodyGroup;
}

namespace uking::behavior {

/// Emits an xlink at the position of every object that a parent object is linked to and whose
/// unit config name contains the target locator name.
class OnChangeXLinkCreateForLocator : public OnChangeXLinkCreate {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreateForLocator, OnChangeXLinkCreate)
public:
    explicit OnChangeXLinkCreateForLocator(const InitArg& arg);
    ~OnChangeXLinkCreateForLocator() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void emitXLink() override;
    void loadParams() override;

private:
    /// A linked object's locator: the static compound group it belongs to, its transform and the
    /// index of the actor data entry that describes it.
    struct Locator {
        /* 0x00 */ ksys::phys::StaticCompoundRigidBodyGroup* field_body_group{};
        /* 0x08 */ sead::Matrix34f matrix{sead::Matrix34f::ident};
        /* 0x38 */ s32 actor_data_idx{-1};
    };
    KSYS_CHECK_SIZE_NX150(Locator, 0x40);

    /* 0x40 */ const s32* mEmitSourceType{};
    /* 0x48 */ sead::SafeString mTargetLocaterName;
    /* 0x58 */ sead::Buffer<Locator> mLocators;
    /* 0x68 */ bool mHasLocators{};
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreateForLocator, 0x70);

}  // namespace uking::behavior
