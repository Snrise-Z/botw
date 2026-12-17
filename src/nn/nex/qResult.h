#pragma once

namespace nn::nex {

/// Result of an operation of the NEX online core.
class qResult {
public:
    /// Pointer to the marker function that a successful result reports.
    using BoolType = void (qResult::*)() const;

    qResult();
    qResult(const qResult& other) = default;
    qResult(const int& returnCode);
    qResult& operator=(const qResult& other);

    bool IsError() const;

    /// Returns the address of the success marker when the result is a success and a null pointer
    /// when it is an error, so that the result can be used directly as a condition.
    BoolType IsSuccess() const { return mReturnCode >= 0 ? &qResult::successValue : nullptr; }

    /// Marker function; its address reports a successful result.
    void successValue() const {}

private:
    int mReturnCode;          // 0x00
    const char* mSourceFile;  // 0x08
    int mSourceLine;          // 0x10
};

}  // namespace nn::nex
