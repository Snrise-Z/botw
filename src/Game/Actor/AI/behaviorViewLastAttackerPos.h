#pragma once

#include "Game/Actor/AI/behaviorNeckControlBase.h"

namespace uking::behavior {

class ViewLastAttackerPos : public NeckControlBase {
    SEAD_RTTI_OVERRIDE(ViewLastAttackerPos, NeckControlBase)
public:
    explicit ViewLastAttackerPos(const InitArg& arg);
    ~ViewLastAttackerPos() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

protected:
    void calcLookAtPos(sead::Vector3f* pos) const override;
};
KSYS_CHECK_SIZE_NX150(ViewLastAttackerPos, 0x38);

}  // namespace uking::behavior
