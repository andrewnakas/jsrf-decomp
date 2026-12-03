// One of the 15 pieces of the graffiti being edited (0x30 bytes).
struct Piece_00122E20 {
    int id;
    char unknown_04[0x8];
    float x;
    float y;
    float scale;
    char unknown_18[0x18];
};

struct Object_00120420 {
    char unknown_0000[0xda4];
    int choice;
    Piece_00122E20 pieces[15];

    void func_00122E20();
};

extern unsigned int data_00251EE4;
extern float data_00251EF4;
extern float data_00251EF8;
extern float data_00251F18;

// Buttons 0x200 and 0x100 shrink and grow the chosen piece (+0xda4; below 0, every piece) by 0.05, keeping its scale
// within 9..14; the stick (strength 0.2 or more) moves it (or every placed piece) by 0.05 per unit.
void Object_00120420::func_00122E20()
{
    float step = 0.0f;
    if (pieces[choice].id < 0 && choice >= 0) {
        return;
    }
    if (data_00251EE4 & 0x200) {
        step = -0.05f;
    } else if (data_00251EE4 & 0x100) {
        step = 0.05f;
    }
    if (choice < 0) {
        for (int i = 0; i < 15; i++) {
            float scale = pieces[i].scale + step;
            pieces[i].scale = scale;
            if (scale <= 9.0f) {
                pieces[i].scale = 9.0f;
            } else if (scale >= 14.0f) {
                pieces[i].scale = 14.0f;
            }
        }
    } else {
        pieces[choice].scale += step;
        if (pieces[choice].scale <= 9.0f) {
            pieces[choice].scale = 9.0f;
        }
        if (pieces[choice].scale >= 14.0f) {
            pieces[choice].scale = 14.0f;
        }
    }
    if (!(data_00251F18 < 0.2)) {
        float x = data_00251EF4;
        float y = -data_00251EF8;
        float dx = x * 0.05f;
        float dy = y * 0.05f;
        if (choice < 0) {
            for (int i = 0; i < 15; i++) {
                if (pieces[i].id >= 0) {
                    pieces[i].x += dx;
                    pieces[i].y += dy;
                }
            }
        } else {
            pieces[choice].x += dx;
            pieces[choice].y += dy;
        }
    }
}
