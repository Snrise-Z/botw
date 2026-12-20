#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physLayerMaskBuilder.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class CharacterController;
class FixedCs;
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

class PlayerClimbPhysics {
public:
    /// A single wall contact recorded while climbing.
    struct WallContact {
        u32 type;                     // 0x00
        sead::Vector3f position;      // 0x04
        sead::Vector3f normal;        // 0x10
        ksys::phys::RigidBody* body;  // 0x20
        u8 _28[8];                    // 0x28
    };
    KSYS_CHECK_SIZE_NX150(WallContact, 0x30);

    virtual ~PlayerClimbPhysics();

    ksys::phys::RigidBody* calcClimbWallContacts(const sead::Matrix34f& mtx,
                                                 const sead::Vector3f& dir, bool check_ledge,
                                                 bool long_step);
    ksys::phys::RigidBody* calcGroundDownToWallCheck(sead::Matrix34f& mtx,
                                                     const sead::Matrix34f& ground_mtx,
                                                     const sead::Vector3f& dir, bool force);
    ksys::phys::RigidBody* calcClimbContactAndLedgeTop(sead::Matrix34f& mtx,
                                                       const sead::Vector3f& dir);

    /// Writes the wall normal that the climb body should face to @a out and returns whether one
    /// was found.
    bool calcStartWallNormal(sead::Vector3f* out, const sead::Matrix34f& mtx,
                             const sead::Vector3f& dir);

    /// Moves #mClimbBody to the controller's transform and puts it in the climbing state.
    /// @a use_wall_normal selects whether the wall normal should be probed, and @a use_dir
    /// whether @a dir may be used as the wall normal when no probe result is available.
    void start(ksys::phys::CharacterController* controller, const sead::Vector3f& dir,
               bool use_wall_normal, bool use_dir);
    /// Disables the climb constraint and removes #mClimbBody from the physics world.
    void stop();

    /// Probes the ground below #mClimbBody using the up axis of @a mtx and sets the ground flag
    /// when a climbable surface is found at a shallow enough angle.
    void checkGroundBelow(const sead::Matrix34f& mtx);

    /// Casts the ledge probe shape along a tilted direction and records the climb ledge it
    /// finds. @a use_small_body selects #mClimbEndCheckS instead of #mClimbEndCheck.
    /// @a check_ledge and @a unused are not used by the original implementation.
    bool shapeCastClimbLedge(bool use_small_body, const sead::Vector3f& pos,
                             const sead::Vector3f& col0, const sead::Vector3f& col1,
                             bool check_ledge, const sead::Vector3f& probe_pos,
                             const sead::Vector3f& probe_dir, bool unused);

    // Implemented by the other parts of this class.
    void shapeCastClimbCheckBodies(sead::Vector3f* out, const sead::Matrix34f& mtx,
                                   const sead::Vector3f& dir);
    void checkClimbLedge(const sead::Vector3f& pos, const sead::Vector3f& col0,
                         const sead::Vector3f& col1, const sead::Vector3f& col2, bool check);
    void findLowestClimbContact(const sead::Vector3f& pos, const sead::Vector3f& col0,
                                const sead::Vector3f& col1, const sead::Vector3f& col2);

    /// The actor the climb body is attached to (the wall or actor being climbed), if any.
    ksys::act::BaseProcLink& getAttachedActorLink() { return mLink; }

private:
    // The wall contacts are stored in a per-class scratch pool that is shared by all
    // PlayerClimbPhysics instances (there is only ever one player).
    static WallContact sWallContacts[48];

    ksys::phys::FixedCs* mFixedCs = nullptr;          // 0x08
    void* _10;                                        // 0x10
    ksys::phys::LayerMaskBuilder mLayerMaskBuilder;   // 0x18
    ksys::phys::LayerMaskBuilder mLayerMaskBuilder2;  // 0x30
    u32 mFlags;                                       // 0x48
    u32 _4c;                                          // 0x4c
    ksys::phys::RigidBody* mClimbBody;                // 0x50
    ksys::phys::RigidBody* mClimbMoveCheck;           // 0x58
    ksys::phys::RigidBody* mClimbMoveCheckBack;       // 0x60
    ksys::phys::RigidBody* mClimbEndCheck;            // 0x68
    ksys::phys::RigidBody* mClimbEndCheckS;           // 0x70
    ksys::phys::CharacterController* mController;     // 0x78
    float mWallAngleMax;                              // 0x80
    sead::Vector3f mWallNormal;                       // 0x84
    sead::Vector3f mClimbPoint;                       // 0x90
    sead::Vector3f mClimbPointLocal;                  // 0x9c
    sead::Vector3f _a8;                               // 0xa8
    sead::Vector3f _b4;                               // 0xb4
    ksys::phys::RigidBody* mGroundBody;               // 0xc0
    sead::Vector3f _c8;                               // 0xc8
    /// Angle in degrees between the wall normal and the negated ledge contact normal.
    float mWallAngle;  // 0xd4
    /// Position of the lowest climb contact found by the ledge probes.
    sead::Vector3f mLowestContactPos;  // 0xd8
    /// Negated normal of the lowest climb contact found by the ledge probes.
    sead::Vector3f mLowestContactNormal;  // 0xe4
    /// Reference contact position used by the down-to-wall probes.
    sead::Vector3f mGroundDownContactPos;  // 0xf0
    /// Normal of the reference plane used to derive the down-to-wall search direction.
    sead::Vector3f mGroundDownBaseNormal;  // 0xfc
    /// Point on the reference plane used to derive the down-to-wall search direction.
    sead::Vector3f mGroundDownBasePos;  // 0x108
    /// Outward wall normal used for the down-to-wall search direction.
    sead::Vector3f mGroundDownWallNormal;  // 0x114
    /// Direction in which the down-to-wall probes are cast.
    sead::Vector3f mGroundDownProbeDir;  // 0x120
    /// Horizontal wall direction used to reconstruct the down-to-wall normal.
    sead::Vector3f mGroundDownWallDir;  // 0x12c
    int mState;                         // 0x138
    float mRadiusScale;                 // 0x13c
    /// Position of the ledge top found by the previous ledge probe.
    sead::Vector3f mLedgeTopPos;  // 0x140
    /// Horizontal direction from the expected ledge top to the found ledge top.
    sead::Vector3f mLedgeDir;       // 0x14c
    ksys::act::BaseProcLink mLink;  // 0x158
    void* _168;                     // 0x168
    float mMaxFallAngle;            // 0x170
    u8 _174;                        // 0x174
    bool mTouchingWater;            // 0x175
    u16 _176;                       // 0x176
    /// Whether the down-to-wall search direction has been derived from the wall normal.
    u32 mGroundDownRefInitialized;  // 0x178
    u8 _17c;                        // 0x17c
    u8 _17d[3];                     // 0x17d
    sead::Vector3f mCastPoint;      // 0x180
    u8 _18c[4];                     // 0x18c
};
KSYS_CHECK_SIZE_NX150(PlayerClimbPhysics, 0x190);

}  // namespace uking::act
