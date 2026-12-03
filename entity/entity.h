#pragma once

#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <array>

#include "../transform/transform.h"


class Entity {
private:
    inline static Entity* instance;

    Transform m_entTransform;
    std::string m_entityName;

    static inline int s_idGenerator {1};
    int m_entityID;

    std::array<double, 2> velocity{ 0, 0 };

    int m_meshID{};

public:

    Entity(std::string_view entName, int meshID) :
        m_entTransform{ 0, 0 },
        m_entityID{ s_idGenerator++ },
        m_entityName{ entName },
        m_meshID{meshID}
    {
        instance = this;
    };

    ~Entity() {
        if (instance == this)
            instance = nullptr;
    }

    void update(double deltaTime) {
        std::cout << "Updated: " << m_entityName << std::endl;
    }

    Transform& getTransform() {
        return m_entTransform;
    }

    [[nodiscard]] const Transform& getTransform() const {
        return m_entTransform;
    }

    static bool exists() {
        return instance != nullptr;
    }

    static Entity* getInstance() {
        return instance;
    }

    [[nodiscard]] int getEntityID() const { 
        return m_entityID;
    }

    [[nodiscard]] std::string_view getEntityName() const {
        return m_entityName;
    }

    int getMeshID() const {return m_meshID;}
    void setMeshID(int meshID) {m_meshID = meshID;}

    // Accessing Transform - get / set through entity
    void setPosition(double x, double y) {
        m_entTransform.setTransformX(x);
        m_entTransform.setTransformY(y);
    }
    void setPosX(double x) { m_entTransform.setTransformX(x); }
    void setPosY(double y) { m_entTransform.setTransformY(y); }

    [[nodiscard]] double getTransformX() const { return m_entTransform.getTransformX(); };
    [[nodiscard]] double getTransformY() const { return m_entTransform.getTransformY(); };

    // Velocity
    [[nodiscard]] std::array<double, 2>& getVelocity() { return velocity; }
    void setVelocityX(double x) { velocity[0] = x; }
    void setVelocityY(double y) { velocity[1] = y; }

};

