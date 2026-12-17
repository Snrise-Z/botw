#pragma once

#include <container/seadObjArray.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Quest/qstManager.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::qst {

struct Step;

struct IndicatorActor {
    IndicatorActor();
    virtual ~IndicatorActor();

    act::BaseProcLink link;      // 0x08
    bool has_far;                // 0x18
    const char* instance_name;   // 0x20
    sead::Vector3f location;     // 0x28
    const char* name;            // 0x38
    const char* off_flag;        // 0x40
    u32 is_actor;                // 0x48 - 1 for IndicatorActors, 0 for IndicatorLocations
    bool is_remains;             // 0x4c
    u32 hash_instance_name = 0;  // 0x50
    u32 hash_name = 0;           // 0x54
};
KSYS_CHECK_SIZE_NX150(IndicatorActor, 0x58);

struct Indicator {
    Indicator(Step* step, sead::Heap* heap);
    virtual ~Indicator();

    bool init(al::ByamlIter* iter, sead::BufferedSafeString* out_message);
    void finalize();

    void acquireActors();
    bool acquireActor(act::Actor* actor);
    /// Returns the actor indicator at @a idx, or nullptr if @a idx is out of range.
    const IndicatorActor* getActor(int idx) const;
    /// Returns the location indicator at @a idx, or nullptr if @a idx is out of range.
    const IndicatorActor* getLocation(int idx) const;

    sead::ObjArray<IndicatorActor> actors;     // 0x08
    sead::ObjArray<IndicatorActor> locations;  // 0x28
    sead::Heap* heap;                          // 0x48
    Step* step;                                // 0x50
};
KSYS_CHECK_SIZE_NX150(Indicator, 0x58);

}  // namespace ksys::qst
