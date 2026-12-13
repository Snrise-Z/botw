#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

namespace sead {
class Heap;
}

namespace aal {

class Shape;
class ShapeParam;
class ShapeTemplate;

/// Manages the sound shapes and shape templates known to the audio system.
class ShapeMgr : public sead::hostio::Node {
public:
    ShapeMgr();
    virtual ~ShapeMgr();

    /// Registers a shape, keeping the shape list ordered by name.
    void addShape(Shape* shape);
    /// Unregisters a shape.
    void removeShape(Shape* shape);

    /// Creates a template from the given parameters and registers it, unless a
    /// template with the same name already exists.
    bool createAndRegisterTemplate(const sead::SafeStringBase<char>& name, const ShapeParam& param,
                                   sead::Heap* heap);

private:
    /// Shape list with access to the raw list nodes, used for reordering.
    class ShapeList : public sead::OffsetList<Shape> {
    public:
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }
        sead::ListNode* nodeAt(s32 index) const { return ListImpl::nth(index); }
        Shape* shapeOf(sead::ListNode* node) const { return listNodeToObj(node); }
        void eraseNode(sead::ListNode* node) { ListImpl::erase(node); }
        void insertAfterNode(sead::ListNode* node, sead::ListNode* node_to_insert) {
            ListImpl::insertAfter(node, node_to_insert);
        }
    };

    sead::OffsetList<ShapeTemplate> mTemplateList;  // 0x08
    ShapeList mShapeList;                           // 0x20

    sead::CriticalSection mCriticalSection;  // 0x38

    bool mInitialized;                // 0x78
    u32 mFlags;                       // 0x7c
    f32 mMinDistance;                 // 0x80
    f32 mMaxDistance;                 // 0x84
    sead::FixedSafeString<64> mName;  // 0x88
    u32 _e0;                          // 0xe0
    bool _e4;                         // 0xe4
    u64 _e8;                          // 0xe8
    f32 _f0[14];                      // 0xf0
};

static_assert(sizeof(ShapeMgr) == 0x128, "aal::ShapeMgr size mismatch");

}  // namespace aal
