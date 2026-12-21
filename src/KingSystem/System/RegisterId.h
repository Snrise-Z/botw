#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Thread/MessageBroker.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {

/// Identifies a message broker registration by its id. Used by the vibration manager to obtain the
/// id of the broker it registered with.
class RegisterId : public IMessageBroker::SetIdArg {
    SEAD_RTTI_OVERRIDE(RegisterId, IMessageBroker::SetIdArg)
public:
    RegisterId() = default;
    ~RegisterId() override;
};
KSYS_CHECK_SIZE_NX150(RegisterId, 0x10);

}  // namespace ksys
