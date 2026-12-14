#include <gsys/gsysModelShaderProgram.h>

namespace gsys {

ModelShaderProgram::ModelShaderProgram() : mResShaderProgram(nullptr), mShaderProgram(nullptr) {}

ModelShaderProgram::~ModelShaderProgram() = default;

void ModelShaderProgram::clear() {
    mResShaderProgram = nullptr;
    mShaderProgram = nullptr;
}

void ModelShaderProgram::set(const nn::g3d::ResShaderProgram* res,
                             G3dResShaderProgramEx* shader_program) {
    mResShaderProgram = res;
    mShaderProgram = shader_program;
}

void ModelShaderProgram::copyTo(ModelShaderProgram* other) const {
    other->mResShaderProgram = mResShaderProgram;
    other->mShaderProgram = mShaderProgram;
}

}  // namespace gsys
