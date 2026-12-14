#include "KingSystem/ActorSystem/AS/asClearMatAnmAsset.h"

namespace ksys::as {

ClearMatAnmAsset::ClearMatAnmAsset(const InitArg& arg, s32 index, res::ASResource* resource)
    : Asset(arg, index, resource) {}

bool ClearMatAnmAsset::m10(const InitArg& arg, res::ASResource* resource, f32 value) {
    return false;
}

}  // namespace ksys::as
