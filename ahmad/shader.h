#pragma once
#include <glad/glad.h>
#include <string>
#include <iostream>
#include "commom_utils.h" 

class Shader {
public:
    unsigned int ID;
    Shader() : ID(0) 
    {
    }

    bool LoadFromFiles(const std::string& vertPath, const std::string& fragPath) {
        std::string v = ReadFileToString(vertPath);
        std::string f = ReadFileToString(fragPath);
        if (v.empty() || f.empty()) {
            std::cerr << "Failed to read shader files\n";
            return false;
        }
 
        const char* vs = v.c_str();
        const char* fs = f.c_str();
        unsigned int vsId = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vsId, 1, &vs, nullptr);
        glCompileShader(vsId);
        if (!CheckCompile(vsId, "VERTEX")) return false;

        unsigned int fsId = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fsId, 1, &fs, nullptr);
        glCompileShader(fsId);
        if (!CheckCompile(fsId, "FRAGMENT")) return false;

        ID = glCreateProgram();
        glAttachShader(ID, vsId);
        glAttachShader(ID, fsId);
        glLinkProgram(ID);

        int success;
        glGetProgramiv(ID, GL_LINK_STATUS, &success);
        if (!success) {
            char info[1024]; glGetProgramInfoLog(ID, 1024, nullptr, info);
            std::cerr << "Shader Program Linking Error: " << info << std::endl;
            return false;
        }
        glDeleteShader(vsId);
        glDeleteShader(fsId);
        return true;
    }

    void Use() const { glUseProgram(ID); }
    void SetMat4(const char* name, const float* mat) const {
        glUniformMatrix4fv(glGetUniformLocation(ID, name), 1, GL_FALSE, mat);
    }
    void SetVec3(const char* name, float x, float y, float z) const {
        glUniform3f(glGetUniformLocation(ID, name), x, y, z);
    }
private:
    bool CheckCompile(unsigned int shader, const char* type) {
        int success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char info[1024]; glGetShaderInfoLog(shader, 1024, nullptr, info);
            std::cerr << type << " SHADER COMPILATION ERROR: " << info << std::endl;
            return false;
        }
        return true;
    }
};
