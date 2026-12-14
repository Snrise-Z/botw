#pragma once

namespace ksys::evt {

/// Base class for the object that tracks the state of a demo movie.
///
/// Only the parts that the event factory and the event context need are modelled so far.
class MovieDemoStateBase {
public:
    virtual ~MovieDemoStateBase() = default;
};

}  // namespace ksys::evt
