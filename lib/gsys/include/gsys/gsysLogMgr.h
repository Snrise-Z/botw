#pragma once

#include <heap/seadDisposer.h>

namespace gsys {

/// The game's logging manager. Only the singleton interface is modelled so far.
class LogMgr {
    SEAD_SINGLETON_DISPOSER(LogMgr)

public:
    LogMgr() = default;
    virtual ~LogMgr();
};

}  // namespace gsys
