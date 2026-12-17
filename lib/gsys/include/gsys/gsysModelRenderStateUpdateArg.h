#pragma once

namespace gsys {

class G3dResMaterialEx;
class ModelRenderState;

/// Describes the material whose render state was updated together with the new state.
struct ModelRenderStateUpdateArg {
    G3dResMaterialEx* mMaterial;     // 0x00
    ModelRenderState* mRenderState;  // 0x08
};

}  // namespace gsys
