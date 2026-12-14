#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <xlink2/xlink2IUser.h>

#include "KingSystem/Utils/Types.h"

namespace eui {

/// XLink user that represents a sound link (SLink) instance used by a UI screen.
///
/// The class also derives from the screen's user wrapper, which owns the xlink2 UserInstance and
/// forwards the calc/destroy/activate calls to it. Only the xlink2::IUser interface is modelled
/// here so far, so the size check is omitted.
class SoundLink2User : public xlink2::IUser {
public:
    f32 getSortKey(const sead::Vector3f& pos) const override;
    sead::Matrix34f getAutoInputMtxSource() const override;
};

}  // namespace eui
