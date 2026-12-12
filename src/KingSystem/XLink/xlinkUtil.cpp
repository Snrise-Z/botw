#include "KingSystem/XLink/xlinkUtil.h"

#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Effect/eftInfoData.h"
#include "KingSystem/Sound/sndInfoData.h"

namespace ksys::xlink {

bool isNotDummy(const sead::SafeString& name) {
    return name != "Dummy";
}

bool getElinkAndSlinkUsersByActorName(sead::BufferedSafeString* elink_user,
                                      sead::SafeString* slink_user,
                                      const sead::SafeString& actor_name,
                                      const sead::SafeString& xlink_setting_name) {
    if (!xlink_setting_name.isEmpty() && xlink_setting_name.startsWith("xlink:")) {
        const sead::SafeString settings = xlink_setting_name.getPart(6);
        const s32 comma = settings.findIndex(",");
        if (comma >= 0) {
            if (comma != 0)
                elink_user->copy(settings, comma);
            *slink_user = settings.getPart(comma + 1);
        }
    }

    if (elink_user->isEmpty() || slink_user->isEmpty()) {
        const char* effect_user_name;
        const char* sound_user_name;
        act::InfoData::instance()->getSLinkAndELinkUsers(actor_name.cstr(), &effect_user_name,
                                                         &sound_user_name);

        if (elink_user->isEmpty())
            elink_user->copy(eft::InfoData::instance()->getEffectSettingUserName(effect_user_name));

        if (slink_user->isEmpty())
            *slink_user = snd::InfoData::instance()->getSoundSettingUserName(sound_user_name);
    }

    return isNotDummy(*elink_user) || isNotDummy(*slink_user);
}

}  // namespace ksys::xlink
