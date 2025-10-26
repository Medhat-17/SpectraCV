\
        #pragma once
        #include "image.h"

        namespace cvpp {
        // basic clamp
        inline uint8_t clamp255(int v) {
            if (v < 0) return 0;
            if (v > 255) return 255;
            return static_cast<uint8_t>(v);
        }
        }
