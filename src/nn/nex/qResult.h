#pragma once

namespace nn::nex {

class qResult {
public:
    qResult();
    qResult(const qResult& other) = default;
    qResult(const int& returnCode);
    qResult& operator=(const qResult& other);

    bool IsError() const;
    bool IsSuccess() const { return mReturnCode >= 0; }

private:
    int mReturnCode;  // 0x00
    int _4;           // 0x04
    void* _8;         // 0x08
    int _10;          // 0x10
    int _14;          // 0x14
};

}  // namespace nn::nex
