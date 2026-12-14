#pragma once

namespace aal {

/// Aggregates the spatial results of sound sources that share a position. Only the methods
/// called from decompiled code are modelled.
class SoundSourceUnifier {
public:
    void calc();
};

}  // namespace aal
