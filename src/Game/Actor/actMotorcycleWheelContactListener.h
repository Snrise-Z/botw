#pragma once

namespace uking::act {

/// The Havok contact listener attached to a wheel's rigid body. The physics system owns it; only
/// its destructor is needed here, so the rest of the class is left opaque.
class MotorcycleWheelContactListener {
public:
    ~MotorcycleWheelContactListener();
};

}  // namespace uking::act
