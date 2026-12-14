#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Graphics/aglDebugTexturePage.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace gsys {

class Model;
class ModelSceneConfig;
class ModelSceneContext;

/// A component a ModelScene is built from. Components are notified about the scene's update and
/// rendering steps and may attach themselves to the scene's host I/O tree.
class ModelSceneComponent : public sead::hostio::Node {
public:
    ModelSceneComponent();
    virtual ~ModelSceneComponent();

    virtual void bind(Model* model);
    virtual void unbind(Model* model);
    virtual void preCalcView(ModelSceneContext* context);
    virtual void calcViewGPU(const ModelSceneContext& context);
    virtual void drawDebug(agl::DrawContext* draw_context, const ModelSceneContext& context) const;
    virtual void attachHostIO(sead::hostio::Node* node);

    void initializeComponent(const ModelSceneConfig* config, sead::Heap* heap);
    void setUpComponent(s32 size, sead::Heap* heap, sead::Heap* heap2);

protected:
    const ModelSceneConfig* mConfig = nullptr;     // 0x08
    agl::utl::DebugTexturePage mDebugTexturePage;  // 0x10
};
KSYS_CHECK_SIZE_NX150(ModelSceneComponent, 0x250);

}  // namespace gsys
