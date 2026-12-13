#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>

namespace sead {
class Controller;
}

namespace ksys::act {

class AttClient;

enum class AttType {
    Action = 0,
    Lock = 1,
    SwordSearch = 2,
    Attack = 3,
    Appeal = 4,
    JumpRide = 5,
    NameBalloon = 6,
    LookOnly = 7,
    Invalid = 8,
};

// Make sure to update AttActionType if this is changed
enum class AttActionCode {
    None = 0x1800000,
    Talk,
    Listen,
    Awake,
    Grab,
    Open,
    Pick,
    Catch,
    CheckCatch,
    CatchWeapon,
    Skin,
    Sleep,
    Sit,
    Lumber,
    Pushpull,
    Read,
    Check,
    Boot,
    BootPStop,
    Leave,
    Remind,
    Buy,
    Ride,
    Wakeboard,
    WakeboardRide,
    RideRito,
    RideZora,
    Cook,
    KillTime,
    Display,
    DisplayBow,
    DisplayShield,
    PickUp,
    Pray,
    PullOut,
    Waterfall,
    CommandWait,
    CommandCome,
    Thrust,
    Put,
    PickToEvent,
    Dummy,
};

// clang-format off
SEAD_ENUM(AttActionType, None,Talk,Listen,Awake,Grab,Open,Pick,Catch,CheckCatch,CatchWeapon,Skin,Sleep,Sit,Lumber,Pushpull,Read,Check,Boot,BootPStop,Leave,Remind,Buy,Ride,Wakeboard,WakeboardRide,RideRito,RideZora,Cook,KillTime,Display,DisplayBow,DisplayShield,PickUp,Pray,PullOut,Waterfall,CommandWait,CommandCome,Thrust,Put,PickToEvent,Dummy)
SEAD_ENUM(AttPriorityType, Default,Enemy,Npc,Obj,ObjLow,ObjMiddle,ObjHigh,Bullet)
// clang-format on

/// Per-actor attention system. This is only a partial definition; only the fields
/// needed by AttClient are modelled so far.
class ActorAttention {
public:
    /// Returns whether the client with the given name exists and is enabled.
    bool isAttClientEnabled(const sead::SafeString& client) const;

    s32 getNumClients() const { return mNumClients; }

private:
    // TODO: model the remaining fields.
    /* 0x00 */ u8 _0[0x10];
    /* 0x10 */ s32 mNumClients;
    /* 0x14 */ u8 _14[4];
    /* 0x18 */ AttClient* mClients;
};

/// Global attention system. This is only a partial definition; only the fields
/// needed by AttClient are modelled so far.
class Attention {
public:
    Attention() = default;

    f32 getDistanceCenter() const { return mDistanceCenter; }
    f32 getDistanceWidth() const { return mDistanceWidth; }

private:
    u8 _0[0xd88];
    /* 0xd88 */ f32 mDistanceCenter;
    /* 0xd8c */ f32 mDistanceWidth;

public:
    void setSomeFn(bool (*fn)(void*));
    void setController(sead::Controller* controller);

    SEAD_SINGLETON_DISPOSER(Attention)
};

}  // namespace ksys::act
