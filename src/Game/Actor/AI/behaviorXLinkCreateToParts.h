#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/AI/behaviorXLinkCreateBase.h"

namespace uking::behavior {

/// Connects a local offset on an enemy to the origin of one of its parts actors.
class XLinkCreateToParts : public XLinkCreateBase {
    SEAD_RTTI_OVERRIDE(XLinkCreateToParts, XLinkCreateBase)
public:
    explicit XLinkCreateToParts(const InitArg& arg);

    // Keep init_ as the key function so the RTTI is emitted with the behaviour even though the
    // destructor has not been decompiled yet.
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    ~XLinkCreateToParts() override;

protected:
    void getXLinkStartPos(sead::Vector3f* pos) override;
    void getXLinkEndPos(sead::Vector3f* pos) override;

private:
    /* 0x78 */ sead::SafeString mPartsName;
    /* 0x88 */ const sead::Vector3f* mOffset{};
};
KSYS_CHECK_SIZE_NX150(XLinkCreateToParts, 0x90);

}  // namespace uking::behavior
