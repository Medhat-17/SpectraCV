\
        #include "cvpp/image.h"
        #include "cvpp/filters.h"
        #include <iostream>

        int main(int argc, char** argv) {
            if (argc < 3) {
                std::cerr << "Usage: cvpp_demo input.jpg output.png\n";
                return 1;
            }
            std::string inPath = argv[1];
            std::string outPath = argv[2];

            try {
                auto img = cvpp::Image::load(inPath);
                cvpp::Image gray;
                img.to_grayscale(gray);

                cvpp::Image blurred;
                cvpp::gaussian_blur(gray, blurred, 5, 1.0f);

                cvpp::Image edges;
                cvpp::sobel_edge(blurred, edges);

                edges.save(outPath);
                std::cout << "Saved edges to " << outPath << "\\n";
            } catch (std::exception& e) {
                std::cerr << "Error: " << e.what() << "\\n";
                return 2;
            }
            return 0;
        }
