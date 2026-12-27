#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadNinSixAxisSensorAddon.h"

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
        f32 getGyroAngularSpeed() const;

    private:
        friend class System;

        bool validateMotionMtx(const sead::NinSixAxisSensorAddon::Sample& sample);

        sead::Vector3f mAngularVelocity = sead::Vector3f::zero;
        sead::Vector3f mAxisX = sead::Vector3f::ex;
        sead::Vector3f mAxisY = sead::Vector3f::ey;
        sead::Vector3f mAxisZ = sead::Vector3f::ez;
        sead::Matrix33f mMotionMtx = sead::Matrix33f::ident;      // 0x38
        sead::Matrix33f mPrevMotionMtx = sead::Matrix33f::ident;  // 0x5c
        bool mHasNewSample = false;
        s32 mControllerCount = 2;
        f32 mSmoothedLeftSpeed = 0.0f;
        f32 mSmoothedRightSpeed = 0.0f;
        s32 mMotionSyncCounter = 0;
        bool mIsMotionSynced = false;
        bool mResetPrevMotionMtx = false;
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
