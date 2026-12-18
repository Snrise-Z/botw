#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Scene/Stage.h"
#include "Game/Scene/StageBase.h"
#include "Game/Scene/StageReceiver.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"

namespace sead {
class DirectResource;
class Heap;
}  // namespace sead

namespace gsys {
class ModelScene;
}  // namespace gsys

namespace uking {

class StageArg;
class Title;

/// The stage that runs the title screen.
class TitleStage : public Stage, public StageBase {
    SEAD_RTTI_OVERRIDE(TitleStage, Stage)

public:
    TitleStage();
    ~TitleStage() override;

    s32 getStageType() const override { return 3; }
    bool init(StageArg* arg) override;

    /// Enables the two stage receivers that were set up by the binder.
    virtual void setReceiverEnabled(StageReceiver* receiver, StageReceiver* source);
    /// Hook that runs after init() has set up the stage.
    virtual void onEnter() {}
    virtual void calc();
    /// Hook that runs after calc().
    virtual void onCalcEnd() {}
    virtual void unload();
    /// Whether the stage has finished running.
    virtual bool isDone() { return true; }
    virtual void onPause() {}
    virtual void onResume() {}

private:
    /* 0x10 */ sead::Heap* mHeap = nullptr;
    /* 0x18 */ sead::DirectResource* mArchive = nullptr;
    /* 0x20 */ gsys::ModelScene* mModelScene = nullptr;
    /* 0x28 */ Title* mTitle = nullptr;
    /* 0x30 */ s32 mState = 0;
    /* 0x34 */ s32 mCounter = 0;
    /* 0x38 */ ksys::evt::BaseProcLinkForEvent mEvent;
};
KSYS_CHECK_SIZE_NX150(TitleStage, 0x1f8);

}  // namespace uking
