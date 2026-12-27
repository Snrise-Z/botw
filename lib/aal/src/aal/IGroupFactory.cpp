#include "aal/IGroupFactory.h"

#include <basis/seadNew.h>

#include "aal/GroupFolder.h"
#include "aal/SoundGroup.h"

namespace aal {

IGroupFactory::~IGroupFactory() = default;

SoundGroup* GroupFactory::createSoundGroup(const sead::SafeString&, sead::Heap* heap) {
    return new (heap, 8) SoundGroup;
}

GroupFolder* GroupFactory::createGroupFolder(const sead::SafeString&, sead::Heap* heap) {
    return new (heap, 8) GroupFolder;
}

void GroupFactory::destroyGroup(Group* group) {
    delete group;
}

}  // namespace aal
