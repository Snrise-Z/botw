#include "KingSystem/Sound/sndResourceManager.h"

#include "KingSystem/Sound/sndResourceList.h"

namespace ksys::snd {

void ResourceManager::releaseResource(ResourceList* list) {
    delete list;
}

}  // namespace ksys::snd
