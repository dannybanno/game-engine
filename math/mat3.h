#pragma once
#include "vec2.h"

struct Mat3 {
	float m_m00, m_m01, m_m02;
	float m_m10, m_m11, m_m12;
	float m_m20, m_m21, m_m22;

    static Mat3 Translation(float tx, float ty) {
        return {
            1.0f, 0.0f, tx,
            0.0f, 1.0f, ty,
            0.0f, 0.0f, 1.0f
        };
    }

    Vec2 Multiply(const Vec2& vertex) const {
        float newX = (m_m00 * vertex.m_x)
            + (m_m01 * vertex.m_y)
            + m_m02;

        float newY = (m_m10 * vertex.m_x)
            + (m_m11 * vertex.m_y)
            + m_m12;

        return { newX, newY };
    }

    static Mat3 Rotation(float angleRadians) {
        float c = std::cos(angleRadians);
        float s = std::sin(angleRadians);

        return {
             c, -s, 0.0f,
             s,  c, 0.0f,
          0.0f, 0.0f, 1.0f
        };
    }

    static Mat3 Scale(float scaleX, float scaleY) {
        return {
            scaleX, 0.0f,   0.0f,
            0.0f,   scaleY, 0.0f,
            0.0f,   0.0f,   1.0f
        };
    }

    Mat3 Multiply(const Mat3& other) const {
        return {
            // First
            m_m00 * other.m_m00 + m_m01 * other.m_m10 + m_m02 * other.m_m20,
            m_m00 * other.m_m01 + m_m01 * other.m_m11 + m_m02 * other.m_m21,
            m_m00 * other.m_m02 + m_m01 * other.m_m12 + m_m02 * other.m_m22,

            // Second 
            m_m10 * other.m_m00 + m_m11 * other.m_m10 + m_m12 * other.m_m20,
            m_m10 * other.m_m01 + m_m11 * other.m_m11 + m_m12 * other.m_m21,
            m_m10 * other.m_m02 + m_m11 * other.m_m12 + m_m12 * other.m_m22,

            // Third 
            m_m20 * other.m_m00 + m_m21 * other.m_m10 + m_m22 * other.m_m20,
            m_m20 * other.m_m01 + m_m21 * other.m_m11 + m_m22 * other.m_m21,
            m_m20 * other.m_m02 + m_m21 * other.m_m12 + m_m22 * other.m_m22,
        };
    }

    static Mat3 Orthographic(
        float left,
        float right,
        float bottom,
        float top
    ) {
        const float width = right - left;
        const float height = top - bottom;

        return {
            2.0f / width, 0.0f,         -(right + left) / width,
            0.0f,         2.0f / height, -(top + bottom) / height,
            0.0f,         0.0f,          1.0f
        };
    }
};