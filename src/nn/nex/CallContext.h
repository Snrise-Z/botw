#pragma once

#include <cstdint>

#include <nn/nex/RootObject.h>
#include <nn/nex/qResult.h>

namespace nn::nex {

class CallContext : public RootObject {
public:
    ~CallContext() override;

    void Reset();
    void Cancel();

    qResult GetResult() const { return mResult; }

    std::uint8_t _08[0x0c];
    std::int32_t mState;  // 0x14
    std::uint8_t _18[0x40];
    qResult mResult;  // 0x58
    std::uint8_t _70[0x50];
};

}  // namespace nn::nex
