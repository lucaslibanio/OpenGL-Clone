#pragma once
#include "geometry.h"
#include <vector>

class Model {
    std::vector<vec3> vertices;
    std::vector<int> face_to_vertice;
    public:
        Model(const std::string filename);
        int nvertices() const;
        int nfaces() const;
        vec3 vertice (const int i_vert) const; // Acesso com indice de vertice
        vec3 vertice (const int i_face, const int order) const; // Acesso com numero de face
};
