#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>

#include "KingSystem/Utils/Types.h"

#include "aal/Group.h"

namespace aal {

/// A group that only contains other groups and propagates group operations such as stopping or
/// pausing to its whole subtree. It does not own sound sources itself.
class GroupFolder : public Group {
    SEAD_RTTI_OVERRIDE(GroupFolder, Group)

public:
    GroupFolder();

    void stopAllSound(f32 fade_time) override;
    void pauseAllSound(bool paused, f32 fade_time) override;
    void pauseAllSound(sead::BitFlag<u8> flags, bool paused, f32 fade_time) override;
    void allowEmit(bool enabled) override;
    void allowEmit(sead::BitFlag<u8> flags, bool enabled) override;
    void silence(bool silenced, f32 fade_time) override;
    bool isSoundGroup() const override { return false; }
    bool isGroupFolder() const override { return true; }
    s32 getStartWaitSoundNum() const override;
    bool pushFrontChild_(Group* group) override;
    bool pushBackChild_(Group* group) override;
    bool insertBeforeChild_(Group* group, Group* pivot) override;
    bool insertAfterChild_(Group* group, Group* pivot) override;
    void removeChild_(Group* group) override;
};
KSYS_CHECK_SIZE_NX150(GroupFolder, 0x178);

}  // namespace aal
