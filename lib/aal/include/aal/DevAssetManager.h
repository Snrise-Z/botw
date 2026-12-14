#pragma once

#include <basis/seadTypes.h>
#include <container/seadRingBuffer.h>
#include <hostio/seadHostIONode.h>

#include <aal/LoopAssetListReader.h>

namespace aal {

/// Holds the loop asset lists registered by the development asset server.
class DevAssetManager : public sead::hostio::Node {
public:
    virtual ~DevAssetManager();

    void calc();

    /// Loop asset lists in registration order.
    sead::RingBuffer<LoopAssetListReader>& getLoopAssetListReaders() { return mList; }

private:
    // Members that no decompiled function reads yet.
    u8 _08[0xc0];                                 // 0x08
    sead::RingBuffer<LoopAssetListReader> mList;  // 0xc8
};

}  // namespace aal
