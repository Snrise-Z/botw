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

// NON_MATCHING: the original frees the buffer through the parameter buffer's virtual buffer
// accessor; going through the base reference reproduces that call, but lib/agl's freeBuffer then
// re-checks the flag, adding one extra store/branch.
LightProbeMgr::SHDataBuffer::~SHDataBuffer() {
    mUsedDataNum = 0;

    agl::utl::ParameterBase& buffer = mDataBuffer;
    if (buffer.isBinaryInternalBuffer())
        mDataBuffer.freeBuffer();
}

// NON_MATCHING: see SHDataBuffer::~SHDataBuffer.
LightProbeMgr::SHIndexBuffer::~SHIndexBuffer() {
    mType = 0;
    mUsedIndexNum = 0;
    mMaxIndexNum = 0;

    agl::utl::ParameterBase& buffer = mIndexBuffer;
    if (buffer.isBinaryInternalBuffer())
        mIndexBuffer.freeBuffer();
}

}  // namespace gsys
