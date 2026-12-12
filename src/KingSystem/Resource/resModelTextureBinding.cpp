#include "KingSystem/Resource/resModelTextureBinding.h"

namespace ksys::res {

ModelTextureBinding::ModelTextureBinding() = default;

ModelTextureBinding::~ModelTextureBinding() {
    finalize();
}

}  // namespace ksys::res
