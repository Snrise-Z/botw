#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

namespace sead {
class Camera;
}

namespace agl {
class DrawContext;
}

namespace gsys {

class ModelSceneContext;

/// The visualisation and debug draw data of a ModelScene.
class ModelSceneDebug : public sead::hostio::Node {
public:
    void calcGPU(ModelSceneContext* context, const sead::Camera* camera);
    void calcDebug(ModelSceneContext* context);
    void drawVisualizeOpa(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    void drawVisualizeXlu(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    bool isDebugClearColor() const;

    /// Non-zero while a debug visualisation is enabled.
    u64 getVisualizeMask() const { return mVisualizeMask; }

private:
    u8 _08[0x48 - 0x08];  // 0x08
    u64 mVisualizeMask;   // 0x48
};

}  // namespace gsys
