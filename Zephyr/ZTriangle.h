#pragma once

#include "ZShader.h"

#include <glm/glm.hpp>

struct ZPosition {
	float x = 0.0f;
	float y = 0.0f;
};

struct ZScale {
  float x = 1.0f;
  float y = 1.0f;
};

class ZTriangle
{
public:
	ZTriangle(float x = 0.0f, float y = 0.0f, float scalex = 1.0f, float scaley = 1.0f);
	~ZTriangle();
	void Draw();
	void SetPosition(float x, float y);
	void SetScale(float x, float y);
private:
	glm::mat4 transform = glm::mat4(1.0f);
	unsigned int VAO, VBO;
	ZPosition position;
	ZScale scale;
	ZShader shader = ZShader("vertex.shader", "fragment.shader");
};

