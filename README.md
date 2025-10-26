\
        # cvpp — Minimal C++ Computer Vision Starter Library

        This repo is a small, runnable starting point for a C++ computer vision library.
        It contains:
        - Image class (I/O via stb_image / stb_image_write)
        - Grayscale conversion, Gaussian blur, Sobel edge detector
        - Example demo `cvpp_demo` that runs a pipeline: load -> gray -> blur -> sobel -> save

        ## Build
        ```bash
        mkdir build
        cd build
        cmake ..
        cmake --build .
        ./cvpp_demo ../test.jpg out.png
        ```

        ## Third-party
        This zip does **not** contain the full `stb_image.h` / `stb_image_write.h` files due to size.
        Download them into `third_party/`:

        - https://raw.githubusercontent.com/nothings/stb/master/stb_image.h
        - https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h

        Place both files in `third_party/` before building.

        ## Roadmap
        See the original assistant message for a suggested roadmap: features, tracking, calibration, GPU backends, Python bindings, etc.

