#pragma once

#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "../utils.h"

using namespace glm;

struct Orbit_Camera {
	vec3 orientation;
	vec3 eyePosition;
	vec3 up;
	mat4* projection;
};

Internal Orbit_Camera camera_initialize(mat4* projection, vec3 position)
{
	Orbit_Camera camera{};
	camera.eyePosition = position;
	camera.orientation = normalize(vec3(0.0f, 0.0f, -1.0f));
	camera.up          = vec3(0.0f, 1.0f, 0.0f);
	camera.projection  = projection;
	return camera;
}

Internal void camera_look_at(Orbit_Camera* camera, vec3 target)
{
	if (!camera) return;
	vec3 delta = target - camera->eyePosition;
	float len = length(delta);
	if (len > 0.0001f)
	{
		vec3 dir = delta / len;
		// Guard against collinearity with world up
		if (abs(dot(dir, normalize(camera->up))) > 0.999f)
		{
			camera->up = vec3(0.0f, 0.0f, -1.0f);
		}
		else
		{
			camera->up = vec3(0.0f, 1.0f, 0.0f);
		}
		camera->orientation = dir;
	}
}

// Pull the camera back along its current sightline (or away from a target)
Internal void camera_pull_back(Orbit_Camera* camera, float distance, vec3 target = vec3(0.027760f, 0.260307f, 0.026628f))
{
	if (!camera) return;
	vec3 away = camera->eyePosition - target;
	float len = length(away);
	if (len > 0.0001f)
	{
		camera->eyePosition = target + (away / len) * distance;
	}
	else
	{
		camera->eyePosition = target - normalize(camera->orientation) * distance;
	}
	camera_look_at(camera, target);
}

// Frame a bounding sphere around `center` with `radius`
Internal void camera_frame_sphere(Orbit_Camera* camera, vec3 center, float radius,
                                  float vfov_radians, float aspect, vec3 dir,
                                  float margin = 1.25f)
{
	if (!camera || radius <= 0.0f || aspect <= 0.0f) return;

	float half_v = vfov_radians * 0.5f;
	float hfov = 2.0f * atan(tan(half_v) * aspect);
	float half_min = max(0.01f, min(half_v, hfov) * 0.5f);

	float d = (radius / sin(half_min)) * margin;
	vec3 unit_dir = (length(dir) > 0.0001f) ? normalize(dir) : normalize(vec3(0.6f, 0.5f, 1.0f));

	camera->eyePosition = center + unit_dir * d;
	camera_look_at(camera, center);
}


Internal void camera_orbit_around(Orbit_Camera* camera, vec3 target,
                                  float yaw_radians, float pitch_radians,
                                  float distance, float min_distance = 0.5f,
                                  float max_distance = 200.0f)
{
	if (!camera) return;

	float clamped_dist = std::clamp(distance, min_distance, max_distance);
	// Clamp pitch slightly below +/- 90 deg to avoid gimbal lock with world up
	const float max_pitch = glm::radians(89.0f);
	float clamped_pitch = std::clamp(pitch_radians, -max_pitch, max_pitch);

	float cos_pitch = cos(clamped_pitch);
	vec3 offset;
	offset.x = clamped_dist * cos_pitch * sin(yaw_radians);
	offset.y = clamped_dist * sin(clamped_pitch);
	offset.z = clamped_dist * cos_pitch * cos(yaw_radians);

	camera->eyePosition = target + offset;
	camera_look_at(camera, target);
}

// Incremental orbit + zoom from current eyePosition relative to `target`
Internal void camera_orbit_delta(Orbit_Camera* camera, vec3 target,
                                 float delta_yaw_rad, float delta_pitch_rad,
                                 float zoom_delta, float min_distance = 0.5f,
                                 float max_distance = 200.0f)
{
	if (!camera) return;

	vec3 rel = camera->eyePosition - target;
	float dist = length(rel);
	if (dist < 0.0001f)
	{
		rel = vec3(0.0f, 0.0f, 1.0f);
		dist = min_distance;
	}

	vec3 dir = rel / dist;
	float pitch = asin(std::clamp(dir.y, -1.0f, 1.0f)) + delta_pitch_rad;
	float yaw   = atan2(dir.x, dir.z) + delta_yaw_rad;

	camera_orbit_around(camera, target, yaw, pitch, dist + zoom_delta,
	                    min_distance, max_distance);
}

// Multiplicative zoom (scroll wheel friendly: e.g. factor = 0.9f to zoom in, 1.1f to zoom out)
Internal void camera_zoom_to_target(Orbit_Camera* camera, vec3 target,
                                    float zoom_factor, float min_distance = 0.5f,
                                    float max_distance = 200.0f)
{
	if (!camera || zoom_factor <= 0.0f) return;

	vec3 rel = camera->eyePosition - target;
	float dist = length(rel);
	if (dist < 0.0001f)
	{
		rel = vec3(0.0f, 0.0f, 1.0f);
		dist = min_distance;
	}

	float new_dist = std::clamp(dist * zoom_factor, min_distance, max_distance);
	camera->eyePosition = target + (rel / dist) * new_dist;
	camera_look_at(camera, target);
}

Internal mat4 GetViewMatrix(Orbit_Camera* camera)
{
	if (!camera) return mat4(1.0f);
	return glm::lookAt(camera->eyePosition,
	                   camera->eyePosition + camera->orientation,
	                   camera->up);
}
