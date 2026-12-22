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
    // FAKEMATCH: context is read once through a volatile view of its argument slot at entry. Retail loads it
    // into ebp in the prologue, before the first call (0x1559D5 `mov ebp, [esp+0x28]`) and pushes ebp at the
    // callback (0x155A29); with plain `context` ours loads it after the `count` test (inside the loop guard).
    void *ctx = *(void *volatile *)&context;
    unsigned int outIndex = 0;
    unsigned int count = func_00199830(0);
    unsigned int i = 0;
    while (i < count) {
        DisplayMode mode;
        memset(&mode, 0, sizeof(mode));
        if (func_001998D0(0, i, &mode) >= 0 &&
            (mode.format == 0x1E || mode.format == 0x11 || mode.format == 0x1C)) {
            if (callback(&mode, outIndex, ctx) < 0)
                return 0x80004005;
            outIndex++;
        }
        i++;
    }
    return 0;
}
