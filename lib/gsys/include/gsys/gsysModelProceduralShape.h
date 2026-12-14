#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// A model unit whose shape is generated procedurally.
/// TODO: only the argument types needed by the decompiled callers are modelled so far.
class ModelProceduralShape {
public:
    struct Arg;
    struct ResetArg;
};

}  // namespace gsys
