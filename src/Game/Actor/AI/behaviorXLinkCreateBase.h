#pragma once

#include <math/seadVectorFwd.h>
#include "Game/Actor/AI/behaviorOnStateXLinkCreate.h"

namespace uking::behavior {

/// Orients and scales the state's ELink emitter between two points supplied by the behaviour.
class XLinkCreateBase : public OnStateXLinkCreate {
    SEAD_RTTI_OVERRIDE(XLinkCreateBase, OnStateXLinkCreate)
public:
    explicit XLinkCreateBase(const InitArg& arg);
    ~XLinkCreateBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    virtual void getXLinkStartPos(sead::Vector3f* pos) {}
    virtual void getXLinkEndPos(sead::Vector3f* pos) {}

private:
    void updateEmitterTransformBetweenPoints();
};
KSYS_CHECK_SIZE_NX150(XLinkCreateBase, 0x78);

}  // namespace uking::behavior
