#pragma once

namespace uking {

/// The first base of the original ReplayableController. It has no data members and only a virtual
/// destructor; the real class it corresponds to has not been identified yet, so it is modelled
/// here under a descriptive name to reproduce the object layout (it precedes GameController, which
/// is therefore placed at offset 0x08).
class ReplayableControllerBase {
public:
    virtual ~ReplayableControllerBase() = default;
};

}  // namespace uking
