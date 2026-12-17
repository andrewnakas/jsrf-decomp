/* const: 0x10000 */
struct Desc_0012DFC0 {
    void *pixels;
    unsigned int width;
    unsigned int flags;
    unsigned int unknown_0c;
};

struct Device_00251D6C {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void __stdcall slot14(void *destination, const Desc_0012DFC0 *source);
};

struct Tiles_0012DFC0 {
    unsigned int cols;
    unsigned int rows;
};

struct Object_00120420 {
    int func_0012DFC0(int kind);
};

extern Device_00251D6C *data_00251D6C;
extern unsigned int data_00228608[];
extern unsigned int data_0022861C[];
extern Tiles_0012DFC0 data_00228630[];
extern unsigned int data_00228658[];
extern void *data_00258C78;
// File-static in retail: only 0x12CCB0, 0x12DFC0 and 0x12E240 (one source file) refer to it.
static void *data_0025B108;

// Converts the 16-bit RGB565 graffiti image in data_00258C78 to 32-bit BGRA (keying 0xc618 as transparent),
// encodes each 128x128 tile via data_00251D6C slot 14, and writes the tiled output to data_0025B108.
int Object_00120420::func_0012DFC0(int kind)
{
    unsigned int i = 0;
    unsigned char *rgba = (unsigned char *)operator new(data_0022861C[kind]);
    unsigned int *compressed = (unsigned int *)operator new(0x10000);
    unsigned int *tile = (unsigned int *)operator new(0x10000);

    for (; i < data_00228608[kind]; i++) {
        unsigned int pixel = ((unsigned short *)data_00258C78)[i];
        unsigned int j = i * 4;
        if (pixel == 0xc618) {
            rgba[j + 3] = 0;
        } else {
            rgba[j + 3] = 0xff;
        }
        rgba[j + 2] = (unsigned char)((pixel >> 8) & 0xf8);
        rgba[j + 1] = (unsigned char)((pixel >> 3) & 0xfc);
        rgba[j] = (unsigned char)(pixel << 3);
    }

    for (unsigned int ty = 0; ty < data_00228630[kind].rows; ty++) {
        for (unsigned int tx = 0; tx < data_00228630[kind].cols; tx++) {
            unsigned int dstIdx = 0;
            for (unsigned int y = ty * 0x80; y < ty * 0x80 + 0x80; y++) {
                for (unsigned int x = tx * 0x80; x < tx * 0x80 + 0x80; x++) {
                    tile[dstIdx++] = ((unsigned int *)rgba)[data_00228658[kind] * y + x];
                }
            }

            Desc_0012DFC0 desc;
            desc.pixels = tile;
            desc.width = 0x80;
            desc.flags = 0x3000106;
            desc.unknown_0c = 0;
            data_00251D6C->slot14(compressed, &desc);

            unsigned int srcIdx = 0;
            unsigned int *out = (unsigned int *)data_0025B108;
            for (unsigned int y = ty * 0x20; y < ty * 0x20 + 0x20; y++) {
                for (unsigned int x = tx * 0x80; x < tx * 0x80 + 0x80; x++) {
                    out[data_00228658[kind] * y + x] = compressed[srcIdx++];
                }
            }
        }
    }

    operator delete(tile);
    operator delete(compressed);
    operator delete(rgba);
    return 0;
}
