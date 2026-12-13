#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <thread/seadCriticalSection.h>
#include "aal/IAudioFrameProcess.h"

namespace aal {

/// Keeps track of the objects that are processed once per audio frame.
class AudioFrameProcessMgr : public sead::ListImpl {
public:
    AudioFrameProcessMgr();
    ~AudioFrameProcessMgr();

    bool addProcess(IAudioFrameProcess* process);
    void removeProcess(IAudioFrameProcess* process);

private:
    static void audioFrameCallback_(u64 arg);

    /// Returns the intrusive list node embedded in an audio frame process.
    sead::ListNode* getNode_(IAudioFrameProcess* process) const {
        return reinterpret_cast<sead::ListNode*>(reinterpret_cast<ptrdiff_t>(process) +
                                                 mNodeOffset);
    }
    /// Returns the object that owns the given intrusive list node.
    IAudioFrameProcess* getProcess_(sead::ListNode* node) const {
        return reinterpret_cast<IAudioFrameProcess*>(reinterpret_cast<ptrdiff_t>(node) -
                                                     mNodeOffset);
    }

    static AudioFrameProcessMgr* sInstance;

    s32 mNodeOffset = -1;                    // 0x14
    sead::CriticalSection mCriticalSection;  // 0x18
    bool mIsRegistered = false;              // 0x58
};
static_assert(sizeof(AudioFrameProcessMgr) == 0x60, "aal::AudioFrameProcessMgr size mismatch");

}  // namespace aal
