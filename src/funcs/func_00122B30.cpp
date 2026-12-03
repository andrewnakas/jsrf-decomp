// A placed piece (0x30 bytes, the table at +0xdb4): its size, its offsets and turn at +0xc, its stretch along each
// axis and its scale.
struct Piece_00122B30 {
    float width;
    float height;
    char unknown_08[4];
    int x;
    int y;
    int angle;
    float stretchX;
    float stretchY;
    float scale;
    char unknown_24[0xc];
};

struct Object_00120420 {
    char unknown_0000[0x1dc];
    unsigned int layout;
    char unknown_01e0[0xbc4];
    int choice;
    char unknown_0da8[0xc];
    Piece_00122B30 pieces[15];

    void func_00122B30();
};

extern unsigned int data_00251EE4;
extern float data_00251EF4;
extern float data_00251EF8;
extern float data_00251F18;

// Buttons 0x200 and 0x100 grow and shrink the scale of the chosen piece (+0xda4), or of all fifteen when none is
// chosen, by 0.01 within 0.5..5; the stick (strength 0.2 or more, 0.01 per unit for layouts 0 and 1, else 0.005)
// stretches it within 0.1..5, and with no piece chosen also resizes every piece by the change of its stretch.
void Object_00120420::func_00122B30()
{
    float step = 0.0f;
    if (data_00251EE4 & 0x200) {
        step = 0.01f;
    } else if (data_00251EE4 & 0x100) {
        step = -0.01f;
    }
    int i;
    if (choice < 0) {
        for (i = 0; i < 15; i++) {
            float scale = pieces[i].scale + step;
            pieces[i].scale = scale;
            if (scale < 0.5f) {
                pieces[i].scale = 0.5f;
            } else if (scale > 5.0f) {
                pieces[i].scale = 5.0f;
            }
        }
    } else {
        pieces[choice].scale += step;
        if (pieces[choice].scale < 0.5f) {
            pieces[choice].scale = 0.5f;
        }
        if (pieces[choice].scale > 5.0f) {
            pieces[choice].scale = 5.0f;
        }
    }
    if (data_00251F18 < 0.2) {
        return;
    }
    float dx = data_00251EF4;
    float dy = -data_00251EF8;
    if (layout <= 1) {
        dx *= 0.01f;
        dy *= 0.01f;
    } else {
        dx *= 0.005f;
        dy *= 0.005f;
    }
    if (choice < 0) {
        for (i = 0; i < 15; i++) {
            float oldX = pieces[i].stretchX;
            float oldY = pieces[i].stretchY;
            pieces[i].stretchX += dx;
            float newY = pieces[i].stretchY + dy;
            pieces[i].stretchY = newY;
            if (pieces[i].stretchX < 0.1f) {
                pieces[i].stretchX = 0.1f;
            }
            if (newY < 0.1f) {
                pieces[i].stretchY = 0.1f;
            }
            if (pieces[i].stretchX > 5.0f) {
                pieces[i].stretchX = 5.0f;
            }
            if (pieces[i].stretchY > 5.0f) {
                pieces[i].stretchY = 5.0f;
            }
            pieces[i].width = pieces[i].stretchX / oldX * pieces[i].width;
            pieces[i].height = pieces[i].stretchY / oldY * pieces[i].height;
        }
    } else {
        pieces[choice].stretchX += dx;
        pieces[choice].stretchY += dy;
        if (pieces[choice].stretchX < 0.1f) {
            pieces[choice].stretchX = 0.1f;
        }
        if (pieces[choice].stretchY < 0.1f) {
            pieces[choice].stretchY = 0.1f;
        }
        if (pieces[choice].stretchX > 5.0f) {
            pieces[choice].stretchX = 5.0f;
        }
        if (pieces[choice].stretchY > 5.0f) {
            pieces[choice].stretchY = 5.0f;
        }
    }
}
