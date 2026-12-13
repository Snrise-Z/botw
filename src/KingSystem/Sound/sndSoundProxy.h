#pragma once

#include <basis/seadTypes.h>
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
    ~SoundProxy() override;

    aal::Shape* getShape() const { return mShape; }
    void setShape(aal::Shape* shape);

    map::Object* getMapObject() const { return mMapObject; }
    void setMapObject(map::Object* obj) { mMapObject = obj; }
    void clearMapObject();

    /// Stops every XLink event emitted by this proxy.
    void stopAllEvents();

    /// Emits the SLink asset `name` and stores the resulting event in `handle`.
    void emitSLink(const sead::SafeString& name, xlink2::HandleSLink* handle);

    /// Stops the event referenced by `handle`.
    void stopSLink(xlink2::HandleSLink* handle, s32 arg);

private:
    aal::Shape* mShape = nullptr;       // 0x840
    sead::Vector3f _848{};              // 0x848
    sead::Vector3f _854{};              // 0x854
    sead::Vector3f _860{};              // 0x860
    map::Object* mMapObject = nullptr;  // 0x870
    sead::CriticalSection mCS;          // 0x878
    u8 _8b8[0x18];                      // 0x8b8
};
KSYS_CHECK_SIZE_NX150(SoundProxy, 0x8d0);

}  // namespace ksys::snd
