#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include "model.h"

Model::Model (const std::string filename) {
    std::ifstream in;
    in.open(filename, std::ifstream::in);
    if (in.fail()) {
        std::cerr << "Arquivo de modelo não pôde ser aberto" << std::endl;
        return;
    }

    std::string line;
    while (!in.eof()) {
        std::getline(in, line);
        std::istringstream iss(line.c_str());
        char trash;

        if (!line.compare(0, 2, "v ")) {
            iss >> trash;
            vec3 v;
            for (int i = 0; i < 3; i++) {
                iss >> v[i];
            }
            vertices.push_back(v);
        }
        else if (!line.compare(0, 2, "f ")) {
            int v, t, n; // Nao sei o que sao t e n
            int count = 0;
            iss >> trash;
            
            while (iss >> v >> trash >> t >> trash >> n) {
                count++;
                face_to_vertice.push_back(--v); // 0-indexing
            }
            if (count != 3) {
                std::cerr << "O arquivo não está no formato .obj" << std::endl;
                return;
            }
        }
    }
    std::cerr << "vertices: " << nvertices() << std::endl << "faces: " << nfaces() << std::endl;
}

int Model::nvertices() const {
    return vertices.size();
}

int Model::nfaces() const {
    return face_to_vertice.size()/3;
}

vec3 Model::vertice (const int i_vert) const {
    return vertices[i_vert];
}

vec3 Model::vertice (const int i_face, const int order) const {
    return vertices[face_to_vertice[i_face * 3 + order]];
}


