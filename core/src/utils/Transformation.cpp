#include <cmath>
#include <stdexcept>

#include <utils/Transformation.h>

namespace Lucid {

Transformation::Transformation() {
    matrix = {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f};
}

Transformation Transformation::createShiftTransformation(float shiftX,
                                                         float shiftY) {
    Transformation shiftMatrix;
    shiftMatrix.matrix = {1.0f,   0.0f, shiftX, 0.0f, 1.0f,
                          shiftY, 0.0f, 0.0f,   1.0f};
    return shiftMatrix;
}

Transformation Transformation::createScaleTransformation(float scaleX,
                                                         float scaleY) {
    Transformation scaleMatrix;
    scaleMatrix.matrix = {scaleX, 0.0f, 0.0f, 0.0f, scaleY,
                          0.0f,   0.0f, 0.0f, 1.0f};
    return scaleMatrix;
}

Transformation Transformation::createScaleTransformation(float scale) {
    return createScaleTransformation(scale, scale);
}

Transformation Transformation::createRotationTransformation(float radians) {
    Transformation rotationMatrix;
    const float cosVal = std::cos(radians);
    const float sinVal = std::sin(radians);
    rotationMatrix.matrix = {cosVal, -sinVal, 0.0f, sinVal, cosVal,
                             0.0f,   0.0f,    0.0f, 1.0f};
    return rotationMatrix;
}

Transformation Transformation::combine(const Transformation &t2,
                                       const Transformation &t1) {
    Transformation result;
    const auto &A = t2.matrix;
    const auto &B = t1.matrix;
    auto &R = result.matrix;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            R[i * 3 + j] = 0;
            for (int k = 0; k < 3; ++k) {
                R[i * 3 + j] += A[3 * i + k] * B[3 * k + j];
            }
        }
    }
    return result;
}

Transformation &Transformation::combine(const Transformation &t) {
    *this = combine(t, *this);
    return *this;
}

Transformation
Transformation::createInverseTransformation(const Transformation &t) {
    const auto &m = t.matrix;

    // Calculate determinant
    float det = m[0] * (m[4] * m[8] - m[5] * m[7]) -
                m[1] * (m[3] * m[8] - m[5] * m[6]) +
                m[2] * (m[3] * m[7] - m[4] * m[6]);

    if (det == 0.0f) {
        throw std::runtime_error(
            "The matrix is singular and cannot be inverted.");
    }

    float invDet = 1.0f / det;
    Transformation inverse;
    auto &invM = inverse.matrix;
    invM[0] = (m[4] * m[8] - m[5] * m[7]) * invDet;
    invM[1] = (m[2] * m[7] - m[1] * m[8]) * invDet;
    invM[2] = (m[1] * m[5] - m[2] * m[4]) * invDet;
    invM[3] = (m[5] * m[6] - m[3] * m[8]) * invDet;
    invM[4] = (m[0] * m[8] - m[2] * m[6]) * invDet;
    invM[5] = (m[2] * m[3] - m[0] * m[5]) * invDet;
    invM[6] = (m[3] * m[7] - m[4] * m[6]) * invDet;
    invM[7] = (m[1] * m[6] - m[0] * m[7]) * invDet;
    invM[8] = (m[0] * m[4] - m[1] * m[3]) * invDet;

    return inverse;
}

Transformation &Transformation::invert() {
    *this = createInverseTransformation(*this);
    return *this;
}

std::array<float, 9> &Transformation::getMatrix() { return matrix; }

} // namespace Lucid
