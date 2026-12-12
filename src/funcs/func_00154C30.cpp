int __stdcall func_00145560(void *counter);
unsigned long __cdecl func_00154C10(float value);
// The Direct3D device wrapper (table 0x1E0F00): its frame statistics.
struct Object_001E0F00 {
    void func_00154C30();
    char unknown_00[4];
    unsigned long fps;
    unsigned long rate;
    unsigned long value_0c;
    char unknown_10[0xC];
    unsigned long accum;
    float frequency;
};
// Counts the frame's primitives in; every 0x79th frame works out the frames and primitives per second since the
// last time (performance counter and its frequency) and starts counting again.
void Object_001E0F00::func_00154C30()
{
    // the time of the last count and the frames since; file-static in retail (only this function refers to them)
    static unsigned long data_00264FF8;
    static unsigned long data_00264FFC;
    accum += value_0c;
    if (data_00264FFC++ == 120) {
        unsigned __int64 now;
        func_00145560(&now);
        float scale = frequency / (float)((unsigned long)now - data_00264FF8);
        fps = func_00154C10((float)data_00264FFC * scale);
        rate = func_00154C10((float)accum * scale);
        accum = 0;
        data_00264FF8 = (unsigned long)now;
        data_00264FFC = 0;
    }
}
