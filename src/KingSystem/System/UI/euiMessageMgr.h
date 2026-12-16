#pragma once

#include <container/seadBuffer.h>
#include <container/seadOffsetList.h>
#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiMessageSet.h"
#include "KingSystem/System/UI/euiSharcArchive.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

/// Loads the message sets (.msbt) used by the UI and hands them out by name.
class MessageMgr {
    SEAD_SINGLETON_DISPOSER(MessageMgr)

    /// Reads the text ruby option directly from the manager.
    friend class TagProcessor;

public:
    SEAD_RTTI_BASE(MessageMgr)

    /// A pair of colors used to draw a text gradation.
    struct GradationColor {
        sead::Color4u8 mStart;  // 0x00
        sead::Color4u8 mEnd;    // 0x04
    };
    KSYS_CHECK_SIZE_NX150(GradationColor, 0x8);

    /// One loaded message archive.
    class Archive : public sead::IDisposer {
    public:
        SEAD_RTTI_BASE(Archive)

        Archive(MessageMgr* messageMgr, sead::Heap* heap)
            : sead::IDisposer(heap, sead::IDisposer::HeapNullOption::UseSpecifiedOrContainHeap),
              mMessageMgr(messageMgr) {}

        ~Archive() override;

        virtual void load(sead::Heap* heap, void* data, u32 size);
        virtual void unload();

        sead::ListNode mListNode;               // 0x20
        eui::SharcArchive mSharcArchive;        // 0x30
        sead::Buffer<MessageSet> mMessageSets;  // 0x38
        MessageMgr* mMessageMgr;                // 0x48
        void* mData = nullptr;                  // 0x50
    };
    KSYS_CHECK_SIZE_NX150(Archive, 0x58);

    MessageMgr() { mArchives.initOffset(offsetof(Archive, mListNode)); }

    virtual ~MessageMgr();

    void initialize(sead::Heap* heap, u32 num_gradation_colors);
    void loadArchive(sead::Heap* heap, void* data, u32 size);
    void unloadArchive(void* data);

    MessageSet* getMessageSet(const sead::SafeString& name) const;
    MessageSet* getLayoutMessageSet(const sead::SafeString& name) const;

    void setGradationColor(u32 index, sead::Color4u8 start, sead::Color4u8 end);
    void dumpLastGotMessageSetInfo();

private:
    /// The loaded message archives, searched in order by the message set getters.
    sead::OffsetList<Archive> mArchives;  // 0x28
    /// The colors the text gradation tags interpolate between.
    sead::Buffer<GradationColor> mGradationColors;  // 0x40
    /// Whether ruby (furigana) text is shown; mirrors the game's TextRubyOnOff option.
    bool mTextRubyOnOff = true;  // 0x50
};
KSYS_CHECK_SIZE_NX150(MessageMgr, 0x58);

}  // namespace eui
