#include "gsys/gsysLightProbeMgr.h"

namespace gsys {

// NON_MATCHING: the original stores the base Parameter vtable before the ParameterBuffer vtable
// and zeroes the buffer pointer and size with separate stores; value-initializing the buffer folds
// those stores together (lib/agl's ParameterBuffer constructor does not zero those fields).
LightProbeMgr::SHDataBuffer::SHDataBuffer()
    : mType(0, "type", this), mMaxShDataNum(0, "max_sh_data_num", this),
      mUsedDataNum(0, "used_data_num", this), mPerProbeFloatNum(27, "per_probe_float_num", this),
      mDataBuffer() {
    mDataBuffer.init(nullptr, "data_buffer", this);
}

// NON_MATCHING: see SHDataBuffer::SHDataBuffer.
LightProbeMgr::SHIndexBuffer::SHIndexBuffer()
    : mType(0, "type", this), mUsedIndexNum(0, "used_index_num", this),
      mMaxIndexNum(0, "max_index_num", this), mIndexBuffer() {
    mIndexBuffer.init(nullptr, "index_buffer", this);
}

// NON_MATCHING: lib/agl's ParameterBuffer::freeBuffer reads mBufferAllocated directly, while the
// original frees the buffer through the virtual buffer accessor, changing the instruction sequence.
LightProbeMgr::SHDataBuffer::~SHDataBuffer() {}

// NON_MATCHING: see SHDataBuffer::~SHDataBuffer.
LightProbeMgr::SHIndexBuffer::~SHIndexBuffer() {}

}  // namespace gsys
