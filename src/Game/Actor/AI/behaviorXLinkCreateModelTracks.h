#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/behaviorXLinkCreateBase.h"

namespace uking::behavior {

/// Draws an ELink from the model's position on entry to its current position.
class XLinkCreateModelTracks : public XLinkCreateBase {
    SEAD_RTTI_OVERRIDE(XLinkCreateModelTracks, XLinkCreateBase)
public:
    explicit XLinkCreateModelTracks(const InitArg& arg);
    ~XLinkCreateModelTracks() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    void getXLinkStartPos(sead::Vector3f* pos) override;
    void getXLinkEndPos(sead::Vector3f* pos) override;

private:
    /* 0x78 */ sead::Vector3f mStartPos;
};
KSYS_CHECK_SIZE_NX150(XLinkCreateModelTracks, 0x88);

}  // namespace uking::behavior
