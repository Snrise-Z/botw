#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Framework;
class Heap;
}  // namespace sead

namespace uking {

class GameScene;

namespace frm {

class System : public sead::hostio::Node {
    SEAD_RTTI_BASE(System)

public:
    struct InitArg {
        sead::Heap* heap;
        sead::Framework* framework;
    };

    class MotionSensor {
    public:
        MotionSensor();
        virtual ~MotionSensor() = default;

        static MotionSensor* getInstance();
        static void setInstance(MotionSensor* instance);

        void calcController();
        const sead::Matrix33f& getMotionMtx() const { return mMotionMtx; }

    private:
        friend class System;

        sead::Vector3f _8;               // 0x08
        sead::Vector3f _14;              // 0x14
        sead::Vector3f _20;              // 0x20
        sead::Vector3f _2c;              // 0x2c
        sead::Matrix33f mMotionMtx;      // 0x38
        sead::Matrix33f mPrevMotionMtx;  // 0x5c
        u8 _80[0x98 - 0x80];             // 0x80
    };

    System();
    virtual ~System();

    bool init(const InitArg& arg);

    bool isReady() const;
    void finalizeBootup();

    void preCalc(sead::Framework*& framework);
    void calcAndRunStateMachine(sead::Framework*& framework);
    void postCalc(sead::Framework*& framework);

private:
    sead::Heap* mHeap = nullptr;             // 0x08
    uking::GameScene* mGameScene = nullptr;  // 0x10
    MotionSensor mMotionSensor;              // 0x18
};

KSYS_CHECK_SIZE_NX150(System::MotionSensor, 0x98);
KSYS_CHECK_SIZE_NX150(System, 0xb0);

}  // namespace frm
}  // namespace uking
