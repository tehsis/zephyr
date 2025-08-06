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
	ZTriangle();
	~ZTriangle();
	void Draw();
	ZPosition Position;
private:
	unsigned int VAO, VBO;
	glm::mat4 transform = glm::mat4(1.0f);
	ZShader shader = ZShader("vertex.shader", "fragment.shader");
};

