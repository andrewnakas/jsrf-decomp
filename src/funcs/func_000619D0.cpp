float __fastcall func_0014C620(int angle);
float __fastcall func_0014C640(int angle);

// One of the effect's particles: its age at +0x30.
struct Particle_000619D0 {
    char unknown_00[0x30];
    int age;
};

struct Object_00062390 {
    char unknown_000[0x88];
    float (*offsets)[3];
    char unknown_08c[0x22c];
    float values[3][3];
    char unknown_2dc[0x3c];
    int keys[4][3];
    int modes[2][3];
    char unknown_360[0x1174];
    Particle_000619D0 **particles;

    float func_000619D0(int index, int axis);
};

static inline int Angle(float degrees)
{
    return (int)(degrees * 182.04445f);
}

// The particle's value on one axis by its age: values[0] up to keys[0], blended to values[1] up to keys[1] by
// modes[0] (0 linear, 1 sine, 2 one minus cosine over a quarter turn), values[1] up to keys[2], blended to values[2]
// up to keys[3] by modes[1], and values[0] after that; plus the particle's offset on that axis.
float Object_00062390::func_000619D0(int index, int axis)
{
    Particle_000619D0 *particle = particles[index];
    float value = 0.0f;

    if (particle->age <= keys[0][axis]) {
        value = values[0][axis];
    } else if (particle->age <= keys[1][axis]) {
        float t = (float)(particle->age - keys[0][axis]) / (keys[1][axis] - keys[0][axis]);
        switch (modes[0][axis]) {
        case 0:
            value = (1.0f - t) * values[0][axis] + t * values[1][axis];
            break;
        case 1: {
            float degrees = t * 90.0f;
            value = func_0014C620(Angle(degrees)) * (values[1][axis] - values[0][axis]) + values[0][axis];
            break;
        }
        case 2: {
            float degrees = t * 90.0f;
            value = (1.0f - func_0014C640(Angle(degrees))) * (values[1][axis] - values[0][axis]) + values[0][axis];
            break;
        }
        }
    } else if (particle->age <= keys[2][axis]) {
        value = values[1][axis];
    } else if (particle->age <= keys[3][axis]) {
        float t = (float)(particle->age - keys[2][axis]) / (keys[3][axis] - keys[2][axis]);
        switch (modes[1][axis]) {
        case 0:
            value = (1.0f - t) * values[1][axis] + t * values[2][axis];
            break;
        case 1: {
            float degrees = t * 90.0f;
            value = func_0014C620(Angle(degrees)) * (values[2][axis] - values[1][axis]) + values[1][axis];
            break;
        }
        case 2: {
            float degrees = t * 90.0f;
            value = (1.0f - func_0014C640(Angle(degrees))) * (values[2][axis] - values[1][axis]) + values[1][axis];
            break;
        }
        }
    } else {
        value = values[0][axis];
    }
    value += offsets[index][axis];
    return value;
}
