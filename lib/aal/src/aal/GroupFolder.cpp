#include "aal/GroupFolder.h"

#include "aal/GroupMgr.h"

namespace aal {

GroupFolder::GroupFolder() {}

void GroupFolder::stopAllSound(f32 fade_time) {
    for (auto* node = child(); node; node = node->next())
        node->value()->stopAllSound(fade_time);
}

void GroupFolder::pauseAllSound(bool paused, f32 fade_time) {
    for (auto* node = child(); node; node = node->next())
        node->value()->pauseAllSound(paused, fade_time);
}

void GroupFolder::pauseAllSound(sead::BitFlag<u8> flags, bool paused, f32 fade_time) {
    for (auto* node = child(); node; node = node->next())
        node->value()->pauseAllSound(flags, paused, fade_time);
}

void GroupFolder::allowEmit(bool enabled) {
    for (auto* node = child(); node; node = node->next())
        node->value()->allowEmit(enabled);
}

void GroupFolder::allowEmit(sead::BitFlag<u8> flags, bool enabled) {
    for (auto* node = child(); node; node = node->next())
        node->value()->allowEmit(flags, enabled);
}

void GroupFolder::silence(bool silenced, f32 fade_time) {
    for (auto* node = child(); node; node = node->next())
        node->value()->silence(silenced, fade_time);
}

s32 GroupFolder::getStartWaitSoundNum() const {
    s32 count = 0;
    for (auto* node = child(); node; node = node->next())
        count += node->value()->getStartWaitSoundNum();
    return count;
}

bool GroupFolder::pushFrontChild_(Group* group) {
    if (!group)
        return false;

    if (!child()) {
        pushBackChild_(group);
        return true;
    }

    Group* first = child()->value();
    if (!first || first == group)
        return false;

    if (first->getObjName() == GroupMgr::getDummyGroupName())
        first->insertAfterSelf(group);
    else
        pushFrontChild(group);

    return true;
}

bool GroupFolder::pushBackChild_(Group* group) {
    if (!group)
        return false;

    pushBackChild(group);
    return true;
}

bool GroupFolder::insertBeforeChild_(Group* group, Group* pivot) {
    if (!group || !pivot)
        return false;

    if (pivot->getObjName() == GroupMgr::getDummyGroupName())
        pivot->insertAfterSelf(group);
    else
        pivot->insertBeforeSelf(group);

    return true;
}

bool GroupFolder::insertAfterChild_(Group* group, Group* pivot) {
    if (!group || !pivot)
        return false;

    pivot->insertAfterSelf(group);
    return true;
}

void GroupFolder::removeChild_(Group* group) {
    if (!group)
        return;

    for (auto* node = group->child(); node;) {
        auto* next = node->next();
        pushBackChild(node);
        node = next;
    }

    group->detachAll();
}

}  // namespace aal
