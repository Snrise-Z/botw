#include <gsys/gsysProcessMeter.h>

#include <thread/seadAtomic.h>

#include <gsys/gsysORUtil.h>

namespace gsys {

namespace {

// Colors used by each process type. A type has two colors; which one is used depends on the
// current value of the core's enable flag.
sead::Color4f sProcessColors[7][2] = {
    {{1.0f, 0.8f, 0.0f, 1.0f}, {0.92f, 0.57f, 0.06f, 1.0f}},
    {{1.0f, 0.8f, 0.0f, 1.0f}, {0.92f, 0.57f, 0.06f, 1.0f}},
    {{0.0f, 0.9f, 1.0f, 1.0f}, {0.0f, 0.9f, 1.0f, 1.0f}},
    {{1.0f, 0.8f, 0.0f, 1.0f}, {0.92f, 0.57f, 0.06f, 1.0f}},
    {{1.0f, 0.1f, 0.0f, 1.0f}, {1.0f, 0.2f, 0.0f, 1.0f}},
    {{1.0f, 0.8f, 0.0f, 1.0f}, {0.92f, 0.57f, 0.06f, 1.0f}},
    {{0.92f, 0.45f, 0.21f, 1.0f}, {0.92f, 0.45f, 0.21f, 1.0f}},
};

// Index into mCoreEnableMask used by the system measurements.
constexpr s32 cSystemCoreIndex = 3;

}  // namespace

ProcessMeter::ProcessMeter()
    : mSections(), mEntries(), mSectionCount(0), mHighlightedName(nullptr), mColor(),
      mEnabled(false), mVisible(true), mCollectEnabled(false), mSelf(this) {}

SEAD_SINGLETON_DISPOSER_IMPL(ProcessMeter)

ProcessMeter::~ProcessMeter() {
    // sead::SafeString is trivially destructible, so the allocations only need to be freed.
    if (mCoreName0)
        operator delete(mCoreName0);
    if (mCoreName1)
        operator delete(mCoreName1);
    if (mCoreName2)
        operator delete(mCoreName2);
    if (mSystemName)
        operator delete(mSystemName);
    mSections.freeBuffer();
    mEntries.freeBuffer();
}

// NON_MATCHING: the SafeString type and terminator constants are hoisted out of the repeated
// allocation blocks and kept in saved registers, making the stack frame 16 bytes larger; the
// instruction stream is otherwise equivalent.
void ProcessMeter::initialize(sead::Heap* heap, sead::Heap* bar_heap) {
    mCoreName0 = nullptr;
    mEnabled = bar_heap != nullptr;
    if (bar_heap) {
        // Allocate the string's backing storage; the pointer is not retained further.
        new (bar_heap) u8[0x140000];
        mCoreName0 = new (bar_heap) sead::SafeString();
    }
    mCoreName1 = nullptr;
    if (mEnabled) {
        new (bar_heap) u8[0x140000];
        mCoreName1 = new (bar_heap) sead::SafeString();
    }
    mCoreName2 = nullptr;
    if (mEnabled) {
        new (bar_heap) u8[0x140000];
        mCoreName2 = new (bar_heap) sead::SafeString();
    }
    mSystemName = nullptr;
    new (heap) u8[0x1400];
    mSystemName = new (heap) sead::SafeString();
    mSectionCount = 0;
    mEntryCount = mSectionCount;
    if (mEnabled) {
        mSections.tryAllocBuffer(0x4000, bar_heap);
        mEntries.tryAllocBuffer(0x4000, bar_heap);
        for (s32 i = 0; i < 4; ++i)
            mCoreEnableMask[i] = 0;
    }
    ORUtil::setNodeMeta(this, ORUtil::Category::Detail, ORUtil::Attribute::Debug, bar_heap);
}

void ProcessMeter::calc() {
    if (!mEnabled)
        return;

    if (!mCollectEnabled) {
        mSectionCount = 0;
        return;
    }

    mEntryCount = 0;
    const s32 section_count = mSectionCount;
    for (s32 i = 0; i < section_count; ++i) {
        const char* name = mSections[i];

        bool already_recorded = false;
        for (s32 k = 0; k < mEntryCount; ++k) {
            if (name == mEntries[k]) {
                already_recorded = true;
                break;
            }
        }

        if (already_recorded || name == nullptr || name[0] == '\0')
            continue;

        mEntries[mEntryCount++] = name;
    }

    mCollectEnabled = false;
    mSectionCount = 0;
}

void ProcessMeter::measureProcessBegin(sead::CoreId core_id, const sead::SafeString&,
                                       const sead::Color4f&) {
    sead::CoreIdMask mask(core_id);
}

void ProcessMeter::measureProcessEnd(sead::CoreId core_id) {
    sead::CoreIdMask mask(core_id);
}

void ProcessMeter::measureProcessBeginSystem(const sead::SafeString&, const sead::Color4f&) {}

void ProcessMeter::measureProcessEndSystem() {}

// NON_MATCHING: the highlighted-name alpha is computed eagerly and combined with a conditional
// select instead of being computed in a branch, so the block layout differs slightly.
void ProcessMeter::measureBegin(const sead::SafeString& name, Type type) {
    if (!mVisible)
        return;
    if (!mEnabled)
        return;

    const sead::CoreId core_id = sead::CoreInfo::getCurrentCoreId();
    const u8 flag = mCoreEnableMask[core_id];
    mCoreEnableMask[core_id] = 1 - flag;

    const char* name_str = name.cstr();
    sead::Color4f color = sProcessColors[static_cast<u32>(type)][flag];
    if (mEnabled) {
        mSections[mSectionCount++] = name_str;
        if (mHighlightedName) {
            if (mHighlightedName == name_str)
                color = sead::Color4f::cRed;
            else
                color.a = 0;
        }
    }
    mSelf->measureProcessBegin(core_id, name, color);
}

void ProcessMeter::measureEnd() {
    if (!mVisible)
        return;
    if (!mEnabled)
        return;

    mSelf->measureProcessEnd(sead::CoreInfo::getCurrentCoreId());
}

void ProcessMeter::measureBeginSystem(const sead::SafeString& name, Type type) {
    if (!mVisible)
        return;

    const u8 flag = mCoreEnableMask[cSystemCoreIndex];
    mCoreEnableMask[cSystemCoreIndex] = 1 - flag;

    sead::Color4f color = sProcessColors[static_cast<u32>(type)][flag];
    if (mHighlightedName)
        color.a = 0;
    mSelf->measureProcessBeginSystem(name, color);
}

void ProcessMeter::measureEndSystem() {
    if (!mVisible)
        return;

    mSelf->measureProcessEndSystem();
}

}  // namespace gsys
