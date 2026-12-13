#include "aal/ShapeMgr.h"

#include <cstddef>
#include <new>

#include <heap/seadHeap.h>

#include "aal/Shape.h"
#include "aal/ShapeTemplate.h"

namespace aal {

// NON_MATCHING: the compiler schedules the stores for the three trailing fields
// before the fixed string's vtable store instead of after it; the values written
// are identical.
ShapeMgr::ShapeMgr()
    : mCriticalSection(), mInitialized(false), mFlags(0), mMinDistance(0.1f), mMaxDistance(10.0f),
      mName() {
    _f0[0] = 1.0f;
    _f0[1] = 0.5f;
    _f0[2] = 1.0f;
    _f0[3] = 1.0f;
    _f0[4] = 0.0f;
    _f0[5] = 1.0f;
    _f0[6] = 0.0f;
    _f0[7] = 1.0f;
    _f0[8] = 0.0f;
    _f0[9] = 1.0f;
    _f0[10] = 1.0f;
    _f0[11] = 0.0f;
    _f0[12] = 0.0f;
    _f0[13] = 1.0f;

    _e0 = 0;
    _e4 = false;
    _e8 = 0;

    mTemplateList.initOffset(offsetof(ShapeTemplate, mListNode));
    mShapeList.initOffset(offsetof(Shape, mListNode));

    mName.clear();
    mFlags |= 0xcb;
}

ShapeMgr::~ShapeMgr() {
    mTemplateList.clear();
}

// NON_MATCHING: the ordering comparisons are normalised through -1/1 before being
// tested instead of branching on the sign directly, the list offset is reloaded
// instead of being cached in a register, and a no-op sead list-consistency walk
// that the original inlines is out-of-line in this tree. The resulting order is
// identical.
void ShapeMgr::addShape(Shape* shape) {
    if (shape == nullptr)
        return;

    mCriticalSection.lock();

    mShapeList.pushBack(shape);
    if (mShapeList.size() >= 2) {
        sead::ListNode* const end = mShapeList.endNode();
        sead::ListNode* node = mShapeList.nodeAt(1);
        while (node != end) {
            sead::ListNode* const next = node->next();
            Shape* const cur = mShapeList.shapeOf(node);
            sead::ListNode* basis = node->prev();
            if (mShapeList.shapeOf(basis)->getObjName() > cur->getObjName()) {
                do {
                    basis = basis->prev();
                } while (basis != end &&
                         mShapeList.shapeOf(basis)->getObjName() > cur->getObjName());
                mShapeList.eraseNode(node);
                mShapeList.insertAfterNode(basis, node);
            }
            node = next;
        }
    }

    mCriticalSection.unlock();
}

void ShapeMgr::removeShape(Shape* shape) {
    if (shape == nullptr)
        return;

    mCriticalSection.lock();

    mShapeList.erase(shape);

    mCriticalSection.unlock();
}

bool ShapeMgr::createAndRegisterTemplate(const sead::SafeStringBase<char>& name,
                                         const ShapeParam& param, sead::Heap* heap) {
    for (ShapeTemplate& tmpl : mTemplateList) {
        if (tmpl.getObjName() == name)
            return false;
    }

    ShapeTemplate* tmpl = new (heap) ShapeTemplate();
    tmpl->initialize(name, param);
    mTemplateList.pushBack(tmpl);
    return true;
}

}  // namespace aal
