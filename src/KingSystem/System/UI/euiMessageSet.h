#pragma once

#include "KingSystem/System/UI/euiMessageString.h"

// Declaration for the (not yet decompiled) eui message set type used by the UI code.

namespace eui {

class MessageSet {
public:
    MessageString tryFindMessage(const char* key) const;
};

}  // namespace eui
