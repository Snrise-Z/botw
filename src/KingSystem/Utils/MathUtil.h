#pragma once

#include <cmath>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace ksys::util {

/// Remap `value` from a [low, high] range to [new_low, new_high].
inline float remapRange(float value, float low, float high, float new_low, float new_high) {
    return new_low + (value - low) * (new_high - new_low) / (high - low);
}

/// Clamp `value` to [low, high] and then remap the value to the range [new_low, new_high].
inline float clampAndRemapRange(float value, float low, float high, float new_low, float new_high) {
    value = sead::Mathf::clamp(value, low, high);
    return remapRange(value, low, high, new_low, new_high);
}

// too specific for sead
inline float sqXZDistance(const sead::Vector3f& a, const sead::Vector3f& b) {
    return sead::Mathf::square(a.x - b.x) + sead::Mathf::square(a.z - b.z);
}

inline float dot(sead::Vector3f u, const sead::Matrix34f& mtx, int row) {
    return u.x * mtx(row, 0) + u.y * mtx(row, 1) + u.z * mtx(row, 2);
}

inline void lerp(sead::Vector3f* result, const sead::Vector3f& a, const sead::Vector3f& b,
                 float t) {
    result->x = a.x + (b.x - a.x) * t;
    result->y = a.y + (b.y - a.y) * t;
    result->z = a.z + (b.z - a.z) * t;
}

inline sead::Vector3f lerp(const sead::Vector3f& a, const sead::Vector3f& b, float t) {
    sead::Vector3f result;
    lerp(&result, a, b, t);
    return result;
}

/// Computes the axis and the magnitude of the angle of the rotation that turns `from` into `to`.
/// If the two vectors are parallel, `fallback_axis` is used as the rotation axis.
/// The body (0x71011eeb08) has not been decompiled yet; only its signature is known.
void calcRotationAxisAndAngle(sead::Vector3f* out_axis, f32* out_angle, const sead::Vector3f& from,
                              const sead::Vector3f& to, const sead::Vector3f& fallback_axis);

/// Writes the rotation axis scaled by the rotation angle in radians (0x71011ef10c).
void calcRotationVector(sead::Vector3f* out, const sead::Vector3f& from, const sead::Vector3f& to,
                        const sead::Vector3f& fallback_axis);

/// Rotates the unit vector @a dir towards the unit vector @a target by at most @a max_angle
/// radians and writes the result to @a out. Returns whether @a target was reached, i.e. whether
/// the rotation was not clamped. Parallel vectors are handled as in calcRotationAxisAndAngle with
/// the Y axis as the fallback axis.
/// The body (0x71011eecac) has not been decompiled yet; only its signature is known.
bool rotateDirTowards(sead::Vector3f* out, const sead::Vector3f& dir, const sead::Vector3f& target,
                      f32 max_angle);

/// Writes the point on the XZ circle of `radius` at `angle` (in radians) into `out`: the X
/// component is sin(angle) * radius and the Z component is cos(angle) * radius. The Y component is
/// left unchanged. The body (0x71011eee98) has not been decompiled yet; only its signature is
/// known.
void calcCirclePos(sead::Vector3f* out, f32 angle, f32 radius);

/// Rotates a vector in place about the X axis by @a angle radians.
void rotateVectorX(sead::Vector3f* vec, f32 angle);

/// Rotates a vector in place about the Y axis by @a angle radians.
void rotateVectorY(sead::Vector3f* vec, f32 angle);

/// Interpolates the vector @a from towards @a to by @a t, rotating the direction (slerp) while
/// interpolating the length linearly. Unlike a plain lerp, the length of the result never dips
/// below the length of the shorter vector. Returns whether the vector was interpolated.
/// The body (0x71011ee6fc) has not been decompiled yet; only its signature is known.
bool slerpVec3(sead::Vector3f* from, const sead::Vector3f* to, f32 t);

/// Wraps a rotation in radians by subtracting whole turns (0x71011ef0cc).
f32 normalizeAngleRad(f32 angle);

/// Returns the magnitude of the dot product of two directions.
f32 absDot(const sead::Vector3f& a, const sead::Vector3f& b);

/// Projects `v` onto the plane whose normal is `normal` (which must be unit length).
void projectOnPlane(sead::Vector3f* out, const sead::Vector3f& v, const sead::Vector3f& normal);

/// Projects `v` onto the direction of `normal` (which must be unit length).
void projectOnNormal(sead::Vector3f* out, const sead::Vector3f& v, const sead::Vector3f& normal);

/// Builds a rotation matrix whose Y axis is `up` and whose X axis is perpendicular to both
/// `up` and `forward`, with `pos` as its translation.
void makeMtxFromForwardAndUp(sead::Matrix34f* mtx, const sead::Vector3f& forward,
                             const sead::Vector3f& up, const sead::Vector3f& pos);

inline bool isVectorInvalid(const sead::Vector3f& vec) {
    for (int i = 0; i < 3; ++i) {
        if (std::isnan(vec.e[i]))
            return true;
    }
    return false;
}

inline bool isMatrixInvalid(const sead::Matrix34f& matrix) {
    for (float x : matrix.a) {
        if (std::isnan(x))
            return true;
    }
    return false;
}

inline sead::Vector3f getCol(const sead::Matrix34f& mtx, int col) {
    sead::Vector3f result;
    mtx.getBase(result, col);
    return result;
}

/// Builds a matrix whose Z axis points along `dir` and whose translation is `pos`, resolving the
/// other axes from the `up` reference vector. `flag` is unused by the original code.
void makeDirMtx(sead::Matrix34f& mtx, const sead::Vector3f& dir, const sead::Vector3f& up,
                const sead::Vector3f& pos, bool flag);

/// Builds the rotation part of the matrix that the other makeDirMtx overload creates. `flag` is
/// unused by the original code.
void makeDirMtx(sead::Matrix33f& mtx, const sead::Vector3f& dir, const sead::Vector3f& up,
                bool flag);

/// Computes the rotation that turns `from` into `to` as a rotation vector (a unit axis scaled by
/// the rotation angle in radians). If the rotation is (nearly) the identity, `fallback_axis` is
/// used as the axis.
void getMtxRotationVec(sead::Vector3f* out, const sead::Matrix33f& from, const sead::Matrix33f& to,
                       const sead::Vector3f& fallback_axis);

/// Returns whether every element of @a a is within @a epsilon of the corresponding element of
/// @a b. The body (0x7100700428) has not been decompiled yet; only its signature is known.
bool isMtx34Equal(const sead::Matrix34f& a, const sead::Matrix34f& b, f32 epsilon);

}  // namespace ksys::util
