#pragma once

#include "aal/AttenuationComponentListReflexer.h"

namespace aal {

class AttenuationDirectivity;

/// Debug reflexer for the manager's list of attenuation directivity components.
class AttenuationDirectivityListReflexer
    : public AttenuationComponentListReflexer<AttenuationDirectivity> {
public:
    void debugCreate_(const sead::SafeStringBase<char>& name) override;
    void debugDestroy_(const sead::SafeStringBase<char>& name) override;
};

}  // namespace aal
