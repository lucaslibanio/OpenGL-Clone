#include "tgaimage.h"
#include "geometry.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <tuple>
#include <utility>

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};
constexpr int width  = 128;
constexpr int height = 128;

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

void triangle(int ax, int ay, int bx, int by, int cx, int cy, TGAImage &framebuffer, TGAColor color) {
    // ay > by > cy
    if (cy > by) { std::swap(cx, bx); std::swap(cy, by); }
    if (cy > ay) { std::swap(cx, ax); std::swap(cy, ay); }
    if (by > ay) { std::swap(bx, ax); std::swap(by, ay); }

    int altura_maior = ay - cy;

    if (cy != by) { 
        int altura_segmento = by - cy;

        // Rasterizar ao mesmo tempo
        for (int y = cy; y <= by; y++) {
            int x1 = cx + (ax - cx) * (y - cy) / altura_maior; // interpolação linear - qual a proporção do x em dada variação de y?
            int x2 = cx + (bx - cx) * (y - cy) / altura_segmento;
            framebuffer.set(x1, y, red);
            framebuffer.set(x2, y, white);
            line(x1, y, x2, y, framebuffer,green); // Ele não fez assim no tutorial e iterou na mão
        } 
    }

    if (by != ay) {
        int altura_segmento = ay - by;

        for (int y = by; y <= ay; y++) {
            int x1 = cx + (ax - cx) * (y - cy) / altura_maior; // continua a partir do ponto do segmento AC com ordenada by
            int x2 = bx + (ax - bx) * (y - by) / altura_segmento;
            line(x1, y, x2, y, framebuffer,green); 
        }

    }

} 

int main(int argc, char** argv) {
    TGAImage framebuffer(width, height, TGAImage::RGB);
    triangle(  7, 45, 35, 100, 45,  60, framebuffer, red);
    triangle(120, 35, 90,   5, 45, 110, framebuffer, white);
    triangle(115, 83, 80,  90, 85, 120, framebuffer, green);
    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}
