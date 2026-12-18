#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

// TODO: incomplete.
class ControllerEnableRequester {
    ControllerEnableRequester() : mCombinedRequestState(true), mDefaultCombinedRequest(true) {
        mRequestState[0] = 2;
        mRequestState[1] = 2;
    }
    SEAD_SINGLETON_DISPOSER(ControllerEnableRequester)

public:
    virtual ~ControllerEnableRequester();

    /// Sets the controller enable request for @a index to @a state. The state is one of the
    /// values stored in mRequestState (0/1/2).
    void setRequestState(s32 index, s32 state);

private:
    s32 mRequestState[2];          // 0x28
    bool mCombinedRequestState;    // 0x30
    bool mDefaultCombinedRequest;  // 0x31
};
KSYS_CHECK_SIZE_NX150(ControllerEnableRequester, 0x38);

}  // namespace uking
