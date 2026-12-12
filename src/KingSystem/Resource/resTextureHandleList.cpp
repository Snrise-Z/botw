#include "KingSystem/Resource/resTextureHandleList.h"

namespace ksys::res {

TextureHandleList::TextureHandleList(sead::Heap* heap) : mCriticalSection(heap) {}

TextureHandleList::~TextureHandleList() = default;

}  // namespace ksys::res
