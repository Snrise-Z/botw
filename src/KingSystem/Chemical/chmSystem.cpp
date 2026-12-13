#include "KingSystem/Chemical/chmSystem.h"

#include "KingSystem/Chemical/chmSystemConfig.h"

namespace ksys::chm {

System::~System() {
    mWorlds.freeBuffer();
    SystemConfig::deleteInstance();
}

System::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~System();
        sInstance = nullptr;
    }
}

SEAD_CREATE_SINGLETON_INSTANCE(System)

System* System::sInstance = nullptr;
System::SingletonDisposer_* System::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace ksys::chm
