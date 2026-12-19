#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::frm {

class ControllerRumbleAddon;
class RumbleThread;

class Controller : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(Controller)

private:
    class Input;

public:
    struct InitArg {
        void* _0;  // 0x00
        s32 _8;    // 0x08
        s32 _c;    // 0x0c
        bool _10;  // 0x10
    };

    Controller() = default;
    virtual ~Controller();

    bool init(const InitArg& arg, sead::Heap* heap);
    void calc();
    void calc_();

    /// Returns the state of the input tracker.
    u32 getState() const;

    /// Enables or disables the input flag identified by \a value.
    void setInputFlag(s64 value, bool enabled);

    /// Returns whether the input flag identified by \a value is set.
    bool isInputFlagSet(s64 value) const;

    /// Returns the input tracker that belongs to this controller.
    Input& getInput();

    /// Returns the sead controller that is currently accepting input, or nullptr if there is
    /// none.
    sead::Controller* getSeadController() const;

    void addSeadController(SeadController* controller);
    void removeSeadController(SeadController* controller);

private:
    // Tracks the state of the controllers that are connected to the game.
    class Input {
        SEAD_RTTI_BASE(Input)

    public:
        Input();
        virtual ~Input();

        u32 getState() const { return mState; }

        bool initialize(const InitArg& arg);
        void calc(bool& flag);

    private:
        u8 _8;                       // 0x08
        u8 _9[3];                    // 0x09
        u32 mFlags;                  // 0x0c
        u32 mHold;                   // 0x10
        f32 mLeftAnalogTrigger;      // 0x14
        f32 mRightAnalogTrigger;     // 0x18
        u32 mState;                  // 0x1c
        u32 _20;                     // 0x20
        u32 _24;                     // 0x24
        sead::Vector2f mLeftStick;   // 0x28
        sead::Vector2f mRightStick;  // 0x30
        sead::Vector2f _38[4];       // 0x38
    };

    // Holds the input flags toggled through setInputFlag().
    class InputFlags {
    public:
        InputFlags();
        virtual ~InputFlags();

        void setFlag(u64 bit, bool enabled);
        bool isFlagSet(u64 bit) const;
        void update();

    private:
        u32 mFlags = 0;  // 0x08
    };

    // Small polymorphic object owned by the controller. Purpose not known yet.
    class ControllerState {
    public:
        ControllerState() = default;
        virtual ~ControllerState() = default;

    private:
        u32 _8 = 0;  // 0x08
    };

    // Small polymorphic object allocated on the heap; destroyed by ~Controller().
    class Listener {
    public:
        Listener() = default;
        virtual ~Listener();

    private:
        // No data members.
    };

    Listener* mListener = nullptr;                      // 0x28
    u32 _30 = 0;                                        // 0x30
    Input mInput;                                       // 0x38
    InputFlags mInputFlags;                             // 0x90
    ControllerState mState;                             // 0xa0
    sead::OffsetList<SeadController> mSeadControllers;  // 0xb0
    sead::CriticalSection mCS;                          // 0xc8
    RumbleThread* mRumbleThread = nullptr;              // 0x108
    u32 _110 = 0;                                       // 0x110
    u32 _114 = 0;                                       // 0x114
    f32 _118 = 150.0f;                                  // 0x118
    f32 _11c = 15.0f;                                   // 0x11c
    f32 _120 = 270.0f;                                  // 0x120
    f32 _124 = 0;                                       // 0x124
    f32 _128 = 31.0f;                                   // 0x128
    u32 _12c = 2;                                       // 0x12c
    u8 _130 = 0;                                        // 0x130
    u8 _131 = 0;                                        // 0x131
    u8 _132 = 0;                                        // 0x132
    u8 _133 = 1;                                        // 0x133
    u8 _134 = 1;                                        // 0x134
    u8 _135 = 1;                                        // 0x135
    u32 _138 = 0;                                       // 0x138
};
KSYS_CHECK_SIZE_NX150(Controller, 0x140);

/// Returns the sead controller that is currently accepting input, or nullptr if there is none.
sead::Controller* getSeadController();

/// Empty hooks that Controller::init() calls inside the controller's heap scope, immediately before
/// it allocates the controller's listener object. They do nothing in release builds.
/// The original functions are unnamed nullsubs (0x7101267114 and 0x7101267118), so the names are
/// inferred from their only call site.
void prepareControllerListener();
void prepareControllerListener2();

}  // namespace ksys::frm
