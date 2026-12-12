#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class GameScene;
class NavMeshLoadMgr;

class GameSceneTaskMgr {
public:
    // Binds a plain function (or a member function together with its object) so that it can be
    // invoked later, for example by a task running on another thread.
    class Invoker2 {
    public:
        using Function = void (*)();

        explicit Invoker2(void* target);
        virtual void m0_null();
        virtual ~Invoker2();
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
        using Method = void (GameScene::*)();

        Invoker2_GameScene(GameScene* scene, Method method);
        void invoke() override;
        Invoker2* copyTo(Invoker2* dest) override;

    protected:
        Invoker2_GameScene(const Invoker2_GameScene& other)
            : Invoker2(other.mTarget, other.mMethod) {}
    };

    // Binds a member function of a NavMeshLoadMgr.
    class Invoker2_NavMeshLoadMgr : public Invoker2 {
    public:
        using Method = void (NavMeshLoadMgr::*)();

        Invoker2_NavMeshLoadMgr(NavMeshLoadMgr* mgr, Method method);
        void invoke() override;
        Invoker2* copyTo(Invoker2* dest) override;

    protected:
        Invoker2_NavMeshLoadMgr(const Invoker2_NavMeshLoadMgr& other)
            : Invoker2(other.mTarget, other.mMethod) {}
    };
};

}  // namespace uking
