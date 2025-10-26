\
        #pragma once
        #include "image.h"
        #include <vector>

        namespace cvpp {
        using Kernel = std::vector<float>;

        // Apply 2D convolution (single-channel float kernel) on grayscale image
        void convolve_gray(const Image& in, Image& out, const Kernel& kernel, int kW, int kH, int anchorX=0, int anchorY=0);

        // Gaussian kernel helper
        Kernel gaussian_kernel(int ksize, float sigma);

        // Simple filters
        void gaussian_blur(const Image& in, Image& out, int ksize, float sigma);
        void sobel_edge(const Image& in, Image& out); // output single-channel magnitude [0..255]
        }
