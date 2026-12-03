#pragma once

struct Vec2 {
	float m_x;
	float m_y;

	Vec2() :
		m_x(0.0f),
		m_y(0.0f)
	{}

	Vec2(float x, float y) : 
		m_x(x),
		m_y(y)
	{}
};