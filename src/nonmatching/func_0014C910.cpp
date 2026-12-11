/* fuzzy: 20.2 */
extern "C" double sin(double);
extern "C" double cos(double);

void *__stdcall func_00145A2F(void *address, unsigned long size, unsigned long type, unsigned long protect);

extern void *data_00264BA4;

// Snaps a sine or cosine within a float step of 0, 1 or -1 to that value.
static __forceinline float func_0014C910_snap(float value)
{
    if (value < 1.1920929e-07f && value > -1.1920929e-07f)
        return 0.0f;
    if (value < 1.0000001f && value > 0.99999988f)
        return 1.0f;
    if (value < -0.99999988f && value > -1.0000001f)
        return -1.0f;
    return value;
}

// Not byte-matchable: retail takes the sine and cosine with one `fsincos` and loads pi with `fldpi` (x87 code the
// pinned compiler does not emit from C: hand-written assembly inline); this source calls sin and cos, which the
// compiler expands to `fsin` and `fcos`.
//
// Makes the lookup table at 0x264BA4: 4096 (sine, cosine) float pairs for the angles 0 up to 2 pi in 4096 steps
// (index * 16 / 32768 * pi), with values within a float step of 0, 1 or -1 snapped to them. E_OUTOFMEMORY when the
// 0x8000 bytes cannot be allocated.
long func_0014C910()
{
    float *table = (float *)func_00145A2F(0, 0x8000, 0x3000, 4);
    if (!table)
        return 0x8007000E;
    float pi = 3.14159265f;
    float *entry = table;
    for (unsigned int i = 0; i < 0x10000; i += 0x10) {
        float angle = (float)i * pi * (1.0f / 32768.0f);
        float s = (float)sin(angle);
        float c = (float)cos(angle);
        entry[0] = func_0014C910_snap(s);
        entry[1] = func_0014C910_snap(c);
        entry += 2;
    }
    data_00264BA4 = table;
    return 0;
}
