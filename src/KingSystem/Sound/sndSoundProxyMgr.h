#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {
namespace map {
class Object;
}
}  // namespace ksys

namespace ksys::snd {

class SoundProxy;

/// Keeps track of the sound proxy actors in the current stage so that the proxy that was placed
/// for a map object can be looked up from that object.
class SoundProxyMgr {
public:
    SoundProxyMgr();

    /// Initialises the offset of the proxy list node inside SoundProxy. Called right after the
    /// manager is constructed.
    void init();

    /// Adds @a proxy to the list; called when a sound proxy actor is constructed.
    void add(SoundProxy* proxy);
    /// Removes @a proxy from the list; called when a sound proxy actor is destroyed.
    void remove(SoundProxy* proxy);

    /// Returns the sound proxy that was placed for @a obj, or nullptr if there is none.
    SoundProxy* findByObject(const map::Object* obj);

private:
    bool mIsInitialised = false;             // 0x00
    sead::OffsetList<SoundProxy> mProxies;   // 0x08
    sead::CriticalSection mCriticalSection;  // 0x20
};
KSYS_CHECK_SIZE_NX150(SoundProxyMgr, 0x60);

}  // namespace ksys::snd
