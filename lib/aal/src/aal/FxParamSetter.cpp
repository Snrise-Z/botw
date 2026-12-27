#include "aal/FxParamSetter.h"

#include <heap/seadExpHeap.h>

#include "aal/FxInitializeArg.h"
#include "aal/XmlUtil.h"

namespace aal {

void FxInitializeArg::save() {}

FxParamSetter::FxParamSetter() = default;

void FxParamSetter::resetModifiedFlag() {
    mModifiedFlags.makeAllZero();
}

void FxParamSetter::reset() {
    resetModifiedFlag();
    resetImpl_();
}

bool FxParamSetter::isOnModifiedFlagBit(s32 bit) const {
    return mModifiedFlags.isOnBit(bit);
}

void FxParamSetter::setModifiedFlagBit_(s32 bit) {
    mModifiedFlags.setBit(bit);
}

void FxParamSetter::setupByResource(void* data, u32 size, sead::Heap* heap) {
    sead::Heap* temp_heap = sead::ExpHeap::create(0, "fx_param_setter", heap, 8,
                                                  sead::Heap::cHeapDirection_Forward, false);
    sead::XmlDocument* doc = XmlUtil::createTextDocument(data, size, temp_heap);
    // The original only destroys the temporary heap on a successful parse.
    if (doc) {
        setupByXmlDocument(doc);
        temp_heap->destroy();
    }
}

void FxParamSetter::resetImpl_() {}

void FxParamSetter::setupByXmlDocument(sead::XmlDocument*) {}

void FxParamSetter::save() {}

void FxParamSetter::load() {}

}  // namespace aal
