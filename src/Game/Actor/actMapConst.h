#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Base class for the "map constant" actors that represent map placement objects: objects that are
/// placed once when the map is loaded and are not normally moved afterwards, either with (active)
/// or without (passive) physics and AI. The base class tracks the placement transform and snaps
/// the actor's rigid body back to it.
class MapConst : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(MapConst, ksys::act::Actor)

public:
    explicit MapConst(const ksys::act::BaseProc::CreateArg& arg);
    ~MapConst() override;

    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) override;
    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    s32* getLife() override;
    ksys::act::DieInfo* getDieInfo() override;

protected:
    /* 0x83c */ s32 mLife = 0;
    /* 0x840 */ f32 mTraverseDist = 0.0f;
    /// Set when the actor is running its calc; cleared while it is asleep.
    /* 0x844 */ bool mIsActive = true;
    /* 0x845 */ bool mIsSleeping = false;
    /* 0x846 */ bool mIsDeleted = false;
    /* 0x848 */ ksys::act::DieInfo mDieInfo;
};
KSYS_CHECK_SIZE_NX150(MapConst, 0x850);

/// Base class for the active "map constant" actors. It keeps the placement object's static
/// compound instance and its physics bodies in sync with the actor's awake state.
class MapConstActiveBase : public MapConst {
    SEAD_RTTI_OVERRIDE(MapConstActiveBase, MapConst)

public:
    explicit MapConstActiveBase(const ksys::act::BaseProc::CreateArg& arg);
    ~MapConstActiveBase() override;

    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) override;
    void onDeleteRequested_(ksys::act::BaseProc::DeleteReason reason) override;
    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    bool canWakeUp_() override;
};
KSYS_CHECK_SIZE_NX150(MapConstActiveBase, 0x850);

/// Base class for the passive "map constant" actors. Like MapConstActiveBase, it decides at calc
/// setup whether the placement object should be part of a static compound or have its physics
/// bodies simulated.
class MapConstPassiveBase : public MapConst {
    SEAD_RTTI_OVERRIDE(MapConstPassiveBase, MapConst)

public:
    explicit MapConstPassiveBase(const ksys::act::BaseProc::CreateArg& arg);

    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void onPreDeleteStart_(ksys::act::BaseProc::PrepareArg& arg) override;
    void onDeleteRequested_(ksys::act::BaseProc::DeleteReason reason) override;
    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
};
KSYS_CHECK_SIZE_NX150(MapConstPassiveBase, 0x850);

/// A passive "map constant" actor: a placement object without physics or AI that is normally
/// merged into a static compound instance.
class MapConstPassive : public MapConstPassiveBase {
    SEAD_RTTI_OVERRIDE(MapConstPassive, MapConstPassiveBase)

public:
    explicit MapConstPassive(const ksys::act::BaseProc::CreateArg& arg)
        : MapConstPassiveBase(arg) {}
    ~MapConstPassive() override;

    static MapConstPassive* construct(const ksys::act::BaseProc::CreateArg& arg, sead::Heap* heap);

    void enterCalcSetup() override;
    void onEnterCalcInit() override;
};
KSYS_CHECK_SIZE_NX150(MapConstPassive, 0x850);

}  // namespace uking::act
