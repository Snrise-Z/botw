#include "Game/Scene/gameSceneTaskMgr.h"

#include <new>

namespace uking {

// NON_MATCHING: clang pairs the last reserved zero-store with the mSelf store and schedules mSelf
// earlier; the original clears the reserved block together and stores mSelf last. The stores are
// identical, only their order differs.
GameSceneTaskMgr::Invoker2::Invoker2(void* target)
    : mTarget(target), mMethod(nullptr), mReserved{} {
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
