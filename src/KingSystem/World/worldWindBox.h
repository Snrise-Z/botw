#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace ksys::world {

class ElementWindBox;

/// Owns a box rigid body which the active wind element borrows.
class WindBox {
public:
    WindBox();
    virtual ~WindBox();

    bool updateForPreDelete();
    void setDisableInDemo(bool disable) { mDisableInDemo = disable; }
    void setDirection(const sead::Vector3f& direction);
    void setTransform(const sead::Matrix34f& matrix);
    void setExtents(const sead::Vector3f& extents);
    void activate();
    /// Releases the element before removing the body. Call before destroying an active box.
    void deactivate(bool reset_links);

private:
    ElementWindBox* mElement;
    phys::RigidBody* mRigidBody;
    f32 mWindSpeed;
    sead::Vector3f mDirection;
    u32 mElementType;
    bool mDisableInDemo;
    bool mInitialized;
};
KSYS_CHECK_SIZE_NX150(WindBox, 0x30);

}  // namespace ksys::world
