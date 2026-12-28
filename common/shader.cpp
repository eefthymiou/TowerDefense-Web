#include "gl.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#ifdef __EMSCRIPTEN__
#include <regex>
#endif
using namespace std;

#include "shader.h"

void compileShader(GLuint& shaderID, const char* file) {
    // read shader code from the file
    std::string shaderCode;
    std::ifstream shaderStream(file, std::ios::in);
    if (shaderStream.is_open()) {
        std::string Line = "";
        while (getline(shaderStream, Line)) {
            shaderCode += Line + "\n";
        }
        shaderStream.close();
    } else {
        throw runtime_error(string("Can't open shader file: ") + file);
    }

#ifdef __EMSCRIPTEN__
    const std::string desktopVersion = "#version 330 core";
    const size_t versionPosition = shaderCode.find(desktopVersion);
    if (versionPosition != std::string::npos) {
        shaderCode.replace(
            versionPosition,
            desktopVersion.length(),
            "#version 300 es\nprecision highp float;\nprecision highp int;");
    }
    static const std::regex floatSuffix(
        R"((\d+(?:\.\d*)?|\.\d+)([eE][+-]?\d+)?f\b)");
    shaderCode = std::regex_replace(shaderCode, floatSuffix, "$1$2");
    static const std::regex integerPointSize(R"(gl_PointSize\s*=\s*(\d+)\s*;)");
    shaderCode = std::regex_replace(shaderCode, integerPointSize, "gl_PointSize = $1.0;");
#endif

    GLint result = GL_FALSE;
    int infoLogLength;

    // compile Vertex Shader
    cout << "Compiling shader: " << file << endl;
    char const* sourcePointer = shaderCode.c_str();
    glShaderSource(shaderID, 1, &sourcePointer, NULL);
    glCompileShader(shaderID);

    // check Vertex Shader
    glGetShaderiv(shaderID, GL_COMPILE_STATUS, &result);
    glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
        std::vector<char> shaderErrorMessage(infoLogLength + 1);
        glGetShaderInfoLog(shaderID, infoLogLength, NULL, &shaderErrorMessage[0]);
        cout << &shaderErrorMessage[0] << endl;
    }
    if (result == GL_FALSE) {
        throw runtime_error(string("Failed to compile shader: ") + file);
    }
}

GLuint loadShaders(const char* vertexFilePath,
                   const char* fragmentFilePath,
                   const char* geometryFilePath) {
    // Create the shaders
    GLuint vertexShaderID = glCreateShader(GL_VERTEX_SHADER);
    compileShader(vertexShaderID, vertexFilePath);

    GLuint fragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);
    compileShader(fragmentShaderID, fragmentFilePath);

    GLuint geometryShaderID = 0;
    if (geometryFilePath) {
#ifdef __EMSCRIPTEN__
        throw runtime_error("Geometry shaders are not supported in WebGL 2");
#else
        geometryShaderID = glCreateShader(GL_GEOMETRY_SHADER);
        compileShader(geometryShaderID, geometryFilePath);
#endif
    }

    // Link the program
    cout << "Linking shaders... " << endl;
    GLuint programID = glCreateProgram();
    glAttachShader(programID, vertexShaderID);
    if (geometryFilePath)
        glAttachShader(programID, geometryShaderID);
    glAttachShader(programID, fragmentShaderID);
    glLinkProgram(programID);

    // Check the program
    GLint result = GL_FALSE;
    int infoLogLength;
    glGetProgramiv(programID, GL_LINK_STATUS, &result);
    glGetProgramiv(programID, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
        std::vector<char> programErrorMessage(infoLogLength + 1);
        glGetProgramInfoLog(programID, infoLogLength, NULL, &programErrorMessage[0]);
        cout << &programErrorMessage[0] << endl;
    }
    if (result == GL_FALSE) {
        throw runtime_error("Failed to link shader program");
    }

    glDetachShader(programID, vertexShaderID);
    glDeleteShader(vertexShaderID);

    if (geometryFilePath) {
        glDetachShader(programID, geometryShaderID);
        glDeleteShader(geometryShaderID);
    }

    glDetachShader(programID, fragmentShaderID);
    glDeleteShader(fragmentShaderID);

    cout << "Shader program complete." << endl;

    return programID;
}