#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class Arbiter;
class AssetInfo;
class IAssetInfoReadable;

/// A sound emitter. Only the members and methods used by decompiled code are modelled.
class Emitter : public sead::hostio::Node {
public:
    Emitter();
    virtual ~Emitter();

    static s32 getRequiredMemSize();

    static bool searchAssetInfo(AssetInfo* info, IAssetInfoReadable* reader,
                                const sead::SafeStringBase<char>& name, bool flag);

    bool initialize(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    void finalize();
    void calc();

    void setDebugSolo(bool enabled);
    void setDebugMute(bool enabled);

private:
    friend class Arbiter;

    bool mInitialized;  // 0x08
    u8 _09[0x140 - 0x09];
    sead::SafeStringBase<char>* mName;  // 0x140
};

}  // namespace aal
