#pragma once

#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

class Group;
class GroupFolder;
class SoundGroup;

/// Interface for the factory that creates the sound groups of the group manager.
class IGroupFactory {
public:
    virtual ~IGroupFactory();

    virtual SoundGroup* createSoundGroup(const sead::SafeStringBase<char>& name,
                                         sead::Heap* heap) = 0;
    virtual GroupFolder* createGroupFolder(const sead::SafeStringBase<char>& name,
                                           sead::Heap* heap) = 0;
    virtual void destroyGroup(Group* group) = 0;
};

/// Default factory used when the caller does not supply a custom group implementation.
class GroupFactory : public IGroupFactory {
public:
    SoundGroup* createSoundGroup(const sead::SafeString& name, sead::Heap* heap) override;
    GroupFolder* createGroupFolder(const sead::SafeString& name, sead::Heap* heap) override;
    void destroyGroup(Group* group) override;
};

}  // namespace aal
