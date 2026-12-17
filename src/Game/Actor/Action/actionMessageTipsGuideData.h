#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include "Game/Actor/Action/actionMessageTipsGuide.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// The static message-tips guide data. Only the guide table is read by the action; the preceding
/// members are filled in by the translation unit's static initialiser and are not read here yet.
class MessageTipsGuideData {
public:
    u8 _0[0x148];

    /// The guide entries indexed by the "TipsType" parameter.
    sead::Buffer<MessageTipsGuide> mGuides;  // 0x148
};
KSYS_CHECK_SIZE_NX150(MessageTipsGuideData, 0x158);

}  // namespace uking::action
