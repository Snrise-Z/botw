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

    void refresh() const {
        if (!mList)
            return;

        // Both list walks survive in the retail build, but the per-node HostIO calls do not.
        for (s32 pass = 0; pass < 2; ++pass) {
            for (const auto& component : *mList)
                static_cast<void>(component);
        }
    }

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
