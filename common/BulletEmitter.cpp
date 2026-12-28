#include "BulletEmitter.h"
#include <iostream>
#include <algorithm>
using namespace glm;


BulletEmitter::BulletEmitter(Drawable *_model, int number): IntParticleEmitter(_model, number){}

void BulletEmitter::updateParticles(float time, float dt,  glm::vec3 camera_pos){
    fireCooldown = std::max(0.0f, fireCooldown - dt);

    for(int i = 0; i < active_particles; i++){
        particleAttributes & particle = p_attributes[i];
        if (particle.life <= 0.0f) continue;

        float distanceToTarget = length(particle.position - bullet_target);
        if (distanceToTarget <= 0.15f || distanceToTarget > particle.distance + 0.001f) {
            particle.life = 0.0f;
            continue;
        }
        particle.distance = distanceToTarget;

        particle.position = particle.position + particle.velocity*dt;

        particle.rot_axis = cross(vec3(1.0f, 0.0f, 0.0f), direction);
        particle.rot_angle = glm::degrees(acos(dot(glm::vec3(1.0f, 0.0f, 0.0f), direction)));

    }
}

void BulletEmitter::fireBullet(){
    if (fireCooldown > 0.0f) return;

    for (int i = 0; i < active_particles; ++i) {
        if (p_attributes[i].life <= 0.0f) {
            createNewParticle(i);
            fireCooldown = 0.2f;
            return;
        }
    }

    if (active_particles < number_of_particles) {
        createNewParticle(active_particles++);
        fireCooldown = 0.2f;
    }
}

void BulletEmitter::createNewParticle(int index){
    particleAttributes & particle = p_attributes[index];

    particle.position = emitter_pos;
    direction = bullet_target - particle.position ;
    particle.distance = length(direction);

    direction = normalize(direction);
    particle.velocity =  direction * 15.0f;
    
    
    particle.mass = 4.0f;
    particle.rot_axis = cross(vec3(1.0f, 0.0f, 0.0f), direction);
    particle.rot_angle = glm::degrees(acos(dot(glm::vec3(1.0f, 0.0f, 0.0f), direction)));
    particle.life = 1.0f; //mark it alive
}
