#pragma once

#include "../math/vec2.h"
#include "../math/mat3.h"

class Camera2D {
private:
    Vec2 m_position{ 0.0f, 0.0f };
    float m_zoom{ 1.f };

    int m_viewportWidth{ 1920 };
    int m_viewportHeight{ 1080 };

    float m_worldHeight{ 1080.f };

public:
    void setPosition(float x, float y) {
        m_position = Vec2(x, y);
    }

    [[nodiscard]] Mat3 getViewMatrix() const {
        Mat3 translation = Mat3::Translation(
            -m_position.m_x,
            -m_position.m_y
        );

        Mat3 scaling = Mat3::Scale(m_zoom, m_zoom);

        return scaling.Multiply(translation);
    }

    void setViewportSize(int width, int height) {
        if (width <= 0 || height <= 0) {
            return;
        }

        m_viewportWidth = width;
        m_viewportHeight = height;
    }

    [[nodiscard]] Mat3 getProjectionMatrix() const {
        const float aspectRatio =
            static_cast<float>(m_viewportWidth) /
            static_cast<float>(m_viewportHeight);

        const float halfHeight = m_worldHeight * 0.5f;
        const float halfWidth = halfHeight * aspectRatio;

        return Mat3::Orthographic(
            -halfWidth,
            halfWidth,
            -halfHeight,
            halfHeight
        );
    }

    void setZoom(float zoom) {
        if (zoom > 0.0f); {
            m_zoom = zoom;
        }
    }

    [[nodiscard]] float getZoom() const {
        return m_zoom;
    }
};