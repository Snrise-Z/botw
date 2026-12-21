#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include <aal/Shape.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::map {
class Object;
}

namespace xlink2 {
class HandleSLink;
}

namespace ksys::snd {

/// An actor that acts as a sound proxy: it owns a shape and emits XLink sound events for it.
class SoundProxy : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(SoundProxy, ksys::act::Actor)

public:
    explicit SoundProxy(const CreateArg& arg) : Actor(arg) {}
    ~SoundProxy() override;

    static SoundProxy* construct(const CreateArg& arg, sead::Heap* heap);

    aal::Shape* getShape() const { return mShape; }
    void setShape(aal::Shape* shape);

    map::Object* getMapObject() const { return mMapObject; }
    void setMapObject(map::Object* obj) { mMapObject = obj; }
    void clearMapObject();

    /// Stops every XLink event emitted by this proxy.
    void stopAllEvents();

    /// Starts fading the proxy out (used when it is no longer needed).
    void fadeOut();

    /// Sets the offset between the proxy's shape and its home position.
    void setTranslate(const sead::Vector3f& translate) { mTranslate = translate; }
    /// Arms the fade-out countdown that job1_2 runs.
    void setFadingOut(bool fading_out) { mIsFadingOut = fading_out; }

    /// Emits the SLink asset `name` and stores the resulting event in `handle`.
    void emitSLink(const sead::SafeString& name, xlink2::HandleSLink* handle);

    /// Stops the event referenced by `handle`.
    void stopSLink(xlink2::HandleSLink* handle, s32 arg);

protected:
    /// Whether the actor should be initialised; sound proxies always are.
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;

private:
    aal::Shape* mShape = nullptr;                      // 0x840
    sead::Vector3f mTranslate = sead::Vector3f::zero;  // 0x848
    sead::Vector3f _854 = sead::Vector3f::zero;        // 0x854
    sead::Vector3f _860 = sead::Vector3f::zero;        // 0x860
    map::Object* mMapObject = nullptr;                 // 0x870
    sead::CriticalSection mCS;                         // 0x878
    bool mIsFadingOut = false;                         // 0x8b8
    s32 mFadeOutTimer = 0;                             // 0x8bc
    /// Node used by SoundProxyMgr to link registered proxies.
    sead::ListNode mListNode;  // 0x8c0
};
KSYS_CHECK_SIZE_NX150(SoundProxy, 0x8d0);

}  // namespace ksys::snd
