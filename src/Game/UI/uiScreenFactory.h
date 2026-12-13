#pragma once

namespace uking::ui {

/// Factory for UI screens. Only the part used by the root task (construction) is modelled so far.
class ScreenFactory {
public:
    ScreenFactory() = default;
    virtual ~ScreenFactory();
};

}  // namespace uking::ui
