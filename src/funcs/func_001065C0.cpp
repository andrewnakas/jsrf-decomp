struct Vector3 {
    float x;
    float y;
    float z;
};

struct Game {
    int func_000127E0(int index);
};

extern Game *data_0022FCE0;

// The marker node: its screen quarter at 0x4C and its screen position at 0x7C.
struct Object_00106390 {
    char unknown_00[0x4c];
    int quarter;
    char unknown_50[0x2c];
    float screen[2];

    void func_001065C0(Vector3 *out);
};

// The marker's place on its player's part of the screen (func_000127E0(0xc) players): one player at a tenth of the
// screen position (y up); two players split the screen top and bottom (each half stretched to full height, the left
// or right half by 0x4C); three or four players in quarters at a fifth (0x4C 0 to 3, the third of three centred).
void Object_00106390::func_001065C0(Vector3 *out)
{
    switch (data_0022FCE0->func_000127E0(0xc)) {
    case 2:
        switch (quarter) {
        case 0:
            out->x = screen[0] * 0.2f;
            break;
        case 1:
            out->x = (screen[0] - 320.0f) * 0.2f;
            break;
        }
        if (screen[1] < 240.0f) {
            out->y = (screen[1] * 2.0f - 240.0f) * -0.1f;
        } else {
            out->y = ((screen[1] - 240.0f) * 2.0f + 240.0f) * -0.1f;
        }
        break;
    case 3:
        switch (quarter) {
        case 0:
            out->x = screen[0] * 0.2f;
            out->y = screen[1] * -0.2f;
            break;
        case 1:
            out->x = (screen[0] - 320.0f) * 0.2f;
            out->y = screen[1] * -0.2f;
            break;
        case 2:
            out->x = (screen[0] - 160.0f) * 0.2f;
            out->y = (screen[1] - 240.0f) * -0.2f;
            break;
        }
        break;
    case 4:
        switch (quarter) {
        case 0:
            out->x = screen[0] * 0.2f;
            out->y = screen[1] * -0.2f;
            break;
        case 1:
            out->x = (screen[0] - 320.0f) * 0.2f;
            out->y = screen[1] * -0.2f;
            break;
        case 2:
            out->x = screen[0] * 0.2f;
            out->y = (screen[1] - 240.0f) * -0.2f;
            break;
        case 3:
            out->x = (screen[0] - 320.0f) * 0.2f;
            out->y = (screen[1] - 240.0f) * -0.2f;
            break;
        }
        break;
    default:
        out->x = screen[0] * 0.1f;
        out->y = screen[1] * -0.1f;
        break;
    }
    out->z = 0.0f;
}
