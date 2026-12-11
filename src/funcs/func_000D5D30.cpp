struct Motion_0005F060;

int func_0005E030(Motion_0005F060 *motion, float *time, float speed, int loop);

struct Set_000D27F0 {
    Motion_0005F060 *motions[64];
};

struct Object_000D27F0 {
    char unknown_000[0xf00];
    Set_000D27F0 *set;
    Motion_0005F060 *motion;
    char unknown_f08[0x14];
    float time;
    char unknown_f20[0x10];
    int next;
    char unknown_f34[0x4];
    int phase;

    void func_000D5D30();
};

// A handler of the table at 0x216DC8: finds the current motion among the set's first 55 and follows it with
// motion 0 (after 0, 46 or 47), motion 1 (after 1, 48 or 49) or motion 45 (after any other; a motion not among
// them is kept), at time 0 (phase 1); then plays it at half speed, looping; 23 at 0xf30 when it wraps.
void Object_000D27F0::func_000D5D30()
{
    if (phase == 0) {
        Set_000D27F0 *motions = set;
        Motion_0005F060 *current = motion;
        Motion_0005F060 **entry;
        unsigned int i;
        for (i = 0, entry = motions->motions; i < 55; i++, entry++) {
            if (current == *entry) {
                switch (i) {
                case 0:
                case 46:
                case 47:
                    motion = motions->motions[0];
                    break;
                case 1:
                case 48:
                case 49:
                    motion = motions->motions[1];
                    break;
                default:
                    motion = motions->motions[45];
                    break;
                }
                break;
            }
        }
        time = 0.0f;
        phase = 1;
        return;
    }
    if (func_0005E030(motion, &time, 0.5f, 1)) {
        next = 23;
    }
}
