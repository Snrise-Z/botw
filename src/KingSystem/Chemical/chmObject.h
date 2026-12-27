#pragma once

#include <cfloat>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include "KingSystem/Chemical/chmChemicalState.h"
#include "KingSystem/Chemical/chmChemicalStateAccum.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

class ObjectHolder;
class World;

/// A chemical object: tracks the accumulated chemical state of an actor/rigid body.
class Object : public sead::hostio::Node {
public:
    Object();
    virtual ~Object();

    /// Returns whether this object is currently the target of a lightning strike.
    bool isLightningStrikeTarget() const;

    /// Sets the element type of the chemical object.
    void setElementType(u32 type);

    /// Unknown; the body (0x7100d909a4) has not been decompiled yet. Only its signature is
    /// known: it sets bit 0x4 of `_c`, writes 4 to `ElementState::_c1[0]` (it does not change
    /// `mElementState.mState`), copies a float from the object referenced by `_20` to the three
    /// timers at 0x174-0x17c and zeroes the counter at 0x184.
    void ignite();

    /// Enables or disables the chemical object's element state.
    /// The body (0x7100d91098) has not been decompiled yet; only its signature is known.
    void setElementEnabled(bool enabled);

    /// Restores this object to its initial chemical state.
    void reset();
    void setElementState(s32 blue_fire, s32 state, bool fire, bool make_element, bool arrow_fire);
    void resetElementState();

    /// Energy requested when discharging an object after a shock.
    f32 getDischargeEnergy() const;
    f32 updateEnergyDensity(f32 elec_req, f32 vol_req, f32 delta_frame);

    /// Clears the element level.
    /// The body (0x7100d93b84) has not been decompiled yet; only its signature is known: it
    /// zeroes the element level along with the four bytes that precede it.
    void clearElementLevel();

    /// Sets the strength/level of the object's chemical element. (0x7100d91978)
    void setElementLevel(f32 level);

    /// Sets or clears the element state flag that marks the object as immune. (0x7100d90cd8)
    void setImmune(bool immune);

    /// Sets the scale of the chemical object.
    void setScale(f32 scale) { mScale = scale; }

    /// The scale applied to the chemical object's buoyancy. 1.0 means normal buoyancy.
    f32 getBuoyancy() const { return mBuoyancy; }
    void setBuoyancy(f32 buoyancy) { mBuoyancy = buoyancy; }

    /// The wind force scale shares storage with the existing getBuoyancy/setBuoyancy accessors.
    void setWindForceScale(f32 scale) { mBuoyancy = scale; }

    /// Returns how strongly the object's element is currently active; positive when it is active.
    f32 getElementLevel() const { return mElementLevel; }

    /// Factor the SnowBallNormal AI multiplies its own scale with while this object exists.
    f32 getScaleMultiplier() const { return mScaleMultiplier; }

    /// Returns the state of the object's chemical element; 2 is the state while it is burning.
    u8 getElementState() const { return mElementState.mState; }

    /// Returns the chemical state flags of the object.
    u16 getStateFlags() const { return mStateFlags; }

    /// Returns the vanish flags; bit 1 marks that the actor should be removed.
    u8 getVanishFlags() const { return mVanishFlags; }

    /// State flag bit tested by AirOctaReactionKorog::calc_, which keeps reacting while this
    /// flag is set. The flag's actual meaning is otherwise unknown.
    static constexpr u16 StateFlag_ReactionActive = 1 << 14;

    /// The accumulated element state the chemical simulation recorded for this object.
    ChemicalState* getChemicalState() const { return mChemicalState; }

private:
    void clear();

    /// The state of the object's chemical element, padded to the size the original stores it in.
    struct ElementState {
        /// 2 while the element is burning.
        u8 mState = 0;
        u8 _c1[3] = {};
    };

    u8 _8 = 0;                                   // 0x08
    u32 _c = 0;                                  // 0x0c
    u32 mElementType = 0;                        // 0x10
    ObjectHolder* mHolder = nullptr;             // 0x18
    u8 _20[0x40] = {};                           // 0x20
    World* mWorld = nullptr;                     // 0x60
    u64 _68 = 0;                                 // 0x68
    ChemicalStateAccum mStateAccum;              // 0x70
    ChemicalState* mChemicalState = nullptr;     // 0x90
    const char* _98 = "(null)";                  // 0x98
    u8 _a0 = 1;                                  // 0xa0
    u8 _a1 = 0;                                  // 0xa1
    u8 _a2 = 0xff;                               // 0xa2
    f32 _a4 = 0.0f;                              // 0xa4
    f32 _a8 = -FLT_MAX;                          // 0xa8
    f32 _ac = FLT_MAX;                           // 0xac
    f32 _b0 = FLT_MAX;                           // 0xb0
    u8 _b4[4];                                   // 0xb4
    u8 mStatusFlags = 0;                         // 0xb8
    u8 mVanishFlags = 0;                         // 0xb9
    u8 _ba[2] = {};                              // 0xba
    u16 mStateFlags = 0;                         // 0xbc
    u8 _be[2] = {};                              // 0xbe
    ElementState mElementState;                  // 0xc0
    f32 _c4 = 1.0f;                              // 0xc4
    void* _c8 = nullptr;                         // 0xc8
    u32 _d0 = 0;                                 // 0xd0
    u8 _d4 = 0;                                  // 0xd4
    u8 _d5 = 1;                                  // 0xd5
    sead::Vector3f _d8 = sead::Vector3f::zero;   // 0xd8
    u8 _e4[0x24];                                // 0xe4
    void* _108 = nullptr;                        // 0x108
    void* _110 = nullptr;                        // 0x110
    void* _118 = nullptr;                        // 0x118
    sead::Vector3f _120 = sead::Vector3f::zero;  // 0x120
    sead::Vector3f _12c = sead::Vector3f::zero;  // 0x12c
    void* _138 = nullptr;                        // 0x138
    sead::Vector3f _140 = sead::Vector3f::zero;  // 0x140
    f32 mBuoyancy = 1.0f;                        // 0x14c
    f32 _150 = 1.0f;                             // 0x150
    u32 _154 = 0;                                // 0x154
    sead::Vector3f _158 = sead::Vector3f::zero;  // 0x158
    u32 _164[2] = {};                            // 0x164
    u32 _16c[2] = {};                            // 0x16c
    f32 _174 = 30.0f;                            // 0x174
    f32 _178 = 30.0f;                            // 0x178
    f32 _17c = 30.0f;                            // 0x17c
    u16 _180 = 0;                                // 0x180
    u8 _182 = 2;                                 // 0x182
    u32 _184[2] = {};                            // 0x184
    u32 _18c = 0;                                // 0x18c
    f32 mScale = 0.0f;                           // 0x190
    u32 _194[2] = {};                            // 0x194
    /// Factor the SnowBallNormal AI applies to its own scale while this object exists.
    f32 mScaleMultiplier = 0.0f;                 // 0x19c
    u32 _1a0 = 0;                                // 0x1a0
    u8 _1a4 = 0xff;                              // 0x1a4
    alignas(8) u8 mElementStateData[0x10] = {};  // 0x1a8 (not modelled yet)
    /// How strongly the object's element (fire, water, electricity, ...) is currently active.
    f32 mElementLevel = 0.0f;            // 0x1b8
    u8 mElementStateBuffers[0x6c] = {};  // 0x1bc (not modelled yet)
    u8 _228[8];                          // 0x228
    u32 _230 = 0;                        // 0x230
};
KSYS_CHECK_SIZE_NX150(Object, 0x238);

}  // namespace ksys::chm
