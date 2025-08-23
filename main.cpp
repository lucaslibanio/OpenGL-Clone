#include "tgaimage.h"
#include "geometry.h"
#include "model.h"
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
constexpr int width  = 800;
constexpr int height = 800;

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

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " obj/model.obj" << std::endl;
        return 1;
    }

    Model model(argv[1]);
    TGAImage framebuffer(width, height, TGAImage::RGB);

    for (int i = 0; i < model.nvertices(); i++) {
        auto [x, y] = proj_ort(model.vertice(i));
        framebuffer.set(x, y, white);
    }

    for (int i = 0; i < model.nfaces(); i++) {
        auto [ax, ay] = proj_ort(model.vertice(i, 0));
        auto [bx, by] = proj_ort(model.vertice(i, 1));
        auto [cx, cy] = proj_ort(model.vertice(i, 2));

        line(ax, ay, bx, by, framebuffer, red);
        line(bx, by, cx, cy, framebuffer, red);
        line(ax, ay, cx, cy, framebuffer, red);
    }


    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}
