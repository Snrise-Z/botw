#include "KingSystem/System/UI/euiMessageMgr.h"

#include <gfx/seadColor.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include "KingSystem/System/UI/seadSharcArchiveResAccessor.h"

namespace eui {

MessageMgr::~MessageMgr() = default;

// NON_MATCHING: codegen only. The compiler stores the type information table pointer of the stack
// file reader (which the original never stores) and schedules the reader's member stores in a
// different order; the archive setup, message set allocation and per-entry work are identical.
void MessageMgr::Archive::load(sead::Heap* heap, void* data, u32 size) {
    mData = data;
    mSharcArchive.initialize(heap, data, size);

    const s32 num_sets =
        static_cast<const sead::SharcArchiveResAccessor*>(mSharcArchive.mArchiveRes)
            ->getFileCount();
    if (num_sets > 0)
        mMessageSets.tryAllocBuffer(num_sets, heap);

    SharcArchive::FileReader reader;
    mSharcArchive.startFileReader(&reader);

    while (reader.readNext()) {
        if (reader.getName().findIndex(".msbt") < 0)
            continue;

        // The archive holds more entries than the message sets that were allocated for it, so an
        // index past the end falls back to the first set.
        const s32 index = reader.getIndex();
        MessageSet& set = mMessageSets[index < mMessageSets.size() ? index : 0];
        // The message set only reads from the archive entry, which is why the const is cast away.
        set.initialize(const_cast<void*>(reader.getArchive()->getFileFast(index, nullptr)), heap);
    }
}

void MessageMgr::Archive::unload() {
    for (MessageSet& set : mMessageSets) {
        if (set.mMessage)
            set.finalize();
    }

    mMessageSets.freeBuffer();
    mSharcArchive.finalize();
}

MessageMgr::Archive::~Archive() {
    MessageMgr* const messageMgr = mMessageMgr;
    if (mListNode.isLinked())
        messageMgr->mArchives.erase(this);
}

// NON_MATCHING: the compiler reloads the white color between two of the stores and hoists the
// gradation buffer assignment above the fill loop; the fill itself is identical.
void MessageMgr::initialize(sead::Heap* heap, u32 num_gradation_colors) {
    if (num_gradation_colors < 1)
        return;

    if (!mGradationColors.tryAllocBuffer(num_gradation_colors, heap))
        return;

    GradationColor* color = mGradationColors.getBufferPtr();
    GradationColor* const end = color + num_gradation_colors;
    for (; color != end; ++color) {
        color->mStart = sead::Color4u8::cWhite;
        color->mEnd = sead::Color4u8::cWhite;
    }
}

void MessageMgr::loadArchive(sead::Heap* heap, void* data, u32 size) {
    auto* archive = new (heap) Archive(this, heap);
    archive->load(heap, data, size);
    mArchives.pushFront(archive);
}

// NON_MATCHING: the compiler allocates the pointers used to walk the archive list to
// different registers; the walk and the removal logic are identical.
void MessageMgr::unloadArchive(void* data) {
    for (auto& archive : mArchives) {
        if (archive.mData != data)
            continue;

        archive.unload();
        mArchives.erase(&archive);
        delete &archive;
        return;
    }
}

// NON_MATCHING: the compiler lays the loop's success path out after the loop (branching to
// the shared epilogue) rather than inline, and keeps the element stride in a scratch register;
// the logic is identical.
MessageSet* MessageMgr::getMessageSet(const sead::SafeString& name) const {
    sead::FixedSafeString<256> path;
    path.format("%s.msbt", name.cstr());

    for (auto& archive : mArchives) {
        const s32 index = archive.mSharcArchive.mArchiveRes->convertPathToEntryID(path);
        if (index >= 0) {
            MessageSet* set = &archive.mMessageSets[index];
            if (set)
                return set;
        }
    }

    return nullptr;
}

// NON_MATCHING: as in getMessageSet, only the placement of the loop's success path and the
// register holding the element stride differ; the logic is identical.
MessageSet* MessageMgr::getLayoutMessageSet(const sead::SafeString& name) const {
    sead::FixedSafeString<256> path;
    path.format("LayoutMsg/%s.msbt", name.cstr());

    for (auto& archive : mArchives) {
        const s32 index = archive.mSharcArchive.mArchiveRes->convertPathToEntryID(path);
        if (index >= 0) {
            MessageSet* set = &archive.mMessageSets[index];
            if (set)
                return set;
        }
    }

    return nullptr;
}

void MessageMgr::setGradationColor(u32 index, sead::Color4u8 start, sead::Color4u8 end) {
    GradationColor& color = mGradationColors[index];
    color.mStart = start;
    color.mEnd = end;
}

void MessageMgr::dumpLastGotMessageSetInfo() {
    // This debug dump is compiled out in release builds, hence the empty body.
}

SEAD_SINGLETON_DISPOSER_IMPL(MessageMgr)

}  // namespace eui
