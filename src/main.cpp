#include <algorithm>
#include <libbase/configure_working_directory.h>
#include <libimages/image.h>
#include <libimages/image_io.h>
#include <libimages/algorithms/grayscale.h>
#include <libimages/algorithms/threshold_masking.h>
#include <libimages/algorithms/morphology.h>

#include <iostream>

using ll = long long;
using ld = long double;

int main() {
    try {
        configureWorkingDirectory();

        image8u image = load_image("data/image.png");
        
        int H = image.height();
        int W = image.width();
        
        const ll NORM = 1048576;
        std::vector<int> k = {
            1,
            20,
            190,
            1140,
            4845,
            15504,
            38760,
            77520,
            125970,
            167960,
            184756,
            167960,
            125970,
            77520,
            38760,
            15504,
            4845,
            1140,
            190,
            20,
            1
        };

        const int DX = 10, DY = 10;

        image8u tmp(W, H, image.channels());
        #pragma omp parallel for collapse(2)
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                for (int c = 0; c <= 2; ++c) {
                    ll sum = 0;
                    for (int dx = -DX; dx <= DX; dx++) {
                        int ni = std::clamp(i + dx, 0, H - 1);
                        sum += 1ll * k[dx + DX] * image(ni, j, c);
                    }
                    tmp(i, j, c) = std::clamp(int(sum / NORM), 0, 255);
                }
            }
        }

        image8u blur(W, H, image.channels());
        #pragma omp parallel for collapse(2)
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                for (int c = 0; c <= 2; ++c) {
                    ll sum = 0;
                    for (int dy = -DY; dy <= DY; dy++) {
                        int nj = std::clamp(j + dy, 0, W - 1);
                        sum += 1ll * k[dy + DY] * tmp(i, nj, c);
                    }
                    blur(i, j, c) = std::clamp(int(sum / NORM), 0, 255);
                }
            }
        }
        
        image8u image_copy(W, H, image.channels());
        #pragma omp parallel for collapse(2)
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                for (int c = 0; c <= 2; ++c) {
                    image_copy(i, j, c) = std::clamp(2 * image(i, j, c) - blur(i, j, c), 0, 255);
                }
            }
        }

        save_image(image_copy, "copy.jpg");

        image8u image_copy_wb(W, H, 1);
        #pragma omp parallel for collapse(2)
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                int sum = 0;
                for (int c = 0; c <= 2; ++c)
                    sum += image_copy(i, j, c);
                image_copy_wb(i, j, 0) = sum / 3;
            }
        }

        auto grayscale = to_grayscale_float(image_copy);
        auto t = threshold_masking(g, 150);
        save_image(t, "t.jpg");



        return 0;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 2;
    }
}
