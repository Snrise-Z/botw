#include "KingSystem/Resource/resResource.h"

namespace ksys::res {

// These three helpers are declared in resSystem.h but defined here on purpose: in the original
// they sit in the same translation unit as Resource (their addresses are interleaved with the
// Resource methods), and the backing pointer needs external linkage to reproduce the original's
// GOT-based access.
/// While a resource is being loaded, ResourceUnit remembers the pointer that the resource manager
/// reads to determine the allocation size. It is null when no load is in flight.
void* sResLoadArgAllocSize = nullptr;

void* getResLoadArgAllocSize() {
    return sResLoadArgAllocSize;
}

void setResLoadArgAllocSize(void* load_arg) {
    sResLoadArgAllocSize = load_arg;
}

void clearResLoadArgAllocSize() {
    sResLoadArgAllocSize = nullptr;
}

Resource::Resource() = default;

Resource::~Resource() = default;

Context* Resource::getContext() const {
    return mContext;
}

void Resource::setContext(Context* context) {
    mContext = context;
}

void Resource::onDestroy() {
    onDestroy_();
}

bool Resource::parse(Context*, sead::Heap* heap) {
    return parse_(mRawData, mRawSize, heap);
}

bool Resource::finalize() {
    finalize_();
    return true;
}

bool Resource::finishParsing(Context*) {
    const bool ret = finishParsing_();
    mContext = nullptr;
    return ret;
}

bool Resource::release() {
    return release_();
}

}  // namespace ksys::res
