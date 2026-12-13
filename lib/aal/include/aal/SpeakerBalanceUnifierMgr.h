#pragma once

namespace aal {

/// Owns the speaker balance unifiers used by both the final mix and spatial sources.
class SpeakerBalanceUnifierMgr {
public:
    /// Recomputes the speaker balance from the currently selected interiors.
    void setupInteriorSize();
    void calc();
};

}  // namespace aal
