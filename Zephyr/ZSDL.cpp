#include "ZSDL.h"

#include <glad/glad.h>

#include <SDL3/SDL.h>

#include "ZShader.h"
#include "ZTriangle.h"

ZSDL::ZSDL(const char* title, int width, int height) {
	this->title = title;
	this->width = width;
	this->height = height;
}

bool ZSDL::Init() {
	// Initialize SDL
	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL could not initialize! SDL_Error: %s", SDL_GetError());
		return false;
	}

	if (!createWindow()) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to create SDL window!");
		return false;
	}

	if (!createGLContext()) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to create OpenGL context!");
		return false;
	}

	return true;
}

bool ZSDL::createWindow() {
	// Create a window
	window = SDL_CreateWindow(this->title, this->width, this->height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

	return window != NULL;
}

bool ZSDL::createGLContext() {
	// Create an OpenGL context
	glContext = SDL_GL_CreateContext(window);
	if (!glContext) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "OpenGL context could not be created! SDL_Error: %s", SDL_GetError());
		return false;
	}

	// Initialize GLAD
	if (!gladLoadGLLoader({ (GLADloadproc)SDL_GL_GetProcAddress })) {
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to initialize GLAD!");
		return false;
	}

	return true;
}

bool ZSDL::EventLoop() {
	
	ZTriangle triangle1(0.0f, 0.0f, 0.5f, 0.5f);
	ZTriangle triangle2(0.5, -0.5);
	ZTriangle triangle3(1, -1);

	triangle2.SetScale(0.5f, 0.5f);


	while (!quit) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				quit = true;
				return true;
			}
		}

		fixViewport();

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		triangle1.Draw();
		triangle2.Draw();
		triangle3.Draw();

		SDL_GL_SwapWindow(window);

	}

	return false;
}

bool ZSDL::HasQuit() {
	return quit;
}

void ZSDL::Cleanup() {
	// Clean up SDL
	SDL_GL_DestroyContext(glContext);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void ZSDL::fixViewport() {
	int w, h;
	SDL_GetWindowSize(window, &w, &h);
	glViewport(0, 0, w, h);
}
