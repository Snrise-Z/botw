#include "KingSystem/Map/mapDebug.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementMapMgr.h"
#include "KingSystem/Map/mapProperties.h"

namespace ksys::map {

// The game mutates the string in place even though the parameter is a const reference; callers
// always pass a mutable fixed safe string, so the const is cast away here.
//
// NON_MATCHING: the operations and their order are identical, but the compiler lays out the
// inlined SafeString character scans and the hash-length fallbacks differently and assigns
// several temporaries to different registers than the original, so the instruction order and
// register choices differ.
void makeProjectMapMuuntPath(const sead::SafeString& path, Object* object) {
    auto& out = const_cast<sead::BufferedSafeStringBase<char>&>(
        static_cast<const sead::BufferedSafeStringBase<char>&>(path));

    out.copy("Map/Project/");

    auto* map_props = sPlacementMapMgr->getMapProperties();
    {
        sead::FixedSafeString<32> map_type;
        map_props->getMapType(map_type);
        out.append(map_type);
    }

    out.append("/");
    out.append("Data/");

    const sead::SafeString hash = object->getHashIdStringDebug_0();
    const s32 slash = hash.findIndex("/");

    s32 len = hash[0] == '_' ? slash : 3;
    if (len < 0)
        len = hash.calcLength();
    out.append(hash, len);

    out.append("/");

    s32 rest_len = slash;
    if (rest_len < 0)
        rest_len = hash.calcLength();
    out.append(hash, rest_len);

    out.append(".muunt");
}

bool printDebugMsg(Object* object, const sead::SafeString& msg, const char* config_name) {
    if (object == nullptr)
        return false;

    makeProjectMapMuuntPath(sead::FixedSafeString<0x200>(), object);
    return true;
}

bool printDebugMsg(ksys::act::Actor* actor, const sead::SafeString& msg, const char* config_name) {
    Object* o = actor->getMapObject();
    if (o == nullptr)
        return false;

    makeProjectMapMuuntPath(sead::FixedSafeString<0x200>(), o);
    return true;
}

}  // namespace ksys::map
