#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Framework;
class Heap;
}  // namespace sead

namespace uking {

// TODO: incomplete. Only the parts used by uking::frm::System are modelled so far.
class GameScene {
public:
    struct InitArg {
        sead::Heap* heap;
        sead::Framework* framework;
    };

    GameScene();
    bool initialize(const InitArg& arg);

    void preCalc(sead::Framework*& framework);
    void calcAndRunStateMachine(sead::Framework*& framework);
    void postCalc(sead::Framework*& framework);

    static bool isOpenWorldDemo() { return sIsOpenWorldDemo; }

private:
    u8 _0[0x9e0];
    static bool sIsOpenWorldDemo;
};
KSYS_CHECK_SIZE_NX150(GameScene, 0x9e0);

bool areGameBootupResourcesReady(GameScene* scene);
void finalizeGameBootup(GameScene* scene);

}  // namespace uking
