#pragma once

#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

namespace aal {

/// Base class for the debug reflexers that expose the manager's component lists.
template <typename T>
class AttenuationComponentListReflexer : public sead::hostio::Node {
public:
    virtual ~AttenuationComponentListReflexer();

    virtual void debugCreate_(const sead::SafeStringBase<char>& name) {}
    virtual void debugDestroy_(const sead::SafeStringBase<char>& name) {}

    sead::OffsetList<T>* mList;             // 0x08
    sead::HeapSafeStringBase<char>* mName;  // 0x10
};

template <typename T>
AttenuationComponentListReflexer<T>::~AttenuationComponentListReflexer() {
    if (mName) {
        delete mName;
        mName = nullptr;
    }
}

}  // namespace aal
