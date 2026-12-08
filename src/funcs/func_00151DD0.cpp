extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

float __cdecl func_0014CCA0(float value, float minVal, float maxVal);
unsigned int __cdecl func_0014C6A0(float value);
int __fastcall func_0014CC60(int value, int minVal, int maxVal);

// The gamma-ramp object whose table is at 0x1E1270.
struct Object_001E1270 {
    virtual long __stdcall func_00151DD0(float contrast, float brightness, int channel);

    unsigned char red[256];
    unsigned char green[256];
    unsigned char blue[256];
};

// Computes a 256-entry gamma lookup table from contrast and brightness in [-1, 1] and writes it to the selected
// color channel(s) (1=R, 2=G, 3=B, 4=all).
long __stdcall Object_001E1270::func_00151DD0(float contrast, float brightness, int channel)
{
    if (contrast <= 1.0f && contrast >= -1.0f && brightness <= 1.0f && brightness >= -1.0f) {
        __declspec(align(8)) unsigned char table[256];
        if (contrast == 1.0f) {
            memset(table, 0, 0x80);
            memset(table + 0x80, 0xff, 0x80);
        } else if (contrast >= 0.0f) {
            float x0 = contrast * 128.0f;
            float x1 = 255.0f - contrast * 128.0f;
            float a = 255.0f / (x1 - x0);
            float b = (0.0f * x1 - 255.0f * x0) / (x1 - x0);
            for (unsigned int i = 0; i < 256; ++i) {
                float v = func_0014CCA0((float)i * a + b, 0.0f, 255.0f);
                table[i] = (unsigned char)func_0014C6A0(v);
            }
        } else if (contrast <= 1.0f) {
            float y0 = contrast * -128.0f;
            float y1 = contrast * 128.0f + 255.0f;
            float a = (y1 - y0) * (1.0f / 255.0f);
            float b = (255.0f * y0 - 0.0f * y1) * (1.0f / 255.0f);
            for (unsigned int i = 0; i < 256; ++i) {
                float v = func_0014CCA0((float)i * a + b, 0.0f, 255.0f);
                table[i] = (unsigned char)func_0014C6A0(v);
            }
        }

        if (brightness != 0.0f) {
            int delta = (int)func_0014C6A0(brightness * 255.0f);
            for (unsigned int i = 0; i < 256; ++i)
                table[i] = (unsigned char)func_0014CC60(table[i] + delta, 0, 255);
        }

        if (channel == 1 || channel == 4)
            memcpy(red, table, sizeof(table));
        if (channel == 2 || channel == 4)
            memcpy(green, table, sizeof(table));
        if (channel == 3 || channel == 4)
            memcpy(blue, table, sizeof(table));
        return 0;
    }
    return 0x80070057;
}
