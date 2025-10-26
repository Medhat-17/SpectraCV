\
        #include "cvpp/filters.h"
        #include "cvpp/ops.h"
        #include <cmath>
        #include <cstring>
        #ifndef M_PI
        #define M_PI 3.14159265358979323846
        #endif

        namespace cvpp {

        void convolve_gray(const Image& in, Image& out, const Kernel& kernel, int kW, int kH, int anchorX, int anchorY) {
            if (in.channels != 1) throw std::runtime_error("convolve_gray expects 1-channel image");
            out.width = in.width; out.height = in.height; out.channels = 1;
            out.data.assign((size_t)in.width * in.height, 0);

            int halfW = kW / 2;
            int halfH = kH / 2;
            for (int y = 0; y < in.height; ++y) {
                for (int x = 0; x < in.width; ++x) {
                    float sum = 0.0f;
                    for (int ky = 0; ky < kH; ++ky) {
                        int iy = y + ky - halfH;
                        if (iy < 0 || iy >= in.height) continue;
                        for (int kx = 0; kx < kW; ++kx) {
                            int ix = x + kx - halfW;
                            if (ix < 0 || ix >= in.width) continue;
                            float kval = kernel[ky * kW + kx];
                            sum += kval * in.at(ix, iy, 0);
                        }
                    }
                    out.at(x,y,0) = clamp255(static_cast<int>(std::round(sum)));
                }
            }
        }

        Kernel gaussian_kernel(int ksize, float sigma) {
            Kernel k(ksize * ksize);
            int half = ksize / 2;
            float sum = 0.f;
            float s2 = 2.0f * sigma * sigma;
            for (int y = -half; y <= half; ++y) {
                for (int x = -half; x <= half; ++x) {
                    float v = std::exp(-(x*x + y*y) / s2) / (M_PI * s2);
                    k[(y+half)*ksize + (x+half)] = v;
                    sum += v;
                }
            }
            for (auto &val : k) val /= sum;
            return k;
        }

        void gaussian_blur(const Image& in, Image& out, int ksize, float sigma) {
            if (in.channels != 1) throw std::runtime_error("gaussian_blur expects 1-channel image");
            Kernel k = gaussian_kernel(ksize, sigma);
            convolve_gray(in, out, k, ksize, ksize);
        }

        void sobel_edge(const Image& in, Image& out) {
            if (in.channels != 1) throw std::runtime_error("sobel_edge expects 1-channel image");
            Image gx, gy;

            Kernel kx = {-1,0,1, -2,0,2, -1,0,1};
            Kernel ky = {-1,-2,-1, 0,0,0, 1,2,1};

            convolve_gray(in, gx, kx, 3, 3);
            convolve_gray(in, gy, ky, 3, 3);

            out.width = in.width; out.height = in.height; out.channels = 1;
            out.data.resize((size_t)in.width * in.height);

            for (int y = 0; y < in.height; ++y) {
                for (int x = 0; x < in.width; ++x) {
                    int v1 = gx.at(x,y,0);
                    int v2 = gy.at(x,y,0);
                    int mag = static_cast<int>(std::sqrt((float)v1*v1 + (float)v2*v2));
                    out.at(x,y,0) = clamp255(mag);
                }
            }
        }
        } // namespace cvpp
