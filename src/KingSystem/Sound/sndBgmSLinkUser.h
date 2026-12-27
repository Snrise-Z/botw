#pragma once

#include <aal/TimedFader.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2IEventCallbackSLink.h>
#include "KingSystem/Sound/sndBgmMgr.h"
#include "KingSystem/Sound/sndResourceList.h"
#include "KingSystem/Utils/Types.h"

namespace xlink2 {
class Locator;
class PropertyDefinition;
}  // namespace xlink2

namespace ksys::snd {

/// Owns an SLink user and tracks its playing instances. The player control methods follow the
/// six sound callbacks, whose order in xlink2 differs from this version of the game.
class BgmSLinkUser : public xlink2::IEventCallbackSLink {
    SEAD_RTTI_BASE(BgmSLinkUser)

public:
    enum class LoadMode {
        Async,
        Sync,
        Deferred,
        NoLoad,
    };

    explicit BgmSLinkUser(LoadMode mode);
    virtual ~BgmSLinkUser();

    virtual void init(sead::Heap* heap, const sead::SafeString& name,
                      const sead::PtrArray<xlink2::PropertyDefinition>* properties);
    virtual void calc();
    virtual f32 getVolume() const;
    virtual const sead::SafeString& getName() const;

    void loadDeferred(sead::Heap* heap);
    /// Failed loads are complete, but only ready lists can be used as asset readers.
    bool pollLoad();
    void fadeIn(f32 fade_sec);
    void stopInstances(f32 fade_sec);

protected:
    s32 getNumInstances() const { return mInstances.size(); }
    f32 getFadedVolume() const { return mBaseVolume * mVolumeScale * mVolumeFader.getValue(); }
    BgmMgr::BgmInstance* play(const sead::SafeString& name);

private:
    BgmMgr::BgmInstance* play(const xlink2::Locator& locator);

    sead::FixedSafeString<64> mName;
    xlink2::UserInstanceSLink* mUserInstance;
    ResourceList mResources;
    sead::OffsetList<BgmMgr::BgmInstance> mInstances;
    f32 mBaseVolume;
    f32 mVolumeScale;
    aal::TimedFader mVolumeFader;
    LoadMode mLoadMode;
    /// Weather filter and indoor ducking settings from the music definition.
    sead::BitFlag8 mDefinitionFlags;
    sead::ListNode mUserNode;
};
KSYS_CHECK_SIZE_NX150(BgmSLinkUser, 0xe8);

}  // namespace ksys::snd
