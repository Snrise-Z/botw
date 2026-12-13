#pragma once

namespace eui {

/// Manager for the scalable (system) fonts. Declared here because the decompiled eui code calls it
/// but its implementation has not been decompiled yet.
class ScalableFontMgr {
public:
    void update();
};

}  // namespace eui
