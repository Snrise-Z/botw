#pragma once

namespace ksys::snd {

/// Owns the per-type music information objects loaded from the music list.
/// NOTE: the class name is inferred; it is not named in uking_functions.csv.
class MusicInfoMgr {
public:
    virtual ~MusicInfoMgr();
};

}  // namespace ksys::snd
