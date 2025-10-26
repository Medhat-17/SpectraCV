\
        #define STB_IMAGE_IMPLEMENTATION
        #define STB_IMAGE_WRITE_IMPLEMENTATION
        #include "stb_image.h"
        #include "stb_image_write.h"

        #include "cvpp/image.h"
        #include "cvpp/ops.h"
        #include <stdexcept>
        #include <cstring>

        namespace cvpp {

        Image::Image(int w, int h, int c) : width(w), height(h), channels(c) {
            data.resize((size_t)w * h * c);
        }

        uint8_t& Image::at(int x, int y, int c) {
            return data[(y * width + x) * channels + c];
        }
        const uint8_t& Image::at(int x, int y, int c) const {
            return data[(y * width + x) * channels + c];
        }
        bool Image::empty() const { return data.empty(); }

        void Image::to_grayscale(Image& out) const {
            out.width = width; out.height = height; out.channels = 1;
            out.data.resize((size_t)width * height * 1);
            if (channels == 1) {
                out.data = data;
                return;
            }
            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {
                    int r = at(x,y,0);
                    int g = at(x,y,1);
                    int b = at(x,y,2);
                    int gray = static_cast<int>(0.299f*r + 0.587f*g + 0.114f*b);
                    out.at(x,y,0) = clamp255(gray);
                }
            }
        }

        void Image::save(const std::string& path) const {
            int success = 0;
            if (channels == 1) {
                success = stbi_write_png(path.c_str(), width, height, 1, data.data(), width);
            } else if (channels == 3) {
                success = stbi_write_png(path.c_str(), width, height, 3, data.data(), width*3);
            } else {
                throw std::runtime_error("Unsupported channel count for save");
            }
            if (!success) throw std::runtime_error("Failed to write image");
        }

        Image Image::load(const std::string& path) {
            Image out;
            int w,h,n;
            unsigned char* pixels = stbi_load(path.c_str(), &w, &h, &n, 0);
            if (!pixels) throw std::runtime_error("Failed to load image: " + path);
            out.width = w; out.height = h; out.channels = n;
            out.data.assign(pixels, pixels + (size_t)w*h*n);
            stbi_image_free(pixels);
            return out;
        }

        } // namespace cvpp
