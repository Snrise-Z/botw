#pragma once

namespace uking {

/// A stage lifecycle hook that TitleStage and ViewerStage derive from in addition to Stage.
/// Only its destructor and its no-op init hook are observed so far.
class StageBase {
public:
    virtual ~StageBase() = default;
    virtual void onInit() {}
};

}  // namespace uking
