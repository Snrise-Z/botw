#include "Game/Scene/gameSceneTaskMgr.h"

#include <new>

namespace uking {

// NON_MATCHING: clang pairs the _38 zero-store with the mSelf store and schedules mSelf earlier;
// the original zeroes _30/_38 together and stores mSelf last. Identical stores, different schedule.
GameSceneTaskMgr::Invoker2::Invoker2(void* target)
    : mTarget(target), mMethod(nullptr), _20(nullptr), _28(nullptr), _30(nullptr), _38(nullptr) {
    mSelf = this;
}

void GameSceneTaskMgr::Invoker2::m0_null() {}

void GameSceneTaskMgr::Invoker2::invoke() {
    if (mTarget)
        reinterpret_cast<Function>(mTarget)();
}

GameSceneTaskMgr::Invoker2* GameSceneTaskMgr::Invoker2::copyTo(Invoker2* dest) {
    if (!mTarget)
        return nullptr;

    new (dest) Invoker2(mTarget, CopyTag{});
    return dest;
}

GameSceneTaskMgr::Invoker2_GameScene::Invoker2_GameScene(GameScene* scene,
                                                         void (GameScene::*method)())
    : Invoker2(scene) {
    mMethod = reinterpret_cast<decltype(mMethod)>(method);
}

void GameSceneTaskMgr::Invoker2_GameScene::invoke() {
    (static_cast<Invoker2*>(mTarget)->*mMethod)();
}

GameSceneTaskMgr::Invoker2* GameSceneTaskMgr::Invoker2_GameScene::copyTo(Invoker2* dest) {
    auto* d = static_cast<Invoker2_GameScene*>(dest);
    new (d) Invoker2_GameScene(*this);
    return d;
}

GameSceneTaskMgr::Invoker2_NavMeshLoadMgr::Invoker2_NavMeshLoadMgr(NavMeshLoadMgr* mgr,
                                                                   void (NavMeshLoadMgr::*method)())
    : Invoker2(mgr) {
    mMethod = reinterpret_cast<decltype(mMethod)>(method);
}

void GameSceneTaskMgr::Invoker2_NavMeshLoadMgr::invoke() {
    (static_cast<Invoker2*>(mTarget)->*mMethod)();
}

GameSceneTaskMgr::Invoker2* GameSceneTaskMgr::Invoker2_NavMeshLoadMgr::copyTo(Invoker2* dest) {
    auto* d = static_cast<Invoker2_NavMeshLoadMgr*>(dest);
    new (d) Invoker2_NavMeshLoadMgr(*this);
    return d;
}

}  // namespace uking
