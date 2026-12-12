#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include "Model.h"
#include "window.h"
#include "Shader.h"
#include "Controller.h"
#include "Camera.h"




int main(void) {
	int w = 1600;
	int h = 900;
	std::cout << "[*] Window Initialized\n";
	Window win(w, h);
	int game = win.run();	
	return 0;
}
