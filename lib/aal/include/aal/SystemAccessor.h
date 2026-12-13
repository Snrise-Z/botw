#pragma once

namespace aal {

class ListenerMgr;

/// Provides access to the singleton subsystems of the audio library.
class SystemAccessor {
public:
    static ListenerMgr* getListenerMgr();
};

}  // namespace aal
