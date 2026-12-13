#pragma once

#include <basis/seadTypes.h>

namespace uking {

/// Target object for GameScene's draw-method delegates. The original keeps a single file-local
/// instance of this class and binds its draw callbacks to that instance instead of to the scene.
/// The function list names those callbacks as the free functions uking::drawLayoutScene,
/// uking::drawKsysScene and uking::drawDebugSceneStubbed; in the original they are the member
/// functions bound here.
class GameSceneDrawMethod {
public:
    void drawLayoutScene(s32 arg);
    void drawKsysScene(s32 arg);
    void drawDebugSceneStubbed(s32 arg);
};

}  // namespace uking
