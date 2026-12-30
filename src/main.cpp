#include <iostream>
#include <fstream>
#include <format>
#include <vector>

struct Pixel {
    int r;
    int g;
    int b;
};

constexpr int WIDTH = 4;
constexpr int HEIGHT = 3;

int write_image(const std::vector<Pixel>& framebuffer) {
    std::ofstream outFile("images/gradient.ppm");

    if (!outFile.is_open()) {
        std::cerr << "Error: could not open the file.\n";
        return 1;
    }

    outFile << "P3\n";
    outFile << std::format("{} {}\n", WIDTH, HEIGHT);
    outFile << "255\n";

    for (int i = 0; i < static_cast<int>(framebuffer.size()); i++) {
        Pixel current_pixel = framebuffer[i];
        outFile << std::format("{} {} {} ", current_pixel.r, current_pixel.g, current_pixel.b);
    }

    return 0;
}

int main() {
    std::vector<Pixel> framebuffer(WIDTH * HEIGHT);

    for (int w = 0; w < WIDTH; w++) {
        for (int h = 0; h < HEIGHT; h++) {
            float r = (w / static_cast<float>(WIDTH - 1)) * 255.0;
            float g = (h / static_cast<float>(HEIGHT - 1)) * 255.0;
            int b = 0;

            Pixel pixel = Pixel{
                static_cast<int>(r), 
                static_cast<int>(g), 
                b
            };

            int index = h * WIDTH + w;
            framebuffer.at(index) = pixel;
        }
    }

    std::cout << framebuffer.size() << std::endl;
    
    int exit_code = write_image(framebuffer);
    if (exit_code != 0) {
        std::cerr << "Error: something went wrong while rendering" << std::endl;
        return 1;
    }

    return 0;
}
