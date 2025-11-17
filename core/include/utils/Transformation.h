#pragma once
#include <array>

namespace Lucid {

/**
 * @brief Handles 2D affine transformations like translation, scaling, and
 * rotation.
 *
 * This class uses a 3x3 matrix for transformations. The coordinate system
 * assumes +x is right, +y is down, and positive rotation is clockwise.
 */
class Transformation {
  private:
    std::array<float, 9> matrix;

  public:
    /**
     * @brief Creates an identity transformation.
     */
    Transformation();

    /**
     * @brief Creates a transformation that shifts (translates) coordinates.
     * @param shiftX The value to add to the x-coordinate.
     * @param shiftY The value to add to the y-coordinate.
     * @return A new Transformation object representing the shift.
     */
    static Transformation createShiftTransformation(float shiftX, float shiftY);

    /**
     * @brief Creates a transformation that scales coordinates from the origin.
     * @param scaleX The factor to multiply the x-coordinate by.
     * @param scaleY The factor to multiply the y-coordinate by.
     * @return A new Transformation object representing the scaling.
     */
    static Transformation createScaleTransformation(float scaleX, float scaleY);

    /**
     * @brief Creates a transformation that scales coordinates uniformly from
     * the origin.
     * @param scale The factor to multiply both x and y coordinates by.
     * @return A new Transformation object representing the uniform scaling.
     */
    static Transformation createScaleTransformation(float scale);

    /**
     * @brief Creates a transformation that rotates coordinates around the
     * origin.
     * @param radians The angle of rotation in radians (clockwise is positive).
     * @return A new Transformation object representing the rotation.
     */
    static Transformation createRotationTransformation(float radians);

    /**
     * @brief Combines two transformations by multiplying their matrices.
     * @note The order matters: the result is equivalent to applying t1 first,
     * then t2.
     * @param t2 The second transformation to apply.
     * @param t1 The first transformation to apply.
     * @return A new Transformation object representing the combined
     * transformation (t2 * t1).
     */
    static Transformation combine(const Transformation &t2,
                                  const Transformation &t1);

    /**
     * @brief Applies another transformation to this one (in-place).
     * @param t The transformation to apply.
     * @return A reference to this object for chaining.
     */
    Transformation &combine(const Transformation &t);

    /**
     * @brief Computes the inverse of a given transformation.
     * @param t The transformation to invert.
     * @return A new Transformation object representing the inverse.
     * @throws std::runtime_error if the transformation matrix is singular
     * (non-invertible).
     */
    static Transformation createInverseTransformation(const Transformation &t);

    /**
     * @brief Inverts this transformation in-place.
     * @return A reference to this object for chaining.
     */
    Transformation &invert();

    /**
     * @brief Gets the internal 3x3 transformation matrix.
     * @return A reference to the 9-element float array (row-major).
     */
    std::array<float, 9> &getMatrix();

    std::array<float, 3> matProduct(float x, float y, float z) const {
        return {
            matrix[0] * x + matrix[1] * y + matrix[2] * z,
            matrix[3] * x + matrix[4] * y + matrix[5] * z,
            matrix[6] * x + matrix[7] * y + matrix[8] * z
        };
    }

    std::array<float, 2> transform(float x, float y) const {
        return {
            matrix[0] * x + matrix[1] * y + matrix[2] * 1,
            matrix[3] * x + matrix[4] * y + matrix[5] * 1,
        };
    };
};
} // namespace Lucid
