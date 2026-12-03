struct Object_00120420 {
    char unknown_0000[0x1c0];
    int step;
    char unknown_01c4[0x8];
    int value_1cc;
    char unknown_01d0[0x58];
    int across;
    int across_held;
    int down;
    int down_held;
    char unknown_0238[0xee8];
    unsigned int up_frames;
    unsigned int down_frames;
    unsigned int left_frames;
    unsigned int right_frames;

    void func_00126E20();
};

extern float data_00251EF4;
extern float data_00251EF8;
extern float data_00251F18;

// Turns the stick into menu steps: +0x228/+0x230 get -1, 0 or 1 for the x and y axes once per push (+0x22c/+0x234
// flag a step already taken). In mode 8 or at step 4 the x axis repeats after 25 frames held (every 10 or 20
// frames after); the y axis always repeats that way (every 10 frames). With the stick under 0.5 everything clears.
void Object_00120420::func_00126E20()
{
    if (data_00251F18 < 0.5f) {
        across = 0;
        across_held = 0;
        down = 0;
        down_held = 0;
        left_frames = 0;
        right_frames = 0;
        return;
    }
    if (value_1cc != 8 && step != 4) {
        float x = data_00251EF4;
        if (across_held == 0) {
            if (x >= 0.5f) {
                across = 1;
                across_held = 1;
            }
            if (x < -0.5f) {
                across = -1;
                across_held = 1;
            }
        } else {
            across = 0;
        }
    } else {
        float x = data_00251EF4;
        unsigned int repeat = value_1cc == 8 ? 10 : 20;
        if (x < -0.5) {
            left_frames++;
        } else {
            left_frames = 0;
        }
        if (x >= 0.5) {
            right_frames++;
        } else {
            right_frames = 0;
        }
        if (across_held != 0 && left_frames <= 25 && right_frames <= 25) {
            across = 0;
        } else {
            if (x >= 0.5f || right_frames > 25) {
                if (right_frames > 25) {
                    right_frames = repeat;
                }
                across = 1;
                across_held = 1;
            }
            if (x < -0.5f || left_frames > 25) {
                if (left_frames > 25) {
                    left_frames = repeat;
                }
                across = -1;
                across_held = 1;
            }
        }
    }
    float y = data_00251EF8;
    if (y < -0.5) {
        up_frames++;
    } else {
        up_frames = 0;
    }
    if (y >= 0.5) {
        down_frames++;
    } else {
        down_frames = 0;
    }
    if (down_held != 0 && up_frames <= 25 && down_frames <= 25) {
        down = 0;
        return;
    }
    if (y >= 0.5f || down_frames > 25) {
        if (down_frames > 25) {
            down_frames = 10;
        }
        down = -1;
        down_held = 1;
    }
    if (y < -0.5f || up_frames > 25) {
        if (up_frames > 25) {
            up_frames = 10;
        }
        down = 1;
        down_held = 1;
    }
}
