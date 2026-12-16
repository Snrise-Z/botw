#pragma once

#include <gfx/seadProjection.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Camera/ProjLookAtCamera.h"
#include "KingSystem/System/DebugBoardBroker1TransceiverRef.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Thread/MessageTransceiverRxOnly.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {
class ModelScene;
}

namespace ksys {
class Message;

namespace act {
class PlayerArmors;
}  // namespace act
}  // namespace ksys

namespace uking::act {
class PauseMenuPlayer;
}

namespace uking {

/// Static camera data shared by the UI player setup. Only the memory layout is understood so far.
KSYS_VISIBILITY_HIDDEN extern f32 sUiPlayerCameraData[0x140];

/// Manages the actors that are created on top of the real game world to render the player in the
/// UI (pause menu, ...).
class OnUiActorMgr : public sead::hostio::Node, public ksys::ActorMessageTransceiver::IHandler {
    SEAD_SINGLETON_DISPOSER(OnUiActorMgr)

public:
    OnUiActorMgr();
    virtual ~OnUiActorMgr();

    void init(sead::Heap* heap);
    void setupModelSceneCamera();
    void createPauseMenuPlayerAndFairy(sead::Heap* heap);
    void destroyActorsOnStageUnload();
    void setPlayerIfUnset(uking::act::PauseMenuPlayer* player);

    /// Returns the actor that renders the player in the UI, if one has been created.
    uking::act::PauseMenuPlayer* getPlayer() const;
    void setupPlayerActorEquipment();
    void applyItemResistLevelsToPlayer();
    void copyPlayerStateToUiPlayer();
    void createPlayerWeaponActors();
    void equipPlayerArmorsAndPortableUnit();
    void releaseUiPlayer();
    void setLayerEnabled(bool enabled);
    void setItemHoldMode(bool enabled);
    void updatePlayerRotation();
    void setUiPlayerEnvGaugeValue(const u32* value);
    void setUiPlayerGrabbedItemIndex(const u32* index);
    void playUseItemAnim(const char* name);
    bool requestEquipItem(const sead::SafeString& name, s32 dye_color, bool x);
    void equipItemByName(const sead::SafeString& name);

    /// Equips the armor with the given name on the UI player.
    void equipArmor(const sead::SafeString& name, bool x);
    /// Equips the weapon with the given name on the UI player.
    void equipWeapon(const sead::SafeString& name);

    int handleMessage(const ksys::Message& message) override;

private:
    ksys::act::BaseProcLink mModelSceneLink;  // 0x38

    uking::act::PauseMenuPlayer* mPlayer = nullptr;  // 0x48
    ksys::act::BaseProcLink mFairyLink;              // 0x50

    /// Handles for the actors of the player's sword, shield and bow.
    ksys::act::BaseProcHandle mSwordHandle;   // 0x60
    ksys::act::BaseProcHandle mShieldHandle;  // 0x70
    ksys::act::BaseProcHandle mBowHandle;     // 0x80

    ksys::act::PlayerArmors* mPlayerArmors = nullptr;  // 0x90

    gsys::ModelScene* mModelScene = nullptr;                        // 0x98
    ksys::ProjLookAtCamera* mProjLookAtCamera = nullptr;            // 0xa0
    sead::PerspectiveProjection* mPerspectiveProjection = nullptr;  // 0xa8
    sead::FixedSafeString<64> mName;                                // 0xb0

    /// Dye color of the armor the UI player is currently being equipped with.
    u32 mArmorDyeColor = 0xffffffff;  // 0x108
    /// State of the UI player; set to 4 once the UI player has been released.
    u32 mUiPlayerState = 4;  // 0x10c

    /// Position of the UI player model.
    sead::Vector3f mUiPlayerPos;  // 0x110
    /// Look-at position of the UI player camera.
    sead::Vector3f mUiPlayerAt;  // 0x11c
    f32 mUiPlayerFovy;           // 0x128
    u8 _12c[4];                  // 0x12c
    /// View offset of the UI player camera.
    sead::Vector2f mUiPlayerViewOffset;  // 0x130

    ksys::MessageTransceiverRxOnly mRxTransceiver;          // 0x138
    uking::DebugBoardBroker1TransceiverRef mDebugBoardRef;  // 0x188
    ksys::MessageTransceiverTxOnly mTxTransceiver;          // 0x198

    /// Offset of the UI player model from its original position.
    sead::Vector3f mUiPlayerOffset;  // 0x1e8

    /// UI player flags; bit 3 is checked by setupPlayerActorEquipment, bit 4 is set by it,
    /// bit 5 is set by createPauseMenuPlayerAndFairy and bit 0 is cleared by releaseUiPlayer.
    u8 mFlags = 0;  // 0x1f4
    u8 _1f5[3];     // 0x1f5
};
KSYS_CHECK_SIZE_NX150(OnUiActorMgr, 0x1f8);

}  // namespace uking
