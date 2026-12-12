#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gdt {

class FlagBase;

// FIXME
class SaveMgr {
    SEAD_SINGLETON_DISPOSER(SaveMgr)
    SaveMgr();
    virtual ~SaveMgr();

private:
    // FIXME: the remaining SaveMgr data members are not decompiled yet. This filler keeps the
    // class at the allocation size used by createInstance (0x1de8).
    u8 _28[0x1dc0];

public:
    struct InitArg {
        sead::Heap* heap;
        u32 _8;
        u32 buf_size;
        u32 buf_alignment;
        u32 size2;
        u32 thread_priority;
        u32 _1c;
        sead::CoreIdMask thread_affinity;
        sead::SafeString save_common_str = "save_common";
        sead::SafeString save_act_str = "save_act";
        bool is_demo = false;
        sead::SafeString save_rid_demo_dir;
        void* _60 = nullptr;
        u32 _68 = 0;
        u32 _6c;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x70);

    void init(const InitArg& arg);
    void loadGameSaveData();

    /// Returns whether a save data file is currently loaded.
    bool someCheck();
    /// Re-saves the value of the given flag to the save data file.
    void someCheck_0(FlagBase* flag);
    /// Saves the value of the given S32 flag to the save data file.
    void someStuff(FlagBase* flag);
    /// Refreshes all flag categories from the save data file.
    void x_7();
    /// Starts tracking the flag with the given name for save number changes.
    void __auto8(const sead::SafeString& name);
};

KSYS_CHECK_SIZE_NX150(SaveMgr, 0x1de8);

}  // namespace ksys::gdt
