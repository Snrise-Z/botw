#pragma once

#include <heap/seadDisposer.h>

namespace ksys {

// TODO: incomplete. Only the singleton disposer destructor is implemented so far.
class MovieDecoderMgrMaybe {
    SEAD_SINGLETON_DISPOSER(MovieDecoderMgrMaybe)
};

}  // namespace ksys
