#pragma once

#include "ZShader.h"

#include <glm/glm.hpp>

struct ZPosition {
	float x = 0.0f;
	float y = 0.0f;
};

class ZTriangle
{
public:
	ZTriangle(float x = 0.0f, float y = 0.0f);
	~ZTriangle();
	void Draw();
	void SetPosition(float x, float y);
private:
	glm::mat4 transform = glm::mat4(1.0f);
	unsigned int VAO, VBO;
	ZPosition position;
	ZShader shader = ZShader("vertex.shader", "fragment.shader");
};

