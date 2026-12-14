#include "Game/Actor/Damage/actDamageReactionTable.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadResource.h>
#include <utility/aglParameter.h>
#include <utility/aglResParameter.h>
#include "KingSystem/Resource/resLoadRequest.h"

namespace uking::act {

namespace {

// Attack materials, indexed by the byte they use in Reaction::mReactions.
const char* const cMaterialNames[] = {"Edge", "Blunt", "Arrow"};

// Reaction parameters to look up; the parameter's own index in the material object selects the
// bit in Reaction::mReactions.
const char* const cReactionNames[] = {"Damage",      "Effect",      "Vibrate",
                                      "SoundEffect", "EquipDamage", "InvincibleDodge"};

}  // namespace

DamageReactionTable::DamageReactionTable() = default;

bool DamageReactionTable::load(sead::Heap* heap) {
    ksys::res::Handle handle;
    ksys::res::LoadRequest request;
    request.mRequester = "DamageInfoMgr";
    request.mIsOnDemandLoad = false;

    sead::FixedSafeString<128> path;
    path.format("DamageParam/DamageReactionTable.bxml");
    auto* resource = sead::DynamicCast<sead::DirectResource>(handle.load(path, &request));
    if (!resource)
        return false;

    const agl::utl::ResParameterArchive archive(resource->getRawData());
    const auto root = archive.getRootList();
    if (root.getResParameterListNum() == 0)
        return true;

    mBuffer.tryAllocBuffer(root.getResParameterListNum(), heap);

    for (auto it = root.listBegin(); it != root.listEnd(); ++it) {
        const auto list = *it;
        const s32 i = it.getIndex();
        mBuffer[i].mNameHash = list.getParameterListNameHash();

        for (s32 j = 0; j < 3; ++j) {
            const auto obj = agl::utl::getResParameterObj(list, cMaterialNames[j]);
            for (s32 k = 0; k < 6; ++k) {
                const s32 idx =
                    obj.searchIndex(agl::utl::ParameterBase::calcHash(cReactionNames[k]));
                if (idx < 0)
                    continue;

                const u32 value = *obj.getParameterData<u32>(idx);
                u8& flags = mBuffer[i].mReactions[j];
                if (value != 0)
                    flags |= 1u << idx;
                else
                    flags &= ~(1u << idx);
            }
        }
    }

    return true;
}

void DamageReactionTable::freeBuffer() {
    mBuffer.freeBuffer();
}

}  // namespace uking::act
