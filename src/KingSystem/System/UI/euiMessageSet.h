#pragma once

#include "KingSystem/System/UI/euiMessageString.h"

// Declarations for the (not yet decompiled) eui message set types used by the UI code.

namespace eui {

class MessageSet {
public:
    MessageString tryFindMessage(const char* key) const;
};

class MessageMgr {
public:
    static MessageMgr* instance() { return sInstance; }

    MessageSet* getMessageSet(const sead::SafeString& name) const;

    static MessageMgr* sInstance;
};

s32 getMessage(sead::BufferedSafeString* out, const MessageString& msg);

}  // namespace eui
