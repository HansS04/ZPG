#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/glew.h>
#include <vector>
#include <algorithm>
#include "ICameraObserver.h" 

constexpr float YAW_DEFAULT = -90.0f;
constexpr float PITCH_DEFAULT = 0.0f;

class Camera {
private:
    glm::vec3 position;
    glm::vec3 target;
    glm::vec3 up;

    float alpha; // pitch (v radiánech)
    float fi;    // yaw (v radiánech)

    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;

    std::vector<ICameraObserver*> observers;

    float fov;
    float nearPlane;
    float farPlane;
    float aspectRatio;

    void notifyObservers() const; // Oznámení pro Observer
    // updateViewMatrix a updateProjectionMatrix jsou sjednoceny v updateMatrices

public:
    Camera(glm::vec3 startPosition);

    // Observer Pattern
    void attach(ICameraObserver* observer);
    void detach(ICameraObserver* observer);
    void updateMatrices(); // Pøepoèet matic a notifikace

    // Gettery/Settery (používá Controller)
    void setPosition(const glm::vec3& newPos) { position = newPos; }
    const glm::vec3& getPosition() const { return position; }

    void setAlpha(float newAlpha) { alpha = newAlpha; }
    float getAlpha() const { return alpha; }

    void setFi(float newFi) { fi = newFi; }
    float getFi() const { return fi; }

    void setFOV(float newFov) { fov = newFov; }
    float getFOV() const { return fov; }

    void setAspectRatio(float width, float height);

    // Gettery pro tahání dat (Pull-style)
    const glm::mat4& getViewMatrix() const { return viewMatrix; }
    const glm::mat4& getProjectionMatrix() const { return projectionMatrix; }
};