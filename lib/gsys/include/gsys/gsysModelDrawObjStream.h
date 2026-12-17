#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelDrawObj.h"

namespace gsys {

/// Collects the draw objects that are queued for one render pass.
///
/// Depending on the flags passed to begin(), the stream either stores the draw objects as a list
/// of pointers or as a list of records that carry the per-instance state the renderer needs.
class ModelDrawObjStream {
    friend class ModelUnitDrawArray;

public:
    ModelDrawObjStream();
    ~ModelDrawObjStream();

    /// Resets the stream. `store_records` selects the record layout, `visible` is a render flag
    /// and `index` selects the work buffer slot that is used.
    void begin(bool store_records, bool visible, int index);

    /// Appends a draw object to the stream. `value` and `type` are stored with the object.
    void add(const ModelDrawObj* object, u32 value, int type);

    /// Advances the write cursor of the work buffer slot selected by begin().
    void end(int index);

    /// The per-instance record that is stored when begin() selects the record layout.
    struct Entry {
        u32 mValue;                                                // 0x00
        u16 mRenderFlags;                                          // 0x04
        u8 mType;                                                  // 0x06
        u8 _07[0x08 - 0x07];                                       // 0x07
        const agl::lght::LocalLightMapObj* mLightMap;              // 0x08
        agl::UniformBlock* mUniformBlock;                          // 0x10
        const agl::cull::OcclusionQuerySphere3f* mOcclusionQuery;  // 0x18
        u16 mSlot;                                                 // 0x20
        u8 _22[0x30 - 0x22];                                       // 0x22
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x30);

    /// Returns the buffer that begin() selected, or nullptr when no records are stored.
    const Entry* mount() const;

    /// The number of draw objects that have been added to the stream.
    s32 getCount() const { return mCount; }
    /// Whether the stream was set up to store records instead of a list of object pointers.
    bool storesRecords() const { return (mFlags & 2) != 0; }

private:
    s32 mCount;                        // 0x00
    Entry* mEntryBuffer;               // 0x08
    const ModelDrawObj** mObjectList;  // 0x10
    u16 mFlags;                        // 0x18
};
KSYS_CHECK_SIZE_NX150(ModelDrawObjStream, 0x20);

}  // namespace gsys
