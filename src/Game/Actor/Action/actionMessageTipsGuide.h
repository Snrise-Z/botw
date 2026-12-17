#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// One entry of the message-tips guide table used by EventOpenMessageTips. The "TipsType"
/// parameter selects the entry and @a guide_type is forwarded to the UI.
class MessageTipsGuide {
public:
    virtual ~MessageTipsGuide() = default;

    /// The guide value passed to the UI; -1 marks an unused entry.
    s32 guide_type = -1;  // 0x8
};
KSYS_CHECK_SIZE_NX150(MessageTipsGuide, 0x10);

}  // namespace uking::action
