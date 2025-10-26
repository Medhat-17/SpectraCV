\
        #pragma once
        #include <string>
        #include <vector>
        #include <cstdint>

        namespace cvpp {

        struct Image {
            int width = 0;
            int height = 0;
            int channels = 0; // 1 = gray, 3 = rgb
            std::vector<uint8_t> data; // row-major [r,g,b, r,g,b, ...]

            Image() = default;
            Image(int w, int h, int c);
            uint8_t& at(int x, int y, int c);
            const uint8_t& at(int x, int y, int c) const;
            bool empty() const;

            // helpers
            void to_grayscale(Image& out) const; // out must be allocated or replaced
            void save(const std::string& path) const;
            static Image load(const std::string& path);
        };
        } // namespace cvpp
