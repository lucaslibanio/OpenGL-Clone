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
constexpr int width  = 300;
constexpr int height = 300;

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

void triangle(int ax, int ay, int az, int bx, int by, int bz, int cx, int cy, int cz, TGAImage &framebuffer) {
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
            unsigned char red = static_cast<unsigned char>(alpha * az);
            unsigned char blue = static_cast<unsigned char>(beta * bz);
            unsigned char green = static_cast<unsigned char>(gamma * cz);
            framebuffer.set(x, y, {red, green, blue});
        }
} 

int main(int argc, char** argv) {
    TGAImage framebuffer(width, height, TGAImage::RGB);
    
    int ax = 50, ay = 50, az = 255;
    int bx = 250, by = 50, bz = 255;
    int cx = 150, cy = 250, cz = 255;
    int ax2 = 75, ay2 = 63, az2 = 0;
    int bx2 = 225, by2 = 63, bz2 = 0;
    int cx2 = 150, cy2 = 225, cz2 = 0;

    triangle(ax, ay, az, bx, by, bz, cx, cy, cz, framebuffer);
    triangle(ax2, ay2, az2, bx2, by2, bz2, cx2, cy2, cz2, framebuffer);

    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}
