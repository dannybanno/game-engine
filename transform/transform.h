
#ifndef ECSPROJ_TRANSFORM_H
#define ECSPROJ_TRANSFORM_H

#include "../math/vec2.h"
#include "../math/mat3.h"

class Transform {
private:
    Vec2 m_position{ 0.0f, 0.0f };
    float m_rotation{ 0.0f };  // Radians
    Vec2 m_scale{ 1.0f, 1.0f };

public:
    Transform(double x, double y)
        : m_position(
            static_cast<float>(x),
            static_cast<float>(y)
        )
    {}

    // Position
    [[nodiscard]] double getTransformX() const {
        return m_position.m_x;
    }

    [[nodiscard]] double getTransformY() const {
        return m_position.m_y;
    }

    void setTransformX(double x) {
        m_position.m_x = static_cast<float>(x);
    }

    void setTransformY(double y) {
        m_position.m_y = static_cast<float>(y);
    }

    void setTransformXY(double x, double y) {
        m_position.m_x = static_cast<float>(x);
        m_position.m_y = static_cast<float>(y);
    }

    // Rotation
    [[nodiscard]] float getRotation() const {
        return m_rotation;
    }

    void setRotation(float radians) {
        m_rotation = radians;
    }

    // Scale
    [[nodiscard]] const Vec2& getScale() const {
        return m_scale;
    }

    void setScale(float x, float y) {
        m_scale = Vec2(x, y);
    }

    // Model matrix
    [[nodiscard]] Mat3 getModelMatrix() const {
        Mat3 translation = Mat3::Translation(
            m_position.m_x, m_position.m_y
        );

        Mat3 rotation = Mat3::Rotation(m_rotation);

        Mat3 scale = Mat3::Scale(
            m_scale.m_x, m_scale.m_y
        );

        return translation.Multiply(rotation).Multiply(scale);
    }
};

#endif // ECSPROJ_TRANSFORM_H
