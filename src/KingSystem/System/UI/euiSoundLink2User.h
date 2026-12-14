#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <xlink2/xlink2IUser.h>

#include "KingSystem/System/UI/euiSoundUser.h"
#include "KingSystem/Utils/Types.h"

namespace xlink2 {
class UserInstanceSLink;
}

namespace eui {

/// XLink user that represents a sound link (SLink) instance used by a UI screen.
class SoundLink2User : public xlink2::IUser, public SoundUser {
public:
    f32 getSortKey(const sead::Vector3f& pos) const override;
    sead::Matrix34f getAutoInputMtxSource() const override;
};

}  // namespace eui
