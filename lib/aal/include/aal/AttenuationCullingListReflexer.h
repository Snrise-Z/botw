#pragma once

#include "aal/AttenuationComponentListReflexer.h"

namespace aal {

class AttenuationCulling;

/// Debug reflexer for the manager's list of attenuation culling components.
class AttenuationCullingListReflexer : public AttenuationComponentListReflexer<AttenuationCulling> {
public:
    void debugCreate_(const sead::SafeStringBase<char>& name) override;
    void debugDestroy_(const sead::SafeStringBase<char>& name) override;
};

}  // namespace aal
