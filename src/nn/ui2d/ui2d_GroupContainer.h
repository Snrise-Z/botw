#pragma once

#include <basis/seadTypes.h>

// Declaration for the (not yet decompiled) nn::ui2d group container type used by eui::Animator.

namespace nn::ui2d {

class Group;

class GroupContainer {
public:
    Group* FindGroupByName(const char* name);
};

}  // namespace nn::ui2d
