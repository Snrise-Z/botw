#pragma once

#include "aal/AttenuationComponentListReflexer.h"

namespace aal {

class Curve;

/// Debug reflexer for the manager's list of attenuation curves.
class AttenuationCurveListReflexer : public AttenuationComponentListReflexer<Curve> {
public:
    void debugDestroy_(const sead::SafeStringBase<char>& name) override;
};

}  // namespace aal
