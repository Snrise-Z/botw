#pragma once

#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::qst {

struct ActorData;
struct Indicator;
struct Quest;

struct Step {
    struct ActLink {
        struct InitArg {
            const char* name;                      // 0x00
            const char* unique_name;               // 0x08
            act::BaseProc* proc;                   // 0x10
            al::ByamlIter* default_timeline;       // 0x18
            al::ByamlIter* conditional_timelines;  // 0x20
            u32 display_distance_mode;             // 0x28
            bool disable_clipping;                 // 0x2c
            bool is_aoc;                           // 0x2d - only linked when the DLC is present
        };

        ActLink(const InitArg& arg, sead::Heap* heap);
        virtual ~ActLink();

        act::BaseProcLink link;                // 0x08
        u32 display_distance_mode;             // 0x18
        bool disable_clipping;                 // 0x1c
        bool is_aoc;                           // 0x1d - only linked when the DLC is present
        const char* name;                      // 0x20
        u32 name_hash;                         // 0x28
        al::ByamlIter* conditional_timelines;  // 0x30
        sead::Heap* heap;                      // 0x38
        al::ByamlIter* default_timeline;       // 0x40
        const char* unique_name;               // 0x48

        void unlink();
        bool linkActor(act::Actor* actor, const sead::SafeString& name) const;
    };
    KSYS_CHECK_SIZE_NX150(ActLink, 0x50);

    Step(const u8** iter_data, sead::Heap* heap);
    virtual ~Step();

    bool init(al::ByamlIter* step_iter, al::ByamlIter* dep_flags_iter,
              const sead::SafeString& quest_name);
    bool isActorLinked(act::Actor* actor) const;
    bool tryLinkActor(act::Actor* actor, const sead::SafeString& name) const;
    bool acquireIndicatorActor(act::Actor* actor) const;
    bool trySetNextFlag(bool flag, const sead::SafeString& name, bool aoc_flag,
                        bool next_start_event) const;
    void deactivate(const sead::SafeString& name);
    bool reset(const sead::SafeString& name, bool check_events, bool aoc_flag);
    void setState(const sead::SafeString& name, s32 state, bool aoc_flag);
    bool initActorData(Quest* quest, sead::BufferedSafeString* out_message);
    bool initIndicator(Quest* quest, sead::BufferedSafeString* out_message);
    bool hasStepStartEvent(al::ByamlIter* iter);

    sead::ObjArray<ActLink> links;
    u32 state = 0;  // 0x28
    gdt::FlagHandle dep_flag = gdt::InvalidHandle;
    const char* dep_flag_name = &sead::SafeString::cNullChar;
    u32 dep_flag_type = 3;
    bool has_step_start_event = false;
    bool next_flag_set = false;  // 0x3d - set once the flag that advances to the next step is on
    bool run_telop = false;      // 0x3e - a telop must be run when this step becomes active
    bool update_step = false;
    bool attention_off = false;
    const char* message_name = &sead::SafeString::cNullChar;
    const char* name = &sead::SafeString::cNullChar;
    gdt::FlagHandle next_flag = gdt::InvalidHandle;
    const char* next_flag_name = &sead::SafeString::cNullChar;
    sead::Heap* heap = nullptr;
    ActorData* actor_data = nullptr;
    Indicator* indicator_info = nullptr;
    al::ByamlIter* iter = nullptr;
};
KSYS_CHECK_SIZE_NX150(Step, 0x88);

}  // namespace ksys::qst
