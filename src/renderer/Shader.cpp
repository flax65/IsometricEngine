#include "renderer/Shader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

Shader::Shader() {}

Shader::Shader(const std::string& vertexSrc, const std::string& fragmentSrc)
    : program_(glCreateProgram()) {
    Compile();

    // Upload sources
    const char* vsrc = vertexSrc.c_str();
    const char* fsrc = fragmentSrc.c_str();

    // Vertex shader
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vsrc, nullptr);
    glCompileShader(vs);

    GLint success;
    glGetShaderiv(vs, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512];
        glGetShaderInfoLog(vs, 512, nullptr, info);
        std::cerr << "Vertex shader compile error: " << info << std::endl;
    }

    // Fragment shader
    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fsrc, nullptr);
    glCompileShader(fs);

    glGetShaderiv(fs, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info[512];
        glGetShaderInfoLog(fs, 512, nullptr, info);
        std::cerr << "Fragment shader compile error: " << info << std::endl;
    }

    glAttachShader(program_, vs);
    glAttachShader(program_, fs);
    glLinkProgram(program_);

    glGetProgramiv(program_, GL_LINK_STATUS, &success);
    if (!success) {
        char info[512];
        glGetProgramInfoLog(program_, 512, nullptr, info);
        std::cerr << "Program link error: " << info << std::endl;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
}

Shader::~Shader() {
    if (program_) {
        glDeleteProgram(program_);
    }
}

void Shader::Use() const {
    glUseProgram(program_);
}

void Shader::SetBool(const std::string& name, bool value) const {
    SetInt(name, static_cast<int>(value));
}

void Shader::SetInt(const std::string& name, int value) const {
    GLint loc = GetUniformLocation(name);
    glUniform1i(loc, value);
}

void Shader::SetFloat(const std::string& name, float value) const {
    GLint loc = GetUniformLocation(name);
    glUniform1f(loc, value);
}

void Shader::SetVec3(const std::string& name, float x, float y, float z) const {
    GLint loc = GetUniformLocation(name);
    glUniform3f(loc, x, y, z);
}

void Shader::SetVec4(const std::string& name, float x, float y, float z, float w) const {
    GLint loc = GetUniformLocation(name);
    glUniform4f(loc, x, y, z, w);
}

void Shader::SetMat4(const std::string& name, const float* mat) const {
    GLint loc = GetUniformLocation(name);
    glUniformMatrix4fv(loc, 1, GL_FALSE, mat);
}

GLint Shader::GetUniformLocation(const std::string& name) const {
    auto it = uniformCache_.find(name);
    if (it == uniformCache_.end()) {
        GLint loc = glGetUniformLocation(program_, name.c_str());
        if (loc == -1) {
            std::cerr << "Warning: uniform '" << name << "' not found in shader" << std::endl;
        }
        uniformCache_.emplace(name, loc);
        return loc;
    }
    return it->second;
}

std::string Shader::LoadFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open shader file: " + filepath);
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

void Shader::Compile() {
    // This is called during construction before shaders are attached
}
