#pragma once
#include <string>
#include <unordered_map>
#include <GLES2/gl2.h>

class Shader {
public:
    Shader();
    Shader(const std::string& vertexSrc, const std::string& fragmentSrc);
    ~Shader();

    void Use() const;
    void SetBool(const std::string& name, bool value) const;
    void SetInt(const std::string& name, int value) const;
    void SetFloat(const std::string& name, float value) const;
    void SetVec3(const std::string& name, float x, float y, float z) const;
    void SetVec4(const std::string& name, float x, float y, float z, float w) const;
    void SetMat4(const std::string& name, const float* mat) const;

    GLuint GetProgram() const { return program_; }

    static std::string LoadFile(const std::string& filepath);

private:
    GLuint program_ = 0;
    mutable std::unordered_map<std::string, GLint> uniformCache_;

    GLint GetUniformLocation(const std::string& name) const;
    void Compile();
};
