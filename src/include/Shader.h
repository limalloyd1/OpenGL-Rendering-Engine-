#ifndef SHADER_H
#define SHADER_H

#include "gl.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Shader {
	public:
		// allocated ID
		unsigned int ID = 0;

		Shader(const char* vertexPath, const char* fragmentPath);

		~Shader();

		void use() const;

		void setBool(const std::string &name, bool value) const;
		void setInt(const std::string &name, int value) const;
		void setFloat(const std::string &name, float value) const;
		void setVec3(const std::string &name, float x, float y, float z) const;
		void setMat4(const std::string &name, const float* matrixData) const;

	private:
		void checkCompileErrors(unsigned int shader, std::string type);
};

// ---- Definitions (inline so this header alone is enough; no Shader.cpp needed) ----
// Construct a Shader only AFTER the GL context exists and gladLoadGL() has run.

inline Shader::Shader(const char* vertexPath, const char* fragmentPath) {
	std::string vertCode, fragCode;
	{
		std::ifstream vFile(vertexPath), fFile(fragmentPath);
		if (!vFile.is_open() || !fFile.is_open()) {
			std::cout << "Shader: could not open '" << vertexPath << "' or '" << fragmentPath
			          << "' (paths are relative to the working directory)" << std::endl;
			return;
		}
		std::stringstream vs, fs;
		vs << vFile.rdbuf();
		fs << fFile.rdbuf();
		vertCode = vs.str();
		fragCode = fs.str();
	}
	const char* vSrc = vertCode.c_str();
	const char* fSrc = fragCode.c_str();

	unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertex, 1, &vSrc, nullptr);
	glCompileShader(vertex);
	checkCompileErrors(vertex, "VERTEX");

	unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragment, 1, &fSrc, nullptr);
	glCompileShader(fragment);
	checkCompileErrors(fragment, "FRAGMENT");

	ID = glCreateProgram();
	glAttachShader(ID, vertex);
	glAttachShader(ID, fragment);
	glLinkProgram(ID);
	checkCompileErrors(ID, "PROGRAM");

	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

inline Shader::~Shader() {
	if (ID) glDeleteProgram(ID);
}

inline void Shader::use() const { glUseProgram(ID); }

inline void Shader::setBool(const std::string &name, bool value) const {
	glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}
inline void Shader::setInt(const std::string &name, int value) const {
	glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}
inline void Shader::setFloat(const std::string &name, float value) const {
	glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}
inline void Shader::setVec3(const std::string &name, float x, float y, float z) const {
	glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y, z);
}
inline void Shader::setMat4(const std::string &name, const float* matrixData) const {
	glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, matrixData);
}

inline void Shader::checkCompileErrors(unsigned int shader, std::string type) {
	int success;
	char log[1024];
	if (type != "PROGRAM") {
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
			std::cout << "Shader: " << type << " COMPILE ERROR\n" << log << std::endl;
		}
	} else {
		glGetProgramiv(shader, GL_LINK_STATUS, &success);
		if (!success) {
			glGetProgramInfoLog(shader, sizeof(log), nullptr, log);
			std::cout << "Shader: LINK ERROR\n" << log << std::endl;
		}
	}
}

#endif
