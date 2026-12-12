#include "Model.h"
#pragma once

class Camera {
	public:
		glm::vec3 up;
		glm::vec3 front;
		glm::vec3 position;

		Camera(float y, float p, float d):
			up(0.0f, 1.0f, 0.0f),
			front(0.0f, 0.0f, -1.0f),
			position(0.0f, 1.5f, 6.0f),
			yaw(y),
			pitch(p),	
			distance(d) {}

		float getYaw() { return this->yaw; }
		float getPitch() { return this->pitch; }
		float getDistance() { return this->distance; }
	private:	
		float yaw;
		float pitch;
		float distance;
};



