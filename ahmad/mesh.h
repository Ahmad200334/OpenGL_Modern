#pragma once
#include <glad/glad.h>
#include <vector>
#include <glm/glm.hpp>

 struct Mesh 
 {


    unsigned int VAO = 0;
    unsigned int VBO = 0;
    int vertexCount = 0;

     void CreateFromVertices(const std::vector<float>& vertices) {
        if (VAO) return;  
        vertexCount = (int)(vertices.size() / 6);
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
 

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);


        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glBindVertexArray(0);
    }

    void Draw() const {
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
        glBindVertexArray(0);
    }
};


 static Mesh CreateCubeMesh()
 {
   
     Mesh m;

    std::vector<float> v = {

        -0.5f,-0.5f,-0.5f,  0.0f,0.0f,-1.0f,
         0.5f, 0.5f,-0.5f,  0.0f,0.0f,-1.0f,
         0.5f,-0.5f,-0.5f,  0.0f,0.0f,-1.0f,
         0.5f, 0.5f,-0.5f,  0.0f,0.0f,-1.0f,
        -0.5f,-0.5f,-0.5f,  0.0f,0.0f,-1.0f,
        -0.5f, 0.5f,-0.5f,  0.0f,0.0f,-1.0f,

        -0.5f,-0.5f, 0.5f,  0.0f,0.0f,1.0f,
         0.5f,-0.5f, 0.5f,  0.0f,0.0f,1.0f,
         0.5f, 0.5f, 0.5f,  0.0f,0.0f,1.0f,
         0.5f, 0.5f, 0.5f,  0.0f,0.0f,1.0f,
        -0.5f, 0.5f, 0.5f,  0.0f,0.0f,1.0f,
        -0.5f,-0.5f, 0.5f,  0.0f,0.0f,1.0f,

        -0.5f, 0.5f, 0.5f, -1.0f,0.0f,0.0f,
        -0.5f, 0.5f,-0.5f, -1.0f,0.0f,0.0f,
        -0.5f,-0.5f,-0.5f, -1.0f,0.0f,0.0f,
        -0.5f,-0.5f,-0.5f, -1.0f,0.0f,0.0f,
        -0.5f,-0.5f, 0.5f, -1.0f,0.0f,0.0f,
        -0.5f, 0.5f, 0.5f, -1.0f,0.0f,0.0f,

        0.5f, 0.5f, 0.5f,  1.0f,0.0f,0.0f,
         0.5f,-0.5f,-0.5f,  1.0f,0.0f,0.0f,
         0.5f, 0.5f,-0.5f,  1.0f,0.0f,0.0f,
         0.5f,-0.5f,-0.5f,  1.0f,0.0f,0.0f,
         0.5f, 0.5f, 0.5f,  1.0f,0.0f,0.0f,
         0.5f,-0.5f, 0.5f,  1.0f,0.0f,0.0f,


         -0.5f,-0.5f,-0.5f,  0.0f,-1.0f,0.0f,
          0.5f,-0.5f,-0.5f,  0.0f,-1.0f,0.0f,
          0.5f,-0.5f, 0.5f,  0.0f,-1.0f,0.0f,
          0.5f,-0.5f, 0.5f,  0.0f,-1.0f,0.0f,
         -0.5f,-0.5f, 0.5f,  0.0f,-1.0f,0.0f,
         -0.5f,-0.5f,-0.5f,  0.0f,-1.0f,0.0f,


         -0.5f, 0.5f,-0.5f,  0.0f,1.0f,0.0f,
          0.5f, 0.5f, 0.5f,  0.0f,1.0f,0.0f,
          0.5f, 0.5f,-0.5f,  0.0f,1.0f,0.0f,
          0.5f, 0.5f, 0.5f,  0.0f,1.0f,0.0f,
         -0.5f, 0.5f,-0.5f,  0.0f,1.0f,0.0f,
         -0.5f, 0.5f, 0.5f,  0.0f,1.0f,0.0f
    };
    m.CreateFromVertices(v);
    return m;
}

static Mesh CreatePyramidMesh()
{
    Mesh m;

    std::vector<float> v = {

        -0.5f,0.0f,-0.5f,  0.0f,-1.0f,0.0f,
         0.5f,0.0f,-0.5f,  0.0f,-1.0f,0.0f,
         0.5f,0.0f, 0.5f,  0.0f,-1.0f,0.0f,
         0.5f,0.0f, 0.5f,  0.0f,-1.0f,0.0f,
        -0.5f,0.0f, 0.5f,  0.0f,-1.0f,0.0f,
        -0.5f,0.0f,-0.5f,  0.0f,-1.0f,0.0f,

        -0.5f,0.0f,-0.5f,  -0.8944f,0.4472f,0.0f,
         0.0f,1.0f,0.0f,   -0.8944f,0.4472f,0.0f,
        -0.5f,0.0f, 0.5f,  -0.8944f,0.4472f,0.0f,


        -0.5f,0.0f,0.5f,   0.0f,0.4472f,0.8944f,
         0.0f,1.0f,0.0f,   0.0f,0.4472f,0.8944f,
         0.5f,0.0f,0.5f,   0.0f,0.4472f,0.8944f,

         0.5f,0.0f,0.5f,   0.8944f,0.4472f,0.0f,
          0.0f,1.0f,0.0f,   0.8944f,0.4472f,0.0f,
          0.5f,0.0f,-0.5f,  0.8944f,0.4472f,0.0f,

          0.5f,0.0f,-0.5f,  0.0f,0.4472f,-0.8944f,
           0.0f,1.0f,0.0f,   0.0f,0.4472f,-0.8944f,
          -0.5f,0.0f,-0.5f,  0.0f,0.4472f,-0.8944f
    };
    m.CreateFromVertices(v);
    return m;
}


static Mesh CreateSphereMesh(int latSegments = 16, int lonSegments = 16) 
{

    Mesh m;
    std::vector<float> verts;
    for (int y = 0; y < latSegments; ++y) {
        for (int x = 0; x < lonSegments; ++x) {
            float x0 = (float)x / lonSegments;
            float y0 = (float)y / latSegments;
            float x1 = (float)(x + 1) / lonSegments;
            float y1 = (float)(y + 1) / latSegments;


            auto vertex = [&](float u, float v)->glm::vec3 {
                float theta = u * 2.0f * 3.14159265359f;
                float phi = v * 3.14159265359f;
                float sx = sin(phi) * cos(theta);
                float sy = cos(phi);
                float sz = sin(phi) * sin(theta);
                return glm::vec3(sx, sy, sz);
                };

            glm::vec3 p0 = vertex(x0, y0);
            glm::vec3 p1 = vertex(x1, y0);
            glm::vec3 p2 = vertex(x1, y1);
            glm::vec3 p3 = vertex(x0, y1);


            auto push = [&](const glm::vec3& p) {
                verts.push_back(p.x); verts.push_back(p.y); verts.push_back(p.z);
                verts.push_back(p.x); verts.push_back(p.y); verts.push_back(p.z); 
                };
            push(p0); push(p1); push(p2);
            push(p2); push(p3); push(p0);
        }
    }
    m.CreateFromVertices(verts);



    return m;
}
