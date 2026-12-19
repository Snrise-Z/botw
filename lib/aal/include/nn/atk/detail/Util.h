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

    /// Debug logger that buffers warnings and prints them once per frame.
    class WarningLogger {
    public:
        void Log(int, int, int);
        void SwapBuffer();
        void Print();
    };
};

}  // namespace detail
}  // namespace atk
}  // namespace nn
