#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/Action/actionCameraEventPolarCoord.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::map {
class Object;
}  // namespace ksys::map

namespace uking::action {

/// Polar coordinate camera action that follows the player and up to three other actors.
class CameraEventPolarCoordPlayer : public CameraEventPolarCoord {
    SEAD_RTTI_OVERRIDE(CameraEventPolarCoordPlayer, CameraEventPolarCoord)
public:
    explicit CameraEventPolarCoordPlayer(const InitArg& arg);
    ~CameraEventPolarCoordPlayer() override = default;

protected:
    /// Selects the actor a target slot follows.
    enum class TargetActorType : s32 {
        None = -1,
        /// The actor that owns the camera action.
        CameraActor = 0,
        /// The player.
        Player = 1,
        /// The actor that is speaking in the active event.
        Speaker = 2,
        /// The actor or pre-placed map object named by the target slot, nearest to the camera.
        NamedActor = 3,
    };

    /// How far the resolution of the proc link of one target actor has progressed.
    enum class TargetActorLinkState : s32 {
        /// The target slot is unused.
        None = 0,
        /// The proc link still has to be resolved.
        NeedsResolve = 1,
        /// The proc link references an actor.
        Resolved = 2,
        /// The matrix comes from a pre-placed map object instead of an actor.
        PreActor = 3,
    };

    /// Whether the matrix of one target actor has been computed yet.
    enum class TargetActorMtxState : s32 {
        /// The target slot is unused.
        None = 0,
        /// The matrix is still missing.
        Pending = 1,
        /// The matrix is available.
        Valid = 2,
    };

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
    void acquireSelectedTargetLink(ksys::act::ActorLinkConstDataAccess* accessor);
    void setSelectedTargetMtxFromPreActor(ksys::map::Object* object);

    /// Returns @a index if it refers to one of the three target slots, or 0 otherwise.
    static s32 getTargetIndex(s32 index) { return static_cast<u32>(index) < 3 ? index : 0; }

    // 0x094
    TargetActorType mTargetActorIdx[3]{};
    // 0x0a0
    sead::SafeString mActorNames[3];
    // 0x0d0
    sead::SafeString mUniqueNames[3];
    // 0x100
    TargetActorLinkState mTargetActorLinkState[3]{};
    // 0x10c
    TargetActorMtxState mTargetActorMtxState[3]{};
    // 0x118
    ksys::act::BaseProcLink mTargetActorLinks[3];
    // 0x148
    sead::Matrix34f mActorMtx[3]{};
    // 0x1d8
    s32 mSelectedTargetIdx{};
};

KSYS_CHECK_SIZE_NX150(CameraEventPolarCoordPlayer, 0x1e0);

}  // namespace uking::action
