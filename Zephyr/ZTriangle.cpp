#include "ZTriangle.h"

#include "glad/glad.h"

#include "ZShader.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

#include <iostream>

ZTriangle::ZTriangle(float x, float y, float scalex, float scaley) {

       SetPosition(x, y);
       SetScale(scalex, scaley);


	float vertices[] = {
		// positions         // colors
		 0.0f,  0.0f, 0.0f,  1.0f, 0.0f, 0.0f,  // bottom right
		-1.0f,  0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  // bottom left
		 -0.5f,  1.0f, 0.0f,  0.0f, 0.0f, 1.0f   // top 
	};

	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// vertices
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	// colors
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

}

ZTriangle::~ZTriangle()
{
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}

void ZTriangle::Draw()
{
	shader.Use();

	auto t = glm::translate(transform, glm::vec3(position.x, position.y, 0.0f));
	t = glm::scale(t, glm::vec3(scale.x, scale.y, 1.0f));
	unsigned int transformLoc = glGetUniformLocation(shader.ID, "transform");
	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(t));

	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLES, 0, 3);
}

void ZTriangle::SetPosition(float x, float y)
{
	position.x = x;
	position.y = y;
}

void ZTriangle::SetScale(float x, float y)
{
	scale.x = x;
        scale.y = y;
}
