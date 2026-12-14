#pragma once

namespace aal {

class SoundSource;

/// A group of sound sources. Only the methods called from decompiled code are modelled.
class SoundGroup {
public:
    void addToPlayingSoundSources(SoundSource* source);
};

}  // namespace aal
