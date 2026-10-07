#pragma once
#include "glm/ext/vector_float3.hpp"
#include <glm/glm.hpp>
using namespace glm;
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <limits>
#include <algorithm>

class OrbitCamera {
public:
    // Core parameters
    glm::vec3 target{0}; // Center point to orbit around
	//
    glm::vec3 eyePosition = glm::vec3(0.0f, 35.0f, 65.0f);
    float radius = 5.0f;                // Distance from target
    float theta = 0.0f;                 // Horizontal angle (yaw) in radians
   // float phi = glm::radians(800.0f);    // Vertical angle (pitch) in radians
	float phi    = std::acos(35.0f / 73.824f); // ~61.7 degrees
    // Adjust limits to prevent gimbal lock or flipping upside down
    float minPhi = glm::radians(1.0f);
    float maxPhi = glm::radians(89.0f);
	OrbitCamera(glm::vec3 mesh_center)
	{
		target = mesh_center;
	}

    // Update orientation based on mouse drag differentials (offsets)
    void Rotate(float deltaX, float deltaY, float sensitivity = 0.005f) {
        theta -= deltaX * sensitivity;
        phi   += deltaY * sensitivity;

        // Clamp vertical angle to prevent flipping
        if (phi < minPhi) phi = minPhi;
        if (phi > maxPhi) phi = maxPhi;
    }
	// Inside OrbitCamera class:
	void RotateHorizontal(float direction, float deltaTime, float speed = 2.0f) {
		 // direction: +1.0f for right, -1.0f for left
		 theta += direction * speed * deltaTime;

		// Optional: wrap theta to [0, 2*PI] to avoid float precision loss over long runs
		 const float twoPi = glm::two_pi<float>();
		if (theta > twoPi) theta -= twoPi;
		else if (theta < 0.0f) theta += twoPi;
	}
	void RotateVertical(float direction, float deltaTime, float speed = 2.0f) {
		 // direction: +1.0f for right, -1.0f for left
		 phi += direction * speed * deltaTime;

		// Optional: wrap theta to [0, 2*PI] to avoid float precision loss over long runs
		if (phi < minPhi) phi = minPhi;
		else if (phi > maxPhi) phi = maxPhi;
	}



    // Update distance from target via mouse scroll wheel
    void Zoom(float offset, float speed = 0.5f) {
        radius -= offset * speed;
        if (radius < 1.0f) radius = 1.0f; // Prevent going past target
    }

    // Generate the View Matrix for your shader
    glm::mat4 GetViewMatrix(){
        // Convert spherical coordinates to Cartesian coordinates
       //glm::vec3 eyePosition;
        eyePosition.x = target.x + radius * sinf(phi) * sinf(theta);
        eyePosition.y = target.y + radius * cosf(phi);
        eyePosition.z = target.z + radius * sinf(phi) * cosf(theta);

        // Assume up vector is globally positive Y axis
        glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

        return glm::lookAt(eyePosition, target, up);
    }
};

