#pragma once
#include <algorithm>
#include <string_view>
#include <vector>

#include "../entity/entity.h"
#include "../movement_system/movement_system.h"
#include "../render_system/render_system.h"
#include "../render_system/camera2d.h"

class Scene {
public:

private:
	std::vector<Entity> m_currentEntities;
	movementSystem m_movementSystem;
	renderSystem m_renderSystem;
	meshManager m_meshManager;

	Camera2D m_camera;

	int m_nextMeshID = 0;

public:

	Scene() = default;

	void init() {
		m_renderSystem.init();
	}

	void Update(double deltaTime) {
		m_movementSystem.update(m_currentEntities, deltaTime);
	}

	void Render() {
		m_renderSystem.render(m_currentEntities, m_meshManager, m_camera);
	}

	void createEntity(std::string_view name, int meshID) {
		Entity entity{ name, meshID };
		m_currentEntities.push_back(entity);
	}

	Camera2D& getCamera() {
		return m_camera;
	}

	int addMesh(const Mesh& mesh) {
		int id = m_nextMeshID++;

		m_meshManager.addMesh(id, mesh);

		return id;
	}

	meshManager& getMeshManager() { return m_meshManager; }

	void removeEntityByID(int id) {
		auto it = std::find_if(m_currentEntities.begin(), m_currentEntities.end(),
			[id](const Entity& ent) {
				return ent.getEntityID() == id;
			});

		if (it != m_currentEntities.end())
			m_currentEntities.erase(it);
	}

	Entity& getEntityByID(int id) {
		for (auto& ent : m_currentEntities) {
			if (ent.getEntityID() == id) { return ent; }
			else { throw std::out_of_range("Entity Not found with ID:" + std::to_string(id)); }
		}
	}

};