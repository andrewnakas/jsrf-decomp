// Object 5, the sound player: two fading channel volumes.
struct Object_00116A10 {
    char unknown_000[0x7c];
    int playing[2];
    char unknown_084[0x8];
    float volume[2];
    char unknown_094[0x3c];
    float step[2];
    char unknown_0d8[0x8];
    float target[2];
    char unknown_0e8[0x8];
    int fading[2];
    char unknown_0f8[0x8];
    int mode;

    void func_00116200(int channel);
    void func_00116240(int channel, int value);
    void func_00116440();

    // Channel `i` arrived: stops its fade and does what the mode asks.
    __forceinline void arrive(int i)
    {
        fading[i] = 0;
        switch (mode) {
        case 1:
            func_00116200(i);
            playing[i] = 0;
            break;
        case 2:
            func_00116240(i, 1);
            playing[i] = 1;
            break;
        default:
            playing[i] = 1;
            break;
        }
    }
};

// Moves each fading channel's volume one step towards its target; on arrival stops the fade and, by the mode at
// +0x100, stops the channel (mode 1, func_00116200) or restarts it (mode 2, func_00116240); otherwise it plays on.
void Object_00116A10::func_00116440()
{
    for (int i = 0; i <= 1; i++) {
        if (fading[i] && volume[i] != target[i]) {
            if (volume[i] > target[i]) {
                volume[i] -= step[i];
                if (!(volume[i] <= target[i])) {
                    continue;
                }
                volume[i] = target[i];
                arrive(i);
            } else {
                volume[i] = step[i] + volume[i];
                if (!(volume[i] >= target[i])) {
                    continue;
                }
                volume[i] = target[i];
                arrive(i);
            }
        }
    }
}
