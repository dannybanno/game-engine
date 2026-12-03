#include <glad/gl.h>
#include <array>
#include <fstream>
#include <sstream>
#include <string>

#include "camera2d.h"
#include "../mesh_manager/mesh_manager.h"


class renderSystem {

private:
	GLuint m_shaderProgram{};
	GLint m_modelLocation{ -1 };
	GLint m_projectionLocation{ -1 };

	GLint m_viewLocation{ -1 };

public:

	void init() {


		std::ifstream file("shaders/triangle.vert");

		if (!file.is_open()) {
			std::cout << "FAILED TO OPEN VERTEX SHADER\n";
		}

		std::stringstream buffer;
		buffer << file.rdbuf();

		std::string vertexShaderSource = buffer.str();

		GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

		const char* vertexShaderSourcePointer = vertexShaderSource.c_str();

		glShaderSource(vertexShader, 1, &vertexShaderSourcePointer, nullptr);

		glCompileShader(vertexShader);

		int success;
		glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

		if (!success) {
			std::cout << "VERTEX SHADER FAILED\n";
		}

		std::ifstream fragFile("shaders/triangle.frag");

		if (!fragFile.is_open()) {
			std::cout << "FAILED TO OPEN FRAGMENT SHADER\n";
		}

		std::stringstream fragBuffer;
		fragBuffer << fragFile.rdbuf();

		std::string fragmentShaderSource = fragBuffer.str();

		const char* fragmentShaderSourcePointer = fragmentShaderSource.c_str();

		GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

		glShaderSource(
			fragmentShader,
			1,
			&fragmentShaderSourcePointer,
			nullptr
		);

		glCompileShader(fragmentShader);

		glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

		if (!success) {
			std::cout << "FRAGMENT SHADER FAILED\n";
		}

		m_shaderProgram = glCreateProgram();

		glAttachShader(m_shaderProgram, vertexShader);
		glAttachShader(m_shaderProgram, fragmentShader);

		glLinkProgram(m_shaderProgram);

		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		m_projectionLocation =
			glGetUniformLocation(m_shaderProgram, "u_projection");

		m_viewLocation = glGetUniformLocation(
			m_shaderProgram,
			"u_view"
		);

		m_modelLocation = glGetUniformLocation(m_shaderProgram, "u_model");

		if (m_modelLocation == -1) {
			std::cerr << "Model matrix uniform not found\n";
		}

	}

	void render(const std::vector<Entity>& entityList, meshManager& meshManager, const Camera2D& camera){

		glClearColor(0, 0, 0, 1);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(m_shaderProgram);

		Mat3 view = camera.getViewMatrix();

		float viewData[9] = {
			view.m_m00, view.m_m01, view.m_m02,
			view.m_m10, view.m_m11, view.m_m12,
			view.m_m20, view.m_m21, view.m_m22
		};

		glUniformMatrix3fv(
			m_viewLocation,
			1,
			GL_TRUE,
			viewData
		);

		Mat3 projection = camera.getProjectionMatrix();

		float projectionData[9] = {
			projection.m_m00, projection.m_m01, projection.m_m02,
			projection.m_m10, projection.m_m11, projection.m_m12,
			projection.m_m20, projection.m_m21, projection.m_m22
		};

		glUniformMatrix3fv(
			m_projectionLocation,
			1,
			GL_TRUE,
			projectionData
		);

		for (const auto& entity : entityList) {

			const renderMesh& mesh =
				meshManager.getRenderMesh(entity.getMeshID());

			Mat3 model = entity.getTransform().getModelMatrix();

			// Our Mat3 is stored in row-major order.
			float matrixData[9] = {
				model.m_m00, model.m_m01, model.m_m02,
				model.m_m10, model.m_m11, model.m_m12,
				model.m_m20, model.m_m21, model.m_m22
			};

			glUniformMatrix3fv(
				m_modelLocation,
				1,
				GL_TRUE,
				matrixData
			);

			glBindVertexArray(mesh.getVAO());

			glDrawArrays(
				GL_TRIANGLES,
				0,
				mesh.getVertexCount()
			);
		}

	}

};