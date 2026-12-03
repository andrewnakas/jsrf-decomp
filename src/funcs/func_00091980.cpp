// The player (object 0x2c).
struct Object_000A1C50 {
    char unknown_000[0xab8];
    float rise;
    float fall;
    char unknown_ac0[0x21c];
    float speed;

    void func_00091980(float distance, unsigned int riseFrames, unsigned int fallFrames);
};

// Spreads the distance over two ramps: the step at 0xab8 is the distance over 1 + 2 + ... + riseFrames, the speed
// at 0xcdc is where that ramp ends (riseFrames steps), and the step at 0xabc is the distance over
// 1 + 2 + ... + fallFrames. The single-ramp form is func_00091A10.
void Object_000A1C50::func_00091980(float distance, unsigned int riseFrames, unsigned int fallFrames)
{
    unsigned int sum = 0;
    for (unsigned int i = 0; i < riseFrames; i++) {
        sum += i + 1;
    }
    rise = distance / sum;
    speed = riseFrames * rise;
    sum = 0;
    for (unsigned int j = 0; j < fallFrames; j++) {
        sum += j + 1;
    }
    fall = distance / sum;
}
