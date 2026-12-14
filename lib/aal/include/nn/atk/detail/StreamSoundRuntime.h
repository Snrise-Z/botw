/**
 * @file StreamSoundRuntime.h
 * @brief Stream sound runtime information.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

class SoundArchive;

namespace detail {

class StreamSoundRuntime {
public:
    StreamSoundRuntime();
    ~StreamSoundRuntime();

    static u64 GetRequiredStreamCacheSize(const SoundArchive* archive, u64 size);

    u8 _0[0xB0];
};

}  // namespace detail
}  // namespace atk
}  // namespace nn
