#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

#include "Game/Actor/IceMakerMgr_UnknownBase2.h"

namespace ksys {
class Message;
class MessageAck;
struct MesTransceiverId;

namespace act {
class ActorLinkConstDataAccess;
}  // namespace act

namespace phys {
class BoxRigidBody;
class MaterialMask;
class QueryContactPointInfo;
class RayCast;
class RigidBody;
}  // namespace phys
}  // namespace ksys

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::act {
class Player;
}  // namespace uking::act

namespace uking {

/// Manages the ice blocks created with the ice maker rune.
class IceMakerMgr : public ksys::ActorMessageTransceiver::IHandler,
                    public IceMakerMgr_UnknownBase2 {
    SEAD_SINGLETON_DISPOSER(IceMakerMgr)

public:
    IceMakerMgr() : mTransceiver(*this) {}
    virtual ~IceMakerMgr();

    /// Creates the manager's physics resources. Returns whether they were created.
    bool init(sead::Heap* heap);

    /// Fraction of the cooldown that has elapsed (0 to 1).
    f32 getCooldownRate() const;
    /// Whether the ice block cooldown is still running.
    bool isCooldownActive() const;

    void calcPlayerIceMaker(uking::act::Player* player);
    void removeAllIceBlocks();
    /// Requests that all ice blocks be removed on the next update.
    void requestRemoveAllIceBlocks() { mRemoveAllIceBlocksRequested = true; }
    void updateAimAndPlace(uking::act::Player* player);
    void resetAimMarker();
    void reset();
    void setTargetIceBlock(ksys::act::ActorLinkConstDataAccess* target);
    void recreatePreviewBlock();
    void deleteAllIceBlocks();
    void removeIceBlock(const ksys::MesTransceiverId& id, bool request_delete);

    /// Casts a ray from @a origin along @a dir to find the ice block to aim at.
    /// Returns whether an ice block can be placed at (or targeted on) the hit position.
    bool aimRayCast(f32 distance, const sead::Vector3f& origin, const sead::Vector3f& dir,
                    bool use_trigger);

    s32 getMarkerState() const { return mMarkerState; }
    const sead::Vector3f& getMarkerPos() const { return mMarkerPos; }
    bool usePlayerAimOrigin() const { return mUsePlayerAimOrigin; }

    /// Requests every ice block to be removed on the next update.
    void requestRemoveAllIceBlocks() { mRemoveAllIceBlocksRequested = true; }

private:
    s32 handleMessage(const ksys::Message& message) override;
    void handleAck(const ksys::MessageAck& ack) override;

    /// Builds the transform of an ice block resting against @a normal, with @a pos as its
    /// translation. @a rotate applies the player's block rotation to the result.
    void calcBlockMtxFromNormal(sead::Matrix34f* mtx, const sead::Vector3f& pos,
                                const sead::Vector3f& normal, bool rotate);
    /// Spawns a block at @a pos. Returns whether the placement succeeded.
    bool placeIceBlock(const sead::Vector3f& pos, const sead::Vector3f& normal);
    /// Casts a ray from @a start along @a dir (scaled by @a distance) and writes the placement
    /// position to @a out, keeping a small distance from the surface that was hit.
    void calcPlacementPos(const sead::Vector3f& start, const sead::Vector3f& dir,
                          sead::Vector3f* out, f32 distance);
    /// Returns a block link that is not in use, or null if all of them are.
    ksys::act::BaseProcLink* getFreeIceBlockLink();
    /// Returns whether every corner of a block at @a pos has water or ground under it.
    bool checkWaterUnderBlockCorners(const sead::Vector3f& pos, const sead::Vector3f& normal);
    /// Returns whether the ray cast hit a surface that a block may be placed in water on.
    bool isPlaceableWaterHit(const ksys::phys::MaterialMask& mask, ksys::phys::RigidBody* body,
                             ksys::phys::RayCast* cast);
    /// Returns whether a block of the given extents can be placed at @a pos.
    bool canPlaceBlockAt(const sead::Vector3f& pos, const sead::Vector3f& normal);
    void setAimMarkerState(s32 state, const sead::Vector3f& pos, const sead::Vector3f& normal,
                           ksys::act::ActorLinkConstDataAccess* target);

    // 0x38: links of the ice blocks currently placed in the world (pointers into mIceBlockLinks).
    sead::FixedPtrArray<ksys::act::BaseProcLink, 3> mIceBlocks;
    // 0x60: storage for the ice block links; mIceBlocks points into this array.
    ksys::act::BaseProcLink mIceBlockLinks[3];
    // 0x90
    ksys::ActorMessageTransceiver mTransceiver;

    // 0xe8
    bool mIsAiming = false;
    // 0xe9
    bool mMarkerActive = false;
    // 0xec
    sead::Vector3f mMarkerPos = sead::Vector3f::zero;
    // 0xf8: selects the quarter-turn the placed block is rotated by (0 to 3).
    s8 mBlockRotationIndex = 0;
    // 0xfc
    s32 mMarkerState = 0;
    // 0x100: the two marker effects (OK / NG); the active one is selected by mMarkerEffectIndex.
    eft::Effect mMarkerEffects[2];
    // 0x140
    ksys::Timer mCooldown{0.0f, 0.0f, -1.0f};
    // 0x14c: which of the two marker effects is currently active.
    bool mMarkerEffectIndex = false;
    // 0x14d: whether the aim ray should start from the player rather than the camera.
    bool mUsePlayerAimOrigin = false;
    // 0x14e: set when all ice blocks should be removed on the next update.
    bool mRemoveAllIceBlocksRequested = false;

    // 0x150
    ksys::phys::BoxRigidBody* mRigidBody = nullptr;
    // 0x158
    ksys::phys::QueryContactPointInfo* mContactPointInfo = nullptr;
    // 0x160: sub-material indices used to detect hot water, poisonous water and poison bog.
    s32 mWaterHotSubMaterial = -1;
    s32 mWaterPoisonSubMaterial = -1;
    s32 mBogPoisonSubMaterial = -1;

    // 0x170: handle of the preview block actor ("Obj_IceMakerBlock").
    ksys::act::BaseProcHandle mPreviewBlockHandle;
    // 0x180: link of the target ice block actor.
    ksys::act::BaseProcLink mPreviewBlockLink;
};
KSYS_CHECK_SIZE_NX150(IceMakerMgr, 0x190);

}  // namespace uking
