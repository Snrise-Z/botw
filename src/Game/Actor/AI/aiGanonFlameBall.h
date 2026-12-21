#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::ai {

class GanonFlameBall : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonFlameBall, ksys::act::ai::Ai)
public:
    explicit GanonFlameBall(const InitArg& arg);
    ~GanonFlameBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    // Declared in vtable order; the offsets track the original vtable slots.
    virtual const sead::SafeString& getBindNodeName();                     // 0x110
    virtual sead::Vector3f getTransOffset();                               // 0x118
    virtual sead::Vector3f getRotOffset() const;                           // 0x120
    virtual void calcHold();                                               // 0x128
    virtual void updateScale();                                            // 0x130
    virtual bool shouldUpdateScale();                                      // 0x138
    virtual bool isForceDeleteRequested();                                 // 0x140
    virtual bool shouldExplode();                                          // 0x148
    virtual void onGroundHitMaybe();                                       // 0x150
    virtual void onSensorAttackHit();                                      // 0x158
    virtual void onAttackHit();                                            // 0x160
    virtual const sead::Vector3f& getVelocity();                           // 0x168
    virtual void setVelocity(const sead::Vector3f& velocity);              // 0x170
    virtual void setSpeedLerpRateMaybe(f32 rate);                          // 0x178
    virtual const sead::Vector3f& getAngularVelocity();                    // 0x180
    virtual void setAngularVelocity(const sead::Vector3f& velocity);       // 0x188
    virtual u32 getAttackType();                                           // 0x190
    virtual s32 getAtAttr();                                               // 0x198
    virtual void addAttackRigidBodyToWorld(ksys::phys::RigidBody* body);   // 0x1a0
    virtual void setAttackBodyContactLayers(ksys::phys::RigidBody* body);  // 0x1a8
    virtual bool shouldAdjustHeightMaybe();                                // 0x1b0
    virtual bool isReflected();                                            // 0x1b8
    virtual bool canChaseMaybe();                                          // 0x1c0
    virtual f32 getChaseAngleLimit();                                      // 0x1c8

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // static_param at offset 0x38
    const float* mExplosionTime_s{};
    // static_param at offset 0x40
    const float* mChaseAngleLimit_s{};
    // static_param at offset 0x48
    const float* mReflectSpeedRate_s{};
    // static_param at offset 0x50
    const bool* mIsForceDelete_s{};
    // static_param at offset 0x58
    const bool* mIsAdjustHeight_s{};
    // static_param at offset 0x60
    const bool* mIsSetParentSystemGroupHandler_s{};
    // static_param at offset 0x68
    const bool* mIsSetBindSpeed_s{};
    // static_param at offset 0x70
    const bool* mIsIgnoreObject_s{};
    // static_param at offset 0x78
    sead::SafeString mBindNodeName_s{};
    // map_unit_param at offset 0x88
    const int* mAttackPower_m{};
    // map_unit_param at offset 0x90
    const int* mAtMinDamage_m{};
    // map_unit_param at offset 0x98
    const float* mScaleTime_m{};
    // map_unit_param at offset 0xa0
    const float* mRange_m{};
    // map_unit_param at offset 0xa8
    const float* mAtkRadiusMax_m{};
    // 0xb0..0xd8, fields only used by enter_/calc_ (not decompiled yet)
    u8 _b0[0xd9 - 0xb0];
    /// Runtime force-delete flag returned by isForceDeleteRequested; derived from the
    /// IsForceDelete static param.
    bool mIsForceDelete{};  // 0xd9
    // 0xda..0x17f, fields only used by enter_/calc_ (not decompiled yet)
    u8 _da[0x180 - 0xda];
};

}  // namespace uking::ai
