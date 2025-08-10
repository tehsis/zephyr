#include <iostream>

#include "ZSDL.h"

#include <glad/glad.h>

int main() {
	ZSDL sdl_handler("Zephyr Application", 800, 600);

	if (!sdl_handler.Init()) {
		std::cerr << "Failed to initialize SDL window!" << std::endl;
		return -1;
	}

	sdl_handler.EventLoop();

	sdl_handler.Cleanup();
	std::cout << "Bye, Zephyr!" << std::endl;
	return 0;
} 