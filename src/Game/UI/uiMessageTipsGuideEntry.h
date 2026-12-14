#pragma once

#include <prim/seadSafeString.h>

namespace uking::ui {

/// One entry of the message-tips guide table: the id of the message to display and the name of the
/// game-data flag that records whether the guide has been seen.
struct MessageTipsGuideEntry {
    sead::SafeString message_id;  // 0x00
    sead::SafeString flag_name;   // 0x10
};

}  // namespace uking::ui
