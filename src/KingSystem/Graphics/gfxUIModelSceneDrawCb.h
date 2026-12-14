#pragma once

#include <gsys/gsysIModelScenePassCallback.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

/// Draw callback that renders the UI model scene.
class UIModelSceneDrawCb : public gsys::IModelScenePassCallback {
public:
    UIModelSceneDrawCb();
    virtual ~UIModelSceneDrawCb();

    void drawModelSceneOpa(u32 view_index) override;
};
KSYS_CHECK_SIZE_NX150(UIModelSceneDrawCb, 0x8);

}  // namespace ksys::gfx
