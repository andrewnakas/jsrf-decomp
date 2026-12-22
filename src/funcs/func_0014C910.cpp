/* const: 0x10000 */
void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);

extern void *data_00264BA4;

// Snaps a sine or cosine within a float step of 0, 1 or -1 to that value.
static __forceinline float func_0014C910_snap(float value)
{
    if (value < 1.1920929e-07f && value > -1.1920929e-07f)
        value = 0.0f;
    else if (value < 1.0000001f && value > 0.99999988f)
        value = 1.0f;
    else if (value < -0.99999988f && value > -1.0000001f)
        value = -1.0f;
    return value;
}

// Makes the lookup table at 0x264BA4: 4096 (sine, cosine) float pairs for the angles 0 up to 2 pi in 4096 steps
// (index * 16 / 32768 * pi), with values within a float step of 0, 1 or -1 snapped to them. E_OUTOFMEMORY when the
// 0x8000 bytes cannot be allocated.
long func_0014C910()
{
    float *table = (float *)func_00145A2F(0, 0x8000, 0x3000, 4);
    if (table) {
        float *entry = table;
        float pi = 0.0f;
        // FAKEMATCH: pi is the x87 constant (0x0014C93C); from C++ the compiler stores it as an immediate
        __asm fldpi
        // FAKEMATCH: takes that constant off the x87 stack (0x0014C93E)
        __asm fstp pi
        for (unsigned int i = 0; i < 0x10000; i += 0x10) {
            float s = 0.0f;
            float c = 0.0f;
            float angle = (float)i * pi * (1.0f / 32768.0f);
            // FAKEMATCH: puts the operand of fsincos on the x87 stack (0x0014C974); an unused C++ read becomes a mov
            __asm fld angle
            // FAKEMATCH: sine and cosine with one instruction (0x0014C978); from C++ the compiler writes fsin and fcos
            __asm fsincos
            // FAKEMATCH: a dead load, eax is never used (0x0014C97A); [esp + 8] is pi here
            __asm mov eax, dword ptr [esp + 8]
            // FAKEMATCH: a dead load, ecx is never used (0x0014C97E); [esp + 4] is the saved edi, no C++ variable
            __asm mov ecx, dword ptr [esp + 4]
            // FAKEMATCH: takes the cosine off the x87 stack (0x0014C982)
            __asm fstp c
            // FAKEMATCH: takes the sine off the x87 stack (0x0014C986)
            __asm fstp s
            // FAKEMATCH: volatile read, so the value is loaded once and the clamps use fcom on it (0x0014C98A)
            entry[0] = func_0014C910_snap(*(volatile float *)&s);
            // FAKEMATCH: the same for the cosine (0x0014C9FA)
            entry[1] = func_0014C910_snap(*(volatile float *)&c);
            entry += 2;
        }
        data_00264BA4 = table;
        return 0;
    }
    return 0x8007000E;
}
