#pragma once

#include "KingSystem/Graphics/gsysLayer.h"

namespace gsys {

class ModelScene;

/// A 3D rendering layer.
class Layer3D : public Layer {
public:
    Layer3D();
    virtual ~Layer3D();

    void setModelScene(ModelScene* scene);
};

}  // namespace gsys
