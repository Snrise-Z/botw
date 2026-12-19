#pragma once

namespace xlink2 {
class UserInstanceSLink;
}

namespace eui {

/// The screen-side wrapper of an XLink SLink user. It owns the xlink2 user instance and forwards
/// the calc/destroy/activate calls to it.
///
/// SoundLink2User derives from both this wrapper and the xlink2::IUser interface, so this base is
/// not the first base of the object.
class SoundUser {
public:
    /// Runs the user instance's pre- and post-calculation.
    virtual void calc();
    /// Destroys the user instance.
    virtual void destroy();
    /// Activates the user instance and resets its action slots.
    virtual void activate();
    /// Deactivates the user instance.
    virtual void deactivate();
    /// Sets the property the screen drives from its draw target.
    virtual void setDrawTarget(s32 draw_target);
    /// Sets the property the screen drives from a button's sound property.
    virtual void setSoundProperty(s32 sound_property);

    xlink2::UserInstanceSLink* getUserInstance() const { return mUserInstance; }

    xlink2::UserInstanceSLink* mUserInstance;  // 0x08
};

}  // namespace eui
