#pragma once

#include "aal/AttenuationComponentListReflexer.h"

namespace aal {

class Attenuator;

/// Debug reflexer for the manager's list of attenuators.
class AttenuatorListReflexer : public AttenuationComponentListReflexer<Attenuator> {
public:
    void debugCreate_(const sead::SafeStringBase<char>& name) override;
    void debugDestroy_(const sead::SafeStringBase<char>& name) override;
};

}  // namespace aal
