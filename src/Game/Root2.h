#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class Root2 {
    SEAD_SINGLETON_DISPOSER(Root2)
public:
    Root2() = default;
    virtual ~Root2() = default;

private:
    ksys::MesTransceiverId mTransceiverId1;
    ksys::MesTransceiverId mTransceiverId2;
};
KSYS_CHECK_SIZE_NX150(Root2, 0x58);

}  // namespace uking
