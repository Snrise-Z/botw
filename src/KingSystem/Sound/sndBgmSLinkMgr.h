#pragma once

namespace ksys::snd {

/// Registers the BGM SLink user callbacks that drive spot BGM playback.
/// NOTE: the class name is inferred; it is not named in uking_functions.csv.
class BgmSLinkMgr {
public:
    virtual ~BgmSLinkMgr();
};

}  // namespace ksys::snd
