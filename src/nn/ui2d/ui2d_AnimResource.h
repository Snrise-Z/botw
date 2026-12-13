#pragma once

#include <basis/seadTypes.h>

// Declaration for the (not yet decompiled) nn::ui2d animation resource type used by eui::Animator.

namespace nn::ui2d {

class Group;
class GroupContainer;

/// A group entry in an animation resource. The name is stored inline at the start of the entry.
struct AnimGroupEntry {
    char mName[0x24];
};

class AnimResource {
public:
    void Set(const void* data);
    const char* GetTagName() const;
    u16 GetGroupCount() const;
    const AnimGroupEntry* GetGroupArray() const;
};

class GroupContainer {
public:
    Group* FindGroupByName(const char* name);
};

}  // namespace nn::ui2d
