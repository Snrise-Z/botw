#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysIProcessMeter.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Collects the process timing bars shown by the game's process meter.
class ProcessMeter : public IProcessMeter, public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ProcessMeter)
public:
    /// The kind of bar a measurement belongs to.
    enum class Type : s32;

    ProcessMeter();
    ~ProcessMeter() override;

    void measureProcessBegin(sead::CoreId core_id, const sead::SafeString& name,
                             const sead::Color4f& color) override;
    void measureProcessEnd(sead::CoreId core_id) override;
    void measureProcessBeginSystem(const sead::SafeString& name,
                                   const sead::Color4f& color) override;
    void measureProcessEndSystem() override;

    void calc();
    void measureBegin(const sead::SafeString& name, Type type);
    void measureEnd();
    void measureBeginSystem(const sead::SafeString& name, Type type);
    void measureEndSystem();

private:
    u8 _30[0x20];           // 0x30
    s32 mSectionsCapacity;  // 0x50
    void** mSections;       // 0x58
    s32 mEntriesCapacity;   // 0x60
    void** mEntries;        // 0x68
    s32 mCount;             // 0x70
    s32 mActiveCount;       // 0x74
    void** mBarArray;       // 0x78
    u8 mCoreEnableMask[4];  // 0x80
    sead::Color4f mColor;   // 0x84
    bool mEnabled;          // 0x94
    bool mVisible;          // 0x95
    bool mSystemEnabled;    // 0x96
    ProcessMeter* mSelf;    // 0x98
};
KSYS_CHECK_SIZE_NX150(ProcessMeter, 0xa0);

}  // namespace gsys
