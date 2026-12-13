#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class OnUiActorMgr : public sead::hostio::Node {
private:
    // The remaining polymorphic base classes are not modelled yet.
    u8 _8[0x10];  // 0x8

    SEAD_SINGLETON_DISPOSER(OnUiActorMgr)

public:
    OnUiActorMgr();
    virtual ~OnUiActorMgr();

    void init(sead::Heap* heap);

private:
    u8 _38[0x1f8 - 0x38];  // 0x38
};
KSYS_CHECK_SIZE_NX150(OnUiActorMgr, 0x1f8);

}  // namespace uking
