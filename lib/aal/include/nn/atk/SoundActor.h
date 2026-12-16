/**
 * @file SoundActor.h
 * @brief Base class of the objects that play sounds through the sound system.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn {
namespace atk {

/// Inherits SoundStartable, size: 0x7C
class SoundActor {
public:
    virtual ~SoundActor();

    u8 data[0x7C - 0x4];
};

}  // namespace atk
}  // namespace nn
