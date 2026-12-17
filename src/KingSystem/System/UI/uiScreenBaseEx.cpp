#include "KingSystem/System/UI/uiScreenBaseEx.h"
#include "KingSystem/System/UI/uiControl.h"

namespace ksys::ui {

// NON_MATCHING: the secondary vtables resolve to different offsets inside the vtable group because
// the base classes do not declare their full virtual function set yet; the compiler also orders the
// vtable stores and merges the member initialisations differently. Every member is initialised to
// the same value as in the original.
ScreenBaseEx::ScreenBaseEx() : mMessageTransceiver(this), mMsgTransceiver(*this) {
    mControlArray.setBuffer(10, mControlArrayBuffer);
    _2f8 = 0;
    mAnimFlags = 0;
    mFlags = 0xfe7f;
}

// NON_MATCHING: same secondary-vtable offset difference as the constructor, and the intrusive list
// removal is emitted as a merged load/store pair. The destruction order and effects are the same.
ScreenBaseEx::~ScreenBaseEx() {
    for (auto* node = mControlList.mRoot.mNext; node != &mControlList.mRoot;) {
        auto* next = node->mNext;
        node->mPrev->mNext = next;
        next->mPrev = node->mPrev;
        node->mNext = node;
        node->mPrev = node;

        // Destroy the control that owns this list node through its deleting destructor.
        auto* control =
            reinterpret_cast<Control*>(reinterpret_cast<u8*>(node) - Control::getListNodeOffset());
        delete control;

        node = next;
    }

    mControls.freeBuffer();

    if (mValues) {
        delete[] mValues;
        mValues = nullptr;
        mNumValues = 0;
    }
}

int ScreenBaseEx::handleMessage(const Message& message) {
    return 0;
}

void ScreenBaseEx::handleAck(const MessageAck& ack) {}

}  // namespace ksys::ui
