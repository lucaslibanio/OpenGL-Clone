#include "tgaimage.h"
#include "geometry.h"
#include "model.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <tuple>
#include <utility>

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};
constexpr int width  = 1080;
constexpr int height = 1080;

void line (int ax, int ay, int bx, int by, TGAImage& framebuffer, TGAColor color) {

    bool steep = std::abs(ax - bx) < std::abs(ay - by);

    // Transposição da imagem
    if (steep) {
        std::swap(ax, ay);
        std::swap(bx, by);
    }

    // Começar da direita pra esquerda
    if (ax > bx) {
        std::swap(ax, bx);
        std::swap(ay, by);
    }

    float y = ay;
    for (int x = ax; x <= bx; x++) {
        float t = (x - ax) / static_cast<float>(bx - ax);
        if (steep) // Arruma transposição
            framebuffer.set(y, x, color); 
        else
            framebuffer.set(x, y, color);
        y += (by - ay) / static_cast<float>(bx - ax);
    }
}

std::tuple<float, float> proj_ort (vec3 v) {
    return { (v[0] + 1) * width/2 , (v[1] + 1) * height/2 };
}

double signed_triangle_area(int ax, int ay, int bx, int by, int cx, int cy) {
    return 0.5 *((by-ay)*(bx+ax) + (cy-by)*(cx+bx) + (ay-cy)*(ax+cx));
}

void triangle(int ax, int ay, int bx, int by, int cx, int cy, TGAImage &framebuffer, TGAColor color) {
    int bbminx = std::min(std::min(ax, bx), cx);
    int bbminy = std::min(std::min(ay, by), cy);
    int bbmaxx = std::max(std::max(ax, bx), cx);
    int bbmaxy = std::max(std::max(ay, by), cy);

    double total_area = signed_triangle_area(ax, ay, bx, by, cx, cy);
    if (total_area < 1) return; // backface culling (?) + discarding triangles that cover less than a pixel

#pragma omp parallel for
    for (int x = bbminx; x <= bbmaxx; x++) 
        for (int y = bbminy; y <= bbmaxy; y++) {
            double alpha = signed_triangle_area(x, y, bx, by, cx, cy) / total_area;
            double beta = signed_triangle_area(x, y, cx, cy, ax, ay) / total_area;
            double gamma = signed_triangle_area(x, y, ax, ay, bx, by) / total_area;
            if (alpha < 0 || beta < 0 || gamma < 0) continue;
            framebuffer.set(x, y, color);
        }
} 

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " obj/file.obj";
    }

    TGAImage framebuffer(width, height, TGAImage::RGB);
    Model model(argv[1]);

    for (int i = 0; i < model.nfaces(); i++) {
        auto [ax, ay] = proj_ort(model.vertice(i, 0));
        auto [bx, by] = proj_ort(model.vertice(i, 1));
        auto [cx, cy] = proj_ort(model.vertice(i, 2));
        TGAColor random;
        for (int c = 0; c < 3; c++) random[c] = std::rand() % 255;
        triangle(ax, ay, bx, by, cx, cy, framebuffer, random);
    }
    

    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}
