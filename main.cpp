#include "tgaimage.h"
#include "geometry.h"
#include "model.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <tuple>

constexpr int width  = 800;
constexpr int height = 800;

std::tuple<int, int, int> proj_ort (vec3 v) {
    return { (v.x + 1.) * width/2 , 
             (v.y + 1.) * height/2, 
             (v.z + 1.) * 255./2   };
}

double signed_triangle_area(int ax, int ay, int bx, int by, int cx, int cy) {
    return 0.5 *((by-ay)*(bx+ax) + (cy-by)*(cx+bx) + (ay-cy)*(ax+cx));
}

void triangle(int ax, int ay, int az, int bx, int by, int bz, int cx, int cy, int cz, TGAImage &framebuffer, TGAImage &zbuffer, TGAColor color) {
    int bbminx = std::min(std::min(ax, bx), cx);
    int bbminy = std::min(std::min(ay, by), cy);
    int bbmaxx = std::max(std::max(ax, bx), cx);
    int bbmaxy = std::max(std::max(ay, by), cy);

    double total_area = signed_triangle_area(ax, ay, bx, by, cx, cy);
    if (total_area < 1) return; // backface culling (?) + discarding triangles that cover less than a pixel

#pragma omp parallel for
    for (int x = bbminx; x <= bbmaxx; x++) {
        for (int y = bbminy; y <= bbmaxy; y++) {
            double alpha = signed_triangle_area(x, y, bx, by, cx, cy) / total_area;
            double beta = signed_triangle_area(x, y, cx, cy, ax, ay) / total_area;
            double gamma = signed_triangle_area(x, y, ax, ay, bx, by) / total_area;
            if (alpha < 0 || beta < 0 || gamma < 0) continue;
            unsigned char z = static_cast<unsigned char>(alpha * az + beta * bz + gamma * cz);
            if (z <= zbuffer.get(x, y)[0]) continue; // Se o z for menor que a cor do pixel no zbuffer, quer dizer que tem algo em cima
            zbuffer.set(x, y, {z});
            framebuffer.set(x, y, color);
        }
    }
} 

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " obj/file.obj" << std::endl;
        return 1;
    }

    TGAImage framebuffer(width, height, TGAImage::RGB);
    TGAImage zbuffer(width, height, TGAImage::GRAYSCALE);
    Model model(argv[1]);

    for (int i = 0; i < model.nfaces(); i++) {
        auto [ax, ay, az] = proj_ort(model.vertice(i, 0));
        auto [bx, by, bz] = proj_ort(model.vertice(i, 1));
        auto [cx, cy, cz] = proj_ort(model.vertice(i, 2));
        TGAColor rnd;
        for (int j = 0; j < 3; j++) rnd[j] = std::rand()%255;
        triangle(ax, ay, az, bx, by, bz, cx, cy, cz, framebuffer, zbuffer, rnd);
    }

    framebuffer.write_tga_file("framebuffer.tga");
    zbuffer.write_tga_file("zbuffer.tga");
    return 0;
}
