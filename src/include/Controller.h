#include "Model.h"
#include "Shader.h"
#include "Camera.h"


class Controller {
	public:		
		Controller(std::string path, float scale):
			path(path),
			m(new Model(path)),
			scale(m->scaleForHeight(scale)),
			speed(0.07f),
			airspeed(0.0f),
			position(0.0f, 1.5f, 0.0f),
			cam(-90.0f, 0.0f, 2.3f),
			grounded(true) {}

		~Controller() { delete m; }
		
		void move() {
			glm::vec3 moveForward = glm::normalize(glm::vec3(cos(glm::radians(this->cam.getYaw())), 0.0f, sin(glm::radians(this->cam.getYaw()))));
			glm::vec3 moveRight = glm::normalize(glm::cross(moveForward, this->cam.up));

			const Uint8 *keys = SDL_GetKeyboardState(NULL);

			if(keys[SDL_SCANCODE_SPACE] && this->grounded) {
				this->airspeed = 0.08f;
				this->grounded = !this->grounded;
			}

			if (keys[SDL_SCANCODE_W]) this->position += speed * moveForward;
			if (keys[SDL_SCANCODE_S]) this->position -= speed * moveForward;
			if (keys[SDL_SCANCODE_A]) this->position += speed * moveRight;
			if (keys[SDL_SCANCODE_D]) this->position -= speed * moveRight;
		}
	private:
		std::string path; // keep path to validate path location
		Model* m;
		float scale;
		float airspeed;
		float speed; 
		glm::vec3 position; 
		Camera cam;
		bool grounded; 

};
