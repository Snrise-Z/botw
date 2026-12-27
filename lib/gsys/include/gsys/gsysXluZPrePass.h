#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <prim/seadBitFlag.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRenderQueue.h"

namespace agl {
class DrawContext;
}

namespace sead {
class Heap;
}

namespace gsys {

class ModelSceneContext;

/// Runs the Z pre-pass of translucent models. The queued render units are grouped by their
/// XluZPrePass material ID, the groups are sorted front to back and the four passes of each group
/// are drawn.
class XluZPrePass {
public:
    XluZPrePass();
    virtual ~XluZPrePass();

    void initialize(sead::Heap* heap);
    void clear();
    bool isValid(const sead::BitFlag<u32>& flags) const;
    bool needsIndirectBuffer() const {
        return mXluQueue.mUnitNum >= 1 && (mXluQueue.mFlags & 0x81) != 0;
    }
    void sort();
    void draw(agl::DrawContext* draw_context, const ModelSceneContext& context,
              const sead::BitFlag<u32>& flags, bool a) const;

private:
    friend class ModelJobQueue;
    friend class ModelUnit;

    /// One XluZPrePass group: the deepest depth of its member render units and the group's slot.
    struct Entry {
        f32 mDepth;  // 0x00
        s16 mIndex;  // 0x04
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x08);

    ModelRenderQueue mOpaQueue;            // 0x08
    ModelRenderQueue mXluQueue;            // 0x48
    sead::PtrArray<Entry> mSortedEntries;  // 0x88
    u32 mEntryCapacity;                    // 0x98
    Entry* mEntries;                       // 0xa0
};
KSYS_CHECK_SIZE_NX150(XluZPrePass, 0xa8);

}  // namespace gsys
