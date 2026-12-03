#pragma once
#include "vec2.h"
#include <cmath>


struct Mat2 {
	float m_m00; //
	float m_m01; // m00 m01
	float m_m10; // m10 m11
	float m_m11; //

	Mat2(float m00, float m01, float m10, float m11) :
		m_m00(m00),
		m_m01(m01),
		m_m10(m10),
		m_m11(m11)
	{}

	Vec2 Multiply(const Vec2& vertex) const {
		float newX{ (m_m00 * vertex.m_x) + (m_m01 * vertex.m_y) };
		float newY{ (m_m10 * vertex.m_x) + (m_m11 * vertex.m_y) };

		return { newX, newY };
	}

	Mat2 Multiply(const Mat2& other) const {
		float newM00{ (m_m00 * other.m_m00) + (m_m01 * other.m_m10) };
		float newM01{ (m_m00 * other.m_m01) + (m_m01 * other.m_m11) };
		float newM10{ (m_m10 * other.m_m00) + (m_m11 * other.m_m10) };
		float newM11{ (m_m10 * other.m_m01) + (m_m11 * other.m_m11) };

		return { newM00, newM01, newM10, newM11 };
	}

	static Mat2 Rotation(float angleRadian) {
		float c = std::cos(angleRadian); // cos -sin
		float s = std::sin(angleRadian); // sin cos

		return { c, -s, s, c };
	}

	static Mat2 Scale(float scaleX, float scaleY) {
		return { scaleX, 0, 0, scaleY };
	}
};