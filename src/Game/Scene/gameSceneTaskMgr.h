#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace uking {

class GameScene;
class NavMeshLoadMgr;

class GameSceneTaskMgr {
public:
    GameSceneTaskMgr();
    ~GameSceneTaskMgr();

    void init(const sead::SafeString& name, sead::Heap* heap, void* arg, s32 priority);

    // Binds a plain function (or a member function together with its object) so that it can be
    // invoked later, for example by a task running on another thread.
    class Invoker2 {
    public:
        using Function = void (*)();

        explicit Invoker2(void* target);
        virtual void m0_null();
        virtual void invoke();
        virtual Invoker2* copyTo(Invoker2* dest);

    protected:
        struct CopyTag {};

        Invoker2(const Invoker2& other) : mTarget(other.mTarget) {}
        Invoker2(void* target, CopyTag) : mTarget(target) {}
        Invoker2(void* target, void (Invoker2::*method)()) : mTarget(target), mMethod(method) {}

        void* mTarget;                // 0x8
        void (Invoker2::*mMethod)();  // 0x10
        void* _20;                    // 0x20
        void* _28;                    // 0x28
        void* _30;                    // 0x30
        void* _38;                    // 0x38
        Invoker2* mSelf;              // 0x40
    };
    KSYS_CHECK_SIZE_NX150(Invoker2, 0x48);

    // Binds a member function of a GameScene.
    class Invoker2_GameScene : public Invoker2 {
    public:
        Invoker2_GameScene(GameScene* scene, void (GameScene::*method)());
        void invoke() override;
        Invoker2* copyTo(Invoker2* dest) override;

    protected:
        Invoker2_GameScene(const Invoker2_GameScene& other)
            : Invoker2(other.mTarget, other.mMethod) {}
    };

    // Binds a member function of a NavMeshLoadMgr.
    class Invoker2_NavMeshLoadMgr : public Invoker2 {
    public:
        Invoker2_NavMeshLoadMgr(NavMeshLoadMgr* mgr, void (NavMeshLoadMgr::*method)());
        void invoke() override;
        Invoker2* copyTo(Invoker2* dest) override;

    protected:
        Invoker2_NavMeshLoadMgr(const Invoker2_NavMeshLoadMgr& other)
            : Invoker2(other.mTarget, other.mMethod) {}
    };

private:
    void* mThread = nullptr;  // 0x00
    void* _8 = nullptr;       // 0x08
    void* _10 = nullptr;      // 0x10
    u8 _18[0x40];             // 0x18
    void* _58 = nullptr;      // 0x58
};
KSYS_CHECK_SIZE_NX150(GameSceneTaskMgr, 0x60);

}  // namespace uking
