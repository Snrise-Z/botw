/**
 * @file SoundMemoryAllocatable.h
 * @brief Memory allocator interface used by the sound archive loader.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

/// Abstract memory source used when loading sound archive data.
class SoundMemoryAllocatable {
public:
    virtual ~SoundMemoryAllocatable() = default;
};

}  // namespace atk
}  // namespace nn
