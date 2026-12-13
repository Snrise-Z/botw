#pragma once

namespace aal {

class ListenerMgr;
class SpeakerBalanceUnifierMgr;
class System;

/// Provides access to the singleton subsystems of the audio library.
class SystemAccessor {
public:
    static ListenerMgr* getListenerMgr();
    static SpeakerBalanceUnifierMgr* getSpeakerBalanceUnifierMgr();
    static System* getSystem();
};

}  // namespace aal
