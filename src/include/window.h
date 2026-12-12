#pragma once 
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <stdint.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "imgui_impl_sdl2.h"
#include "imgui_impl_opengl3.h"
#include "gl.h"
#include <glm/glm.hpp>
#include "imgui.h"
#include "Shader.h"



class Window {
	public:
		Window(int width, int height) {
			this->width = width;
			this->height = height;
		}

		bool getState() {
			return this->state;
		}

		void flipState() {
			state = !state;
		}

		int getWidth() {
			return this->width;
		} 

		int getHeight() {
			return this->height;
		}

		void flipWireframe() {
			wireframe = !wireframe; 
		}

		void setGLAttributes() {
			SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
			SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
			SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
			SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
			SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
			SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
			SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
		}	

		void setupMVP(GLuint prog, glm::mat4 modelMat, glm::mat4 view, glm::mat4 proj) {
			glUniformMatrix4fv(glGetUniformLocation(prog, "model"), 1, GL_FALSE, glm::value_ptr(modelMat));
			glUniformMatrix4fv(glGetUniformLocation(prog, "view"), 1, GL_FALSE, glm::value_ptr(view));
			glUniformMatrix4fv(glGetUniformLocation(prog, "projection"), 1, GL_FALSE, glm::value_ptr(proj));

			glUniform3f(glGetUniformLocation(prog, "lightPos"), 5.0f, 5.0f, 5.0f);
			glUniform4f(glGetUniformLocation(prog, "color"), 0.25f, 0.2f, 0.17f, 1.0f);
		}

		ImGuiIO& setupImGUI(SDL_Window* window, SDL_GLContext renderer) {
			IMGUI_CHECKVERSION();
			ImGui::CreateContext();
			
			float main_scale = ImGui_ImplSDL2_GetContentScaleForDisplay(0);
			ImGuiIO& io = ImGui::GetIO(); (void)io;
			io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
			io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

			ImGuiStyle& style = ImGui::GetStyle();
			ImGui::StyleColorsDark();
			style.FrameRounding = 3.0f;
			style.GrabRounding = 3.0f;
			style.ScaleAllSizes(main_scale);
			style.FontScaleDpi = main_scale;

			ImGui_ImplSDL2_InitForOpenGL(window, renderer);
			ImGui_ImplOpenGL3_Init("#version 410");
			return io;
		}

		int run() {
			// SDL_Init(SDL_INIT_EVERYTHING);
			const char* vertexPath = "src/include/shaders/model.vert";
			const char* fragPath = "src/include/shaders/model.frag";
			const char* modelPath = "src/include/3DModels/Temple/temple.obj";
	
			
			if (SDL_Init(SDL_INIT_VIDEO) != 0) {
				printf("An error occured when opening window\n");
				return -1;
			}
			
			setGLAttributes();
			

			SDL_Window *window = SDL_CreateWindow("OpenGL Engine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, this->getWidth(), this->getHeight(), SDL_WINDOW_OPENGL);
			SDL_GLContext renderer = SDL_GL_CreateContext(window);
			if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
				printf("gladLoadGL failed\n");
				return 1;
			}
			printf("[*] OpenGL %s\n", glGetString(GL_VERSION));

			SDL_GL_MakeCurrent(window, renderer);
			SDL_GL_SetSwapInterval(1);

			ImGuiIO& io = setupImGUI(window, renderer); 
			bool showDemo = true;
			bool showOther = false;
			ImVec4 clear_color = ImVec4(0.2f, 0.3f, 0.4f, 1.0f);
			

			int w, h;
			SDL_GL_GetDrawableSize(window, &w, &h);
			glViewport(0,0, w, h);
			glEnable(GL_DEPTH_TEST);

			Shader* shaderProg = new Shader(vertexPath, fragPath);
			Model *m = new Model(modelPath);
			
			// setup MVP
			float scale = m->scaleForHeight(2.0f);
			glm::vec3 center = (m->boundsMin + m->boundsMax) * 0.5f;
			glm::mat4 base = glm::scale(glm::mat4(1.0f), glm::vec3(scale));
			base = glm::translate(base, glm::vec3(-center.x, -m->minY(), -center.z));

			glm::mat4 view = glm::lookAt(glm::vec3(0.0f, 1.2f, 5.0f), glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
			glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)w / (float)h, 0.1f, 100.0f);
			
			SDL_Event event;
			while (this->getState()) {
				while (SDL_PollEvent(&event)) {
					ImGui_ImplSDL2_ProcessEvent(&event);
					if (event.type == SDL_QUIT) {
						this->flipState();
					}	

					if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_CLOSE && event.window.windowID== SDL_GetWindowID(window)) this->flipState();
	

					if (event.type == SDL_KEYDOWN) {
						if (event.key.keysym.sym == SDLK_ESCAPE) this->flipState();
						if (event.key.keysym.sym == SDLK_TAB) this->flipWireframe();
					}
				}
				
				if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED) {
					SDL_Delay(10);
					continue;
				}

				ImGui_ImplOpenGL3_NewFrame();
				ImGui_ImplSDL2_NewFrame();
				ImGui::NewFrame();

				if (showDemo) ImGui::ShowDemoWindow(&showDemo);

				{
					static float f = 0.0f;
					static int counter = 0;

					ImGui::Begin("Hello World");

					ImGui::Text("This is some useful text");
					ImGui::Checkbox("Demo Window", &showDemo);
					ImGui::Checkbox("Other Window", &showOther);

					ImGui::SliderFloat("float", &f, 0.0f, 1.0f);
					ImGui::ColorEdit3("clear color", (float*)&clear_color);

					if (ImGui::Button("Button")) counter++;
					ImGui::SameLine();
					ImGui::Text("counter = %d", counter);

					ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
					ImGui::End();
				}

				if (showOther) {
					ImGui::Begin("Another Window", &showOther);
					ImGui::Text("Hello from another Window!");
					// TODO: Set a checkbox for wireframe + rotation
					// ImGui::Checkbox("Wireframe", &wireframe);
					if (ImGui::Button("Close Me")) showOther = false;
					ImGui::End();
				}

				ImGui::Render();
				glViewport(0,0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
				glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
				glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
				
				
				// turntable -> set to a boolean state?
				float angle = SDL_GetTicks() / 1000.0f * 30.0f;
				glm::mat4 modelMat = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0, 1, 0)) * base;
				GLuint prog = shaderProg->ID;
				glUseProgram(prog);
				
				setupMVP(prog, modelMat, view, proj);

				if (wireframe) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
				else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
				m->Draw(prog);
				ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
				SDL_GL_SwapWindow(window);

				SDL_Delay(16);
			}

			delete m;
			delete shaderProg;

			ImGui_ImplOpenGL3_Shutdown();
			ImGui_ImplSDL2_Shutdown();
			ImGui::DestroyContext();

			SDL_GL_DeleteContext(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 0;
		}
	private:
		int width;
		int height;
		bool state = true;
		bool wireframe = false;
};

