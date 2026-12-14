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
    virtual ~SoundUser() = default;

    xlink2::UserInstanceSLink* getUserInstance() const { return mUserInstance; }

    xlink2::UserInstanceSLink* mUserInstance;  // 0x08
};

}  // namespace eui
