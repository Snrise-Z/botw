#pragma once

#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking {

class MotorcycleMgr {
    MotorcycleMgr() = default;
    SEAD_SINGLETON_DISPOSER(MotorcycleMgr)

public:
    virtual ~MotorcycleMgr();

    void setMotorcycleEnergyIter(ksys::gdt::Manager::ReinitEvent* event);

    /// Applies the energy that was queued by a previous demo.
    void applyPendingEnergy();

    f32 getPendingEnergy() const { return mPendingEnergy; }

    f32 getEnergy() const { return mEnergy; }

    /// Returns the energy value including the bonus granted by the given carried item.
    f32 calcMotorcycleEnergyWithExtraItem(const sead::SafeString& item);

    /// Returns the energy granted by the items currently carried by the player.
    f32 calcMotorcycleEnergyFromCarriedItems();

    /// @return whether @a actor is the player that is currently riding the motorcycle.
    bool checkIsActorRidingMotorcycle(ksys::act::Actor* actor);

    /// @return whether the Master Cycle Zero actor currently exists.
    bool hasMotorcycle() const;

    /// @return whether the Master Cycle Zero actor has been spawned.
    bool isMotorcycleActive() const { return mIsMotorcycleActive; }

    /// Writes the motorcycle's main body matrix to @a mtx.
    /// @return whether the motorcycle exists.
    bool getMotorcycleMainBodyMtx(sead::Matrix34f* mtx);

    /// @return whether gauge animation frames saved by the energy meter screen are available.
    bool hasSavedGaugeAnimFrames() const { return mHasSavedGaugeAnimFrames; }
    f32 getSavedGaugeEnergyAnimFrame() const { return mSavedGaugeEnergyAnimFrame; }
    f32 getSavedGaugeHoldingAnimFrame() const { return mSavedGaugeHoldingAnimFrame; }
    /// Saves the gauge animation frames shown by the energy meter screen.
    void saveGaugeAnimFrames(f32 energy_frame, f32 holding_frame) {
        mSavedGaugeEnergyAnimFrame = energy_frame;
        mSavedGaugeHoldingAnimFrame = holding_frame;
        mHasSavedGaugeAnimFrames = true;
    }
    /// Marks the saved gauge animation frames as consumed.
    void clearSavedGaugeAnimFrames() { mHasSavedGaugeAnimFrames = false; }

private:
    ksys::act::BaseProcLink mProcLink;  // 0x28
    f32 mEnergy = 1000.0f;              // 0x38
    u32 mEnergyFlags = -1;              // 0x3c
    // Reinitializes the energy game data parameter when the game data is reset.
    ksys::gdt::Manager::ReinitSignal::Slot mReinitSlot{
        this, &MotorcycleMgr::setMotorcycleEnergyIter};  // 0x40

    u64 _b0 = 0;             // 0xb0
    u64 _b8 = 0;             // 0xb8
    u64 _c0 = 0;             // 0xc0
    f32 mPendingEnergy = 0;  // 0xc8

    u64 _d0 = 0;  // 0xd0
    u64 _d8 = 0;  // 0xd8

    ksys::act::BaseProcHandle mProcHandle;               // 0xe0
    sead::Matrix34f mSpawnMtx = sead::Matrix34f::ident;  // 0xf0
    sead::Vector3f mSpawnPos = sead::Vector3f::zero;     // 0x120

    u32 _12c = 0;  // 0x12c
    u32 _130 = 0;  // 0x130
    u32 _134 = 0;  // 0x134
    u32 _138 = 0;  // 0x138
    u32 _13c = 0;  // 0x13c
    u32 _140 = 0;  // 0x140
    u32 _144;      // 0x144

    // 0x148: an eft::Effect (two xlink handles), zeroed as whole words by the constructor.
    u64 _148 = 0;  // 0x148
    u64 _150 = 0;  // 0x150
    u64 _158 = 0;  // 0x158
    u64 _160 = 0;  // 0x160
    u64 _168 = 0;  // 0x168
    u32 _170 = 0;  // 0x170
    u32 _174;      // 0x174
    u16 _178 = 0;  // 0x178
    u8 _17a = 1;   // 0x17a
    /// Set while the Master Cycle Zero actor has been spawned.
    bool mIsMotorcycleActive = false;  // 0x17b
    u8 _17c = 0;                       // 0x17c
    u8 _17d = 0;                       // 0x17d
    u8 _17e = 0;                       // 0x17e
    u8 _17f = 0xff;                    // 0x17f
    /// Set while the gauge animation frames below hold values saved by the energy meter screen.
    bool mHasSavedGaugeAnimFrames = false;  // 0x180
    /// Gauge "meter" frame saved by the energy meter screen.
    f32 mSavedGaugeEnergyAnimFrame = -1.0f;  // 0x184
    /// Gauge "holding" frame saved by the energy meter screen.
    f32 mSavedGaugeHoldingAnimFrame = -1.0f;  // 0x188
    f32 _18c = -1.0f;                         // 0x18c
};
KSYS_CHECK_SIZE_NX150(MotorcycleMgr, 0x190);

}  // namespace uking
