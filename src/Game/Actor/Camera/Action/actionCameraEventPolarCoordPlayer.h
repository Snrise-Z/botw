#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEventPolarCoord.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Polar coordinate camera action that follows the player and up to three other actors.
class CameraEventPolarCoordPlayer : public CameraEventPolarCoord {
    SEAD_RTTI_OVERRIDE(CameraEventPolarCoordPlayer, CameraEventPolarCoord)
public:
    explicit CameraEventPolarCoordPlayer(const InitArg& arg);
    // NON_MATCHING: codegen only. CameraEventPolarCoord's destructor is defined out of line, so
    // this build emits a call to it instead of inlining it as the original does; the destruction
    // order is identical.
    ~CameraEventPolarCoordPlayer() override = default;

protected:
    void initParams() override;
    bool canStart() override;
    void updateTargetActors() override;
    void calcActorDir(sead::Vector3f* dir) override;
    ksys::act::BaseProcLink* getIgnoreCollisionActorLink() override;

    virtual void getFirstActorPos(sead::Vector3f* out);
    virtual void getSecondActorPos(sead::Vector3f* out);
    virtual s32 getTargetActorIdx(s32 index);
    virtual s32 getIgnoreCollisionActorIdx();
    virtual bool isRefreshCachedActorMtx();

    void updateTargetLinks();
    void resolveTargetLink(s32 index);
    void updateTargetActorMtx(s32 index);
    ksys::act::BaseProcLink* acquireSelectedTargetLink();
    void setSelectedTargetMtxFromPreActor();

    // 0x094
    s32 mTargetActorIdx[3]{};
    // 0x0a0
    sead::SafeString mActorNames[3];
    // 0x0d0
    sead::SafeString mUniqueNames[3];
    // 0x100
    s32 mTargetActorLinkState[3]{};
    // 0x10c
    s32 mTargetActorValid[3]{};
    // 0x118
    ksys::act::BaseProcLink mTargetActorLinks[3];
    // 0x148
    sead::Matrix34f mActorMtx[3]{};
    // 0x1d8
    s32 mSelectedTargetIdx{};
};

KSYS_CHECK_SIZE_NX150(CameraEventPolarCoordPlayer, 0x1e0);

}  // namespace uking::action
