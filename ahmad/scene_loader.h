#pragma once
#include <vector>
#include <string>
#include <glm/glm.hpp>
#include "mesh.h"

//    RapidJSON ماخود من موقع
#include <rapidjson/document.h>
#include <rapidjson/filereadstream.h>
#include <cstdio>

struct SceneInstance {
    Mesh* mesh; 
    glm::vec3 position;
    glm::vec3 rotation;  
    glm::vec3 scale;
    glm::vec3 color;
};

//    RapidJSON ملاحظة : ماخود من موقع 

static bool LoadSceneFromJSON(const std::string& path, std::vector<SceneInstance>& outInstances,
    Mesh& cube, Mesh& pyramid, Mesh& sphere)
{
    FILE* fp = nullptr;
    errno_t err = fopen_s(&fp, path.c_str(), "rb");
    if (err != 0 || !fp) {
        fprintf(stderr, "Failed to open scene file: %s\n", path.c_str());
        return false;
    }
 

    char readBuffer[65536];
    rapidjson::FileReadStream is(fp, readBuffer, sizeof(readBuffer));
    rapidjson::Document doc;
    doc.ParseStream(is);
    fclose(fp);

    if (!doc.IsArray()) {
        fprintf(stderr, "Scene JSON must be an array\n");
        return false;
    }

    for (auto& v : doc.GetArray()) {
        SceneInstance inst;
        int type = 1;
        if (v.HasMember("type") && v["type"].IsInt()) type = v["type"].GetInt();
         if (type == 1) inst.mesh = &cube;
        else if (type == 2) inst.mesh = &pyramid;
 
        else inst.mesh = &sphere;

        auto readVec3 = [&](const char* name, glm::vec3& out, const glm::vec3& def) {
            if (v.HasMember(name) && v[name].IsArray()) {
                auto arr = v[name].GetArray();
                out.x = arr.Size() > 0 ? arr[0].GetFloat() : def.x;
                out.y = arr.Size() > 1 ? arr[1].GetFloat() : def.y;
                out.z = arr.Size() > 2 ? arr[2].GetFloat() : def.z;
            }
            else out = def;
            };

        readVec3("position", inst.position, glm::vec3(0.0f));
        readVec3("rotation", inst.rotation, glm::vec3(0.0f));  
        readVec3("scale", inst.scale, glm::vec3(1.0f));
        readVec3("color", inst.color, glm::vec3(1.0f));

        outInstances.push_back(inst);
    }
    return true;
}
