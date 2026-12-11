/* fuzzy: 96.7 */
extern "C" void *memset(void *destination, int value, unsigned int size);
struct DisplayMode {
    unsigned long width;
    unsigned long height;
    unsigned long refresh;
    unsigned long flags;
    unsigned long format;
};
unsigned int __stdcall func_00199830(unsigned int adapter);
long __stdcall func_001998D0(unsigned int adapter, unsigned int index, DisplayMode *mode);
typedef long (__stdcall *ModeCallback)(DisplayMode *mode, unsigned int index, void *context);

long __cdecl func_001559D0(unsigned long d3d, ModeCallback callback, void *context)
{
    unsigned int outIndex = 0;
    unsigned int count = func_00199830(0);
    unsigned int i = 0;
    while (i < count) {
        DisplayMode mode;
        memset(&mode, 0, sizeof(mode));
        if (func_001998D0(0, i, &mode) >= 0 &&
            (mode.format == 0x1E || mode.format == 0x11 || mode.format == 0x1C)) {
            if (callback(&mode, outIndex, context) < 0)
                return 0x80004005;
            outIndex++;
        }
        i++;
    }
    return 0;
}
