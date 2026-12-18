#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>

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

    void initialize(sead::Heap* heap, sead::Heap* bar_heap);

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
    sead::SafeString* mCoreName0;         // 0x30
    sead::SafeString* mCoreName1;         // 0x38
    sead::SafeString* mCoreName2;         // 0x40
    sead::SafeString* mSystemName;        // 0x48
    sead::Buffer<const char*> mSections;  // 0x50
    sead::Buffer<const char*> mEntries;   // 0x60
    sead::Atomic<s32> mSectionCount;      // 0x70
    s32 mEntryCount;                      // 0x74
    const char* mHighlightedName;         // 0x78
    u8 mCoreEnableMask[4];                // 0x80
    sead::Color4f mColor;                 // 0x84
    bool mEnabled;                        // 0x94
    bool mVisible;                        // 0x95
    bool mCollectEnabled;                 // 0x96
    IProcessMeter* mSelf;                 // 0x98
};
KSYS_CHECK_SIZE_NX150(ProcessMeter, 0xa0);

}  // namespace gsys
