#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/behaviorOnChangeXLinkCreate.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

/// Emits an xlink at the target position read from the MainField static mubin.
class OnChangeXLinkCreateAtTarget : public OnChangeXLinkCreate {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreateAtTarget, OnChangeXLinkCreate)
public:
    explicit OnChangeXLinkCreateAtTarget(const InitArg& arg);
    ~OnChangeXLinkCreateAtTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void emitXLink() override;

private:
    /// Reads the "VolcanoEruptionField" entry's Translate from the "TargetPosMarker" list of the
    /// MainField static mubin and stores it in mTargetPos.
    bool getVolcanoEruptionTargetPosFromMainFieldMubin();

    /* 0x40 */ sead::SafeString mTargetUniqueName;
    /* 0x50 */ sead::Vector3f mTargetPos;
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreateAtTarget, 0x60);

}  // namespace uking::behavior
