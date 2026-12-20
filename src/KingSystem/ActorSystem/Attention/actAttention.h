#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>

namespace sead {
class Controller;
}

namespace ksys::act {

class ActorLinkConstDataAccess;
class AttClient;
class BaseProcLink;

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

/// Global attention system. This is only a partial definition; only the fields
/// needed by AttClient are modelled so far.
class Attention {
public:
    Attention() = default;
    virtual ~Attention();

    f32 getDistanceCenter() const { return mDistanceCenter; }
    f32 getDistanceWidth() const { return mDistanceWidth; }

private:
    u8 _0[0xd80];
    /* 0xd88 */ f32 mDistanceCenter;
    /* 0xd8c */ f32 mDistanceWidth;

public:
    void setSomeFn(bool (*fn)(void*));
    void setController(sead::Controller* controller);

    /// @return whether the attention system currently has an actor to point at.
    /// The body (0x7100d74114) has not been decompiled yet; only its signature is known.
    bool hasAttentionTarget() const;

    /// Acquires the actor the attention system currently points at.
    bool getAttentionTargetActor(ActorLinkConstDataAccess* accessor);

    /// Writes the attention target actor's proc link to @a link and returns whether there is one.
    bool getAttentionTargetActor(BaseProcLink* link);

    /// Returns whether no actor is stored in the attention slot for @a priority.
    bool isAttentionTargetSlotEmpty(s32 priority) const;

    /// Acquires the actor stored at @a index in the attention slot for @a priority into @a
    /// accessor.
    bool getAttentionTargetActor(s32 priority, s32 index, ActorLinkConstDataAccess* accessor);

    /// Marks @a link as an actor the attention system points at; does nothing when @a link has no
    /// actor.
    void setAttentionTarget(const BaseProcLink* link);

    /// Registers a flag the attention system polls to decide whether the player may act on the
    /// current target; pass nullptr to clear it.
    void setTargetActionEnabled(bool* enabled);

    /// Returns whether the attention system is currently pointing at an actor whose action code
    /// is @p action_code.
    bool isCurrentAttActionCode(AttActionCode action_code);

    /// Stores @a action_code and @a client as the attention system's current interaction target.
    void setAttentionTargetActionCode(AttActionCode action_code, AttClient* client);

    /// Returns the action code of the actor at @a index in the attention slot for @a priority,
    /// or 0 if there is no such actor.
    /// The body (0x7100d74430) has not been decompiled yet; only its signature is known.
    AttActionCode getAttentionTargetActionCode(s32 priority, s32 index);

    SEAD_SINGLETON_DISPOSER(Attention)
};

}  // namespace ksys::act
