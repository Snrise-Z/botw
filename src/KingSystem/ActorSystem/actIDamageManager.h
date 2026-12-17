#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class Heap;
}

namespace ksys {
class Message;
}

namespace ksys::phys {
class MaterialMask;
}

namespace ksys::act {

class Actor;
class BaseProcLink;
class IDamageManager;

class DamageCallback {
    SEAD_RTTI_BASE(DamageCallback)
public:
    virtual ~DamageCallback();
    virtual void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6);

    DamageCallback* mPrev{};
    DamageCallback* mNext{};
    IDamageManager* mDamageManager{};
    u32 mEventId{};
};

class Struct20Base {
    SEAD_RTTI_BASE(Struct20Base)

public:
    virtual ~Struct20Base() = default;

    virtual void reset();
    virtual void combineMaybe(Struct20Base* other);
};

class IDamageManager {
public:
    explicit IDamageManager(Actor* actor) : mActor(actor) {}

    SEAD_RTTI_BASE(IDamageManager)

    virtual ~IDamageManager() = default;

    virtual u32 getDamage() = 0;
    virtual s32 getImpulse() = 0;
    virtual s32 getMinDmg() = 0;
    virtual s32 getReactionType() = 0;
    virtual s32 getDamageType() = 0;
    virtual bool checkDamageFlags(s32 damage_flag) = 0;
    virtual s32 getFlags2() = 0;
    virtual void addDamageCallback(s32 eventId, DamageCallback* callback);
    virtual void removeDamageCallback(DamageCallback* callback);

    virtual f32 getStasisBlowPowerRatio() = 0;
    virtual bool getStasisBlowVelocity(sead::Vector3f* velocity) = 0;
    virtual bool applyDamage(s32& life) = 0;
    virtual bool handleMessage(const ksys::Message& message) = 0;
    virtual void accumulateStasisBlowVelocity() = 0;
    virtual s32 getNumCallbacks() = 0;
    virtual bool initCallbacks(sead::Heap* heap) = 0;
    virtual void resetDamage() = 0;
    virtual void preDelete2() = 0;
    virtual void calcDamage() = 0;
    virtual bool allocStruct20(sead::Heap* heap) = 0;
    virtual void preDelete1() = 0;
    virtual s64 getDamagePos() = 0;
    virtual s64 getDamageNormal() = 0;
    virtual s32 getPosition() = 0;
    virtual bool getDamageDir(sead::Vector3f* dir) = 0;
    virtual bool getDamageDirNormalized(sead::Vector3f* dir) = 0;
    virtual bool getDamageDirection(sead::Vector3f* dir) = 0;
    virtual bool getHitDirection(sead::Vector3f* dir) = 0;
    virtual s32 getDamageImpulse() = 0;
    virtual const ksys::phys::MaterialMask* getAttackOtherMaterialMask() = 0;
    virtual s64 tgSensorMaterialOnHitMaybe() = 0;
    virtual bool getAttackSourceMtx(sead::Matrix34f* mtx) = 0;
    virtual BaseProcLink* getAttacker() = 0;
    virtual BaseProcLink* getDamageSourceProcLink() = 0;

    // Sturct20 for Damage receive/send?
    Struct20Base* mStruct20_a = nullptr;
    Struct20Base* mStruct20_b = nullptr;

    Actor* mActor = nullptr;

    sead::Buffer<DamageCallback*> mCallbacks{};

    // Callback status flags?
    s32 mField_30 = 0;
    /// Set while an event triggered by the actor (e.g. Demo007_1) is running; the shield damage
    /// manager does not calculate damage while it is set.
    s8 mDisableDamageCalc = 0;
};

inline DamageCallback::~DamageCallback() {
    if (mDamageManager)
        mDamageManager->removeDamageCallback(this);
}

}  // namespace ksys::act
