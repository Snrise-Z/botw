#pragma once

#include <prim/seadSafeString.h>

// Declaration for the (not yet decompiled) eui message manager used by the UI code.

namespace eui {

class MessageSet;

class MessageMgr {
public:
    static MessageMgr* instance() { return sInstance; }

    MessageSet* getMessageSet(const sead::SafeString& name) const;

    static MessageMgr* sInstance;
};

}  // namespace eui
