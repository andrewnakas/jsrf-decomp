struct Lock_00120C70;

// The texture the pieces are drawn into (at +0xb60): slot 4 locks it, slot 5 unlocks it.
struct Texture_00120C70 {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4(Lock_00120C70 *lock, int first, int second);
    virtual long __stdcall slot5();
};

// What slot 4 fills in: the pixels.
struct Lock_00120C70 {
    int *bits;
};

// A loaded image: its first word points at the file (pixels after an 18-byte header).
struct Image_00120C70 {
    unsigned char *file;
};

struct Size_00120C70 {
    int width;
    int height;
};

struct Corner_00120F40 {
    float x;
    float y;
};

struct Object_00120420 {
    char unknown_0000[0xb60];
    Texture_00120C70 *texture;

    void func_00120C70(int index);
};

void *func_00025700(unsigned int index, int first, int second, int third);
void func_00025740(unsigned int index, int argument);

extern Size_00120C70 data_00225DA8[];
extern Corner_00120F40 data_00225B74[];

// Loads image 0x18 and copies piece `index` (its size from data_00225DA8, stored bottom row first) into the texture
// at +0xb60 (1024 pixels a row) at its corner from data_00225B74, then frees the image.
void Object_00120420::func_00120C70(int index)
{
    Image_00120C70 *image = (Image_00120C70 *)func_00025700(0x18, 0, 0, 0);
    if (image == 0) {
        return;
    }
    Lock_00120C70 lock;
    texture->slot4(&lock, 0, 0);
    int *bits = lock.bits;
    int last = data_00225DA8[index].width - 1;
    int *pixels = (int *)(image->file + 0x12);
    int row = 0;
    for (int j = data_00225DA8[index].height - 1; j >= 0; j--) {
        for (int i = 0; i <= last; i++) {
            float base = (row + data_00225B74[index].y) * 1024.0f;
            bits[(int)(base + (i + data_00225B74[index].x))] =
                pixels[data_00225DA8[index].width * j + i];
        }
        row++;
    }
    texture->slot5();
    func_00025740(0x18, 0);
}
