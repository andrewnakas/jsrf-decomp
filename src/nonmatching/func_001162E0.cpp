/* fuzzy: 97.1 */
struct Object_00039BE0 {
    void func_0003A4C0(int *first, int *second);
};

struct Object_00116A10 {
    char unknown_00[0x58];
    float music;
    float effects;
    char unknown_60[8];
    void *handles[4];
    char unknown_78[0x14];
    float volumes[4];
    char unknown_9c[0x28];
    int state;

    void func_001162E0();
};

extern Object_00039BE0 data_001EFFB0;

void func_0013A980(void *handle, int volume);

// The attenuation of a level: -999 at full level, else (level) * -300.
static inline int attenuation(float level)
{
    if (level == 1.0f) {
        return -999;
    }
    return (int)(level * -300.0f);
}

// Reads the two volume settings (func_0003A4C0 of data_001EFFB0) into +0x58 and +0x5c and sets the four channels'
// volumes (func_0013A980) from 1 - volume^2 * setting: channel 0 with the first setting, channel 1 with the second in
// state 2 (+0xc4) and the first otherwise, channels 2 and 3 with the second.
void Object_00116A10::func_001162E0()
{
    float first;
    float second;
    data_001EFFB0.func_0003A4C0((int *)&first, (int *)&second);
    effects = second;
    music = first;
    func_0013A980(handles[0], attenuation(1.0f - volumes[0] * volumes[0] * music));
    func_0013A980(handles[1], attenuation(1.0f - (state == 2 ? volumes[1] * volumes[1] * effects : music * volumes[1] * volumes[1])));
    func_0013A980(handles[2], attenuation(1.0f - volumes[2] * volumes[2] * effects));
    func_0013A980(handles[3], attenuation(1.0f - volumes[3] * volumes[3] * effects));
}
