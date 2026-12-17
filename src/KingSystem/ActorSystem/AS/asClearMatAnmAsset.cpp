#include "KingSystem/ActorSystem/AS/asClearMatAnmAsset.h"

namespace ksys::as {

ClearMatAnmAsset::ClearMatAnmAsset(const InitArg& arg, s32 index, res::ASResource* resource)
    : Asset(arg, index, resource) {}

bool ClearMatAnmAsset::update(const InitArg& arg, res::ASResource* resource, f32 value) {
    return false;
}

}  // namespace ksys::as
