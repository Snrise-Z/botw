#pragma once

#include <gsys/gsysIModelScenePassCallback.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Draw callback that renders the UI model scene.
class UIModelSceneDrawCb : public gsys::IModelScenePassCallback {
public:
    UIModelSceneDrawCb();
    virtual ~UIModelSceneDrawCb();

    void drawModelSceneOpa(agl::DrawContext* draw_context, u32 pass_index, gsys::ModelScene* scene,
                           gsys::ModelSceneContext* context) override;
};
KSYS_CHECK_SIZE_NX150(UIModelSceneDrawCb, 0x8);

}  // namespace ksys::gfx
