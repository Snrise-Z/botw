#pragma once

namespace nn {
namespace atk {
namespace detail {

/// Miscellaneous helpers used by the audio library.
class Util {
public:
    /// Lazily created process-wide instance of an audio library object.
    template <typename T>
    class Singleton {
    public:
        static T* GetInstance();
    };

    /// Buffers the warnings the audio library raises and prints them once per frame.
    class WarningLogger {
    public:
        /// Appends a warning to the current buffer.
        void Log(int, int, int);

        /// Exchanges the current buffer with the one Print() reads.
        void SwapBuffer();

        /// Reports the warnings in the buffer that SwapBuffer() switched out.
        void Print();
    };
};

}  // namespace detail
}  // namespace atk
}  // namespace nn
