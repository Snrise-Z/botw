#pragma once

namespace aal {

class ListenerMgr;
class SpeakerBalanceUnifierMgr;

/// Provides access to the singleton subsystems of the audio library.
class SystemAccessor {
public:
    static ListenerMgr* getListenerMgr();
    static SpeakerBalanceUnifierMgr* getSpeakerBalanceUnifierMgr();
};

}  // namespace aal
