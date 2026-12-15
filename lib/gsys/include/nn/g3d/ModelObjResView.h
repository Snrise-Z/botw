#pragma once

namespace nn::g3d {

class ResModel;

/// View of the leading resource pointer of a g3d model object. The SDK's nn::g3d::ModelObj keeps
/// m_ResModel private and exposes no accessor for it, so gsys reads it through this view.
struct ModelObjResView {
    const ResModel* mResModel;  // 0x00
};

}  // namespace nn::g3d
