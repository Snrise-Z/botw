#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <xlink2/xlink2IUser.h>

#include "KingSystem/Utils/Types.h"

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

/// XLink user that represents a sound link (SLink) instance used by a UI screen.
class SoundLink2User : public xlink2::IUser, public SoundUser {
public:
    f32 getSortKey(const sead::Vector3f& pos) const override;
    sead::Matrix34f getAutoInputMtxSource() const override;
};

}  // namespace eui
