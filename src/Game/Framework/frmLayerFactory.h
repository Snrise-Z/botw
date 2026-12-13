#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}  // namespace sead

namespace uking::frm {

/// Creates the rendering layers used by the game. Only the interface is modelled here.
class LayerFactory {
public:
    static void makeLayer3D(void* manager, s32 layer_id, const sead::SafeString& name, bool flag,
                            sead::Heap* heap);

    // Second set of 3D layers (Used for the UI layers).
    static void makeLayer3DForUI(void* manager, s32 layer_id, const sead::SafeString& name,
                                 bool flag, sead::Heap* heap);

    static void makeLayer2D(void* manager, s32 layer_id, const sead::SafeString& name, bool flag,
                            sead::Heap* heap);

    // Second set of 2D layers (used for the debug layers).
    static void makeLayer2DForDebug(void* manager, s32 layer_id, const sead::SafeString& name,
                                    bool flag, sead::Heap* heap);
};

}  // namespace uking::frm
