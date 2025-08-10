#pragma once
#include <SDL3/SDL.h>

class ZSDL
{
public:
	ZSDL(const char* title, int width, int height);
	~ZSDL() = default;

	// Initialize SDL
	bool Init();
	// Clean up resources
	void Cleanup();
	bool EventLoop();
	bool HasQuit();

private:
	bool createWindow();
	bool createGLContext();
	void fixViewport();

	SDL_Window* window = nullptr;
	SDL_GLContext glContext = nullptr;

	const char* title;
	int width = 800;
	int height = 600;
	bool quit = false;
};

