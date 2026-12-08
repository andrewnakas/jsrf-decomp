struct Data_000C2700;

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Motion_0005F060 {
    short unknown_00;
    short frames;
};

// The base whose table is at 0x1CDCF8 (constructor func_000C2420, destructor func_000C2470); slot 9 is the
// destructor.
struct Object_000C2420 {
    Object_000C2420(Data_000C2700 *data);
    virtual void func_000C2630();
    virtual void func_000C2700();
    virtual void func_000C3800();
    virtual void func_000C30C0();
    virtual void func_000C3100();
    virtual void func_000C3140();
    virtual void func_000C31B0();
    virtual void func_000C3350();
    virtual void func_000C33C0();
    virtual ~Object_000C2420();
    virtual void func_000C2480();
    virtual void func_000C36F0();
    virtual void func_000C2FE0();
    virtual void func_000C2500();
    virtual void func_000C2560();
    virtual void func_000C25D0();
    virtual int func_000C2AA0();

    Vector3 previous;
    Vector3 position;
    char unknown_1c[0x14];
    unsigned int flags;
    unsigned int state;
    char unknown_38[0x44];
    Motion_0005F060 *motion;
    float time;

    void func_000C3670();

    // The steps of func_000C2EF0, inlined: advances the time by half a frame and starts it over at the motion's
    // end.
    void Advance(Motion_0005F060 *motion, float *time)
    {
        *time += 0.5f;
        if (*time >= motion->frames) {
            *time = 0.0f;
        }
    }
};

// Slot 2: keeps the position at 0x10 as the previous one at 0x4, moves along the points (func_000C3670), then
// advances the time at 0x80 by half a frame and starts the motion over at its end.
void Object_000C2420::func_000C3800()
{
    previous = position;
    func_000C3670();
    Advance(motion, &time);
}
