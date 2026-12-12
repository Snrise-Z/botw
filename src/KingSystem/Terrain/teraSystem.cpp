#include "KingSystem/Terrain/teraSystem.h"

#include <algorithm>
#include <time/seadTickSpan.h>
#include "KingSystem/Terrain/tera.h"

namespace ksys::tera {

sead::ExpHeap* Core::makeHeap(u32 size, const sead::SafeString& name, sead::Heap* parent,
                              sead::Heap::HeapDirection direction) {
    const u32 allocatable = parent->getMaxAllocatableSize(8);
    return sead::ExpHeap::create(std::min(size, allocatable), name, parent, 8, direction, false);
}

void Core::releaseAllNodeGroups() {
    for (Scene& scene : mScenes)
        scene.releaseAllNodeGroups();
}

// Kept out of line because Core::releaseAllNodeGroups calls it as a separate function.
[[gnu::noinline]] void Scene::releaseAllNodeGroups() {
    for (s32 i = 0; i < mNodeGroups.size(); ++i)
        mNodeGroups[i].mData->release(this, 0xff0000);
}

// NON_MATCHING: register allocation and branch layout differ, and the message lifetime is
// computed with an integer multiply instead of a float multiply (same value). Only codegen
// differs.
void Water::setUpAttributeTable(sead::Heap* heap, const AttributeMap* mainMap,
                                const AttributeMap* subMap) {
    const s32 count = mAttributeUserData->GetCount();
    if (count > 0)
        mAttributeTable.tryAllocBuffer(count, heap);

    for (s32 i = 0; i < mAttributeUserData->GetCount(); ++i) {
        const sead::SafeString attribute = mAttributeUserData->GetString(i);
        const sead::SafeString attributeSub = mAttributeSubUserData->GetString(i);

        auto* mainNode = mainMap->find(attribute);
        auto* subNode = subMap->find(attributeSub);

        if (!mainNode || !subNode) {
            if (Tera* tera = System::instance()->getTera()) {
                auto buffer = tera->getDebugMessage().log(
                    "[tera::Water::setUpAttributeTable] "
                    "マテリアルの対応アトリビュートが見つかりません -> No : %d | ファイル : %s | "
                    "アトリビュート(Main) : %s | アトリビュート(Sub) : %s",
                    i, mFileUserData->GetString(i), attribute.cstr(), attributeSub.cstr());
                if (buffer.buffer)
                    *reinterpret_cast<s64*>(buffer.buffer + 0x38) =
                        sead::TickSpan::makeFromSeconds(10).toS64();
            }
        }

        mAttributeTable[i].main = mainNode ? mainNode->value() : -1;
        mAttributeTable[i].sub = subNode ? subNode->value() : -1;
    }
}

}  // namespace ksys::tera
