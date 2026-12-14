#pragma once

namespace aal {

class Arbiter;
class FinalFxMgr;
class GroupMgr;
class ListenerMgr;
class Settings;
class SoundSourceUnifier;
class SpeakerBalanceUnifierMgr;
class System;

/// Provides access to the singleton subsystems of the audio library.
class SystemAccessor {
public:
    static Arbiter* getArbiter();
    static FinalFxMgr* getFinalFxMgr();
    static Settings* getSettings();
    static GroupMgr* getGroupMgr();
    static SoundSourceUnifier* getSoundSourceUnifier();
    static ListenerMgr* getListenerMgr();
    static SpeakerBalanceUnifierMgr* getSpeakerBalanceUnifierMgr();
    static System* getSystem();
};

}  // namespace aal
