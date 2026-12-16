#pragma once

namespace nn::g3d {

/// A skeletal animation resource.
///
/// This is a partial declaration: only the members used by gsys are exposed here.
class ResSkeletalAnim {
public:
    void Reset();

    /// Restores the animation curves from the resource data and returns the buffer that held the
    /// runtime curve data, or null if there was none. The caller has to free the buffer.
    void* ResetCurve();
};

}  // namespace nn::g3d
