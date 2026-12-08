struct Object_00116A10 {
    char unknown_00[0x68];
    void *handles[2];
    char unknown_70[0x2c];
    int value_9c;
    char unknown_a0[0x1c];
    int value_bc;
    char unknown_c0[0x10];
    float fadeRates[4];
    int fadeSteps[4];
    int fading[4];
    int value_100;

    // Starts the fade of channel `channel`: step 0, rate 1/60.
    void startFade(int channel)
    {
        fadeSteps[channel] = 0;
        fadeRates[channel] = 1.0f / 60.0f;
        fading[channel] = 1;
    }
};

struct Game {
    void *func_000128C0(int id);
};

extern Game *data_0022FCE0;
void func_0013A6B0(void *handle);

// For object 5: resets +0x9c to -1 and +0xbc to 0; for a value above 0 starts the fades of channels 0 and 1 (rate
// 1/60), otherwise stops the ADX handles of both (func_0013A6B0).
void func_001165D0(int value)
{
    Object_00116A10 *object = (Object_00116A10 *)data_0022FCE0->func_000128C0(5);
    if (object) {
        object->value_9c = -1;
        object->value_bc = 0;
        // Retail converts the value as unsigned (fild plus 2^32 when negative) before the float compare.
        if ((unsigned int)value > 0.0f) {
            object->startFade(0);
            object->value_100 = 1;
            object->startFade(1);
        } else {
            func_0013A6B0(object->handles[0]);
            func_0013A6B0(object->handles[1]);
        }
    }
}
