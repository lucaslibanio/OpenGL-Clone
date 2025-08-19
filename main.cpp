#include "tgaimage.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <utility>

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};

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

int main(int argc, char** argv) {
    constexpr int width  = 64;
    constexpr int height = 64;
    TGAImage framebuffer(width, height, TGAImage::RGB);

    std::srand(std::time({}));
    for (int i = 0; i < (1 << 24); i++) {
        int ax = rand()%width, ay = rand()%height;
        int bx = rand()%width, by = rand()%height;
        line(ax, ay, bx, by, framebuffer, {rand()%255, rand()%255, rand()%255, rand()%255});
    }
 

    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}
