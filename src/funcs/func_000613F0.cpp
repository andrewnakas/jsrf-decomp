float __fastcall func_0014C620(int angle);
float __fastcall func_0014C640(int angle);

// One of the effect's particles: its age at +0x30.
struct Particle_000613F0 {
    char unknown_00[0x30];
    int age;
};

// The class whose table is at 0x1CB040.
struct Object_00062390 {
    char unknown_000[0x160];
    float fade;
    char unknown_164[0x184];
    int colors[3][4];
    char unknown_318[0x48];
    int keys[4];
    int modes[2];
    char unknown_378[0x115c];
    Particle_000613F0 **particles;

    unsigned int func_000613F0(int index);
};

// Degrees to the 65536-a-turn angle units of func_0014C620 / func_0014C640.
static inline int Angle(float degrees)
{
    return (int)(degrees * 182.04445f);
}

// The colour of particle `index`: its age picks one of the three colours (+0x2e8, +0x2f8, +0x308, each A, R, G, B)
// or a blend of two neighbours between the keys at +0x360..+0x36c (linear, sine or 1 - cosine by the modes at
// +0x370 / +0x374); the alpha is then scaled by +0x160.
unsigned int Object_00062390::func_000613F0(int index)
{
    Particle_000613F0 *particle = particles[index];
    unsigned short a;
    unsigned short r;
    unsigned short g;
    unsigned short b;
    unsigned int color;

    if (particle->age <= keys[0]) {
        color = ((((colors[0][0] << 8) | colors[0][1]) << 8) | colors[0][2]) << 8 | colors[0][3];
    } else if (particle->age <= keys[1]) {
        float t = (float)(particle->age - keys[0]) / (keys[1] - keys[0]);
        switch (modes[0]) {
        case 0: {
            float s = 1.0f - t;
            a = (unsigned short)(colors[0][0] * s + colors[1][0] * t);
            r = (unsigned short)(colors[0][1] * s + colors[1][1] * t);
            g = (unsigned short)(colors[0][2] * s + colors[1][2] * t);
            b = (unsigned short)(colors[0][3] * s + colors[1][3] * t);
            break;
        }
        case 1: {
            float degrees = t * 90.0f;
            a = (unsigned short)(func_0014C620(Angle(degrees)) * (colors[1][0] - colors[0][0]) + colors[0][0]);
            r = (unsigned short)(func_0014C620(Angle(degrees)) * (colors[1][1] - colors[0][1]) + colors[0][1]);
            g = (unsigned short)(func_0014C620(Angle(degrees)) * (colors[1][2] - colors[0][2]) + colors[0][2]);
            b = (unsigned short)(func_0014C620(Angle(degrees)) * (colors[1][3] - colors[0][3]) + colors[0][3]);
            break;
        }
        case 2: {
            float degrees = t * 90.0f;
            a = (unsigned short)((1.0f - func_0014C640(Angle(degrees))) * (colors[1][0] - colors[0][0]) + colors[0][0]);
            r = (unsigned short)((1.0f - func_0014C640(Angle(degrees))) * (colors[1][1] - colors[0][1]) + colors[0][1]);
            g = (unsigned short)((1.0f - func_0014C640(Angle(degrees))) * (colors[1][2] - colors[0][2]) + colors[0][2]);
            b = (unsigned short)((1.0f - func_0014C640(Angle(degrees))) * (colors[1][3] - colors[0][3]) + colors[0][3]);
            break;
        }
        }
        color = ((((a << 8) | r) << 8) | g) << 8 | b;
    } else if (particle->age <= keys[2]) {
        color = ((((colors[1][0] << 8) | colors[1][1]) << 8) | colors[1][2]) << 8 | colors[1][3];
    } else if (particle->age <= keys[3]) {
        float t = (float)(particle->age - keys[2]) / (keys[3] - keys[2]);
        switch (modes[1]) {
        case 0: {
            float s = 1.0f - t;
            a = (unsigned short)(colors[1][0] * s + colors[2][0] * t);
            r = (unsigned short)(colors[1][1] * s + colors[2][1] * t);
            g = (unsigned short)(colors[1][2] * s + colors[2][2] * t);
            b = (unsigned short)(colors[1][3] * s + colors[2][3] * t);
            break;
        }
        case 1: {
            float degrees = t * 90.0f;
            a = (unsigned short)(func_0014C620(Angle(degrees)) * (colors[2][0] - colors[1][0]) + colors[1][0]);
            r = (unsigned short)(func_0014C620(Angle(degrees)) * (colors[2][1] - colors[1][1]) + colors[1][1]);
            g = (unsigned short)(func_0014C620(Angle(degrees)) * (colors[2][2] - colors[1][2]) + colors[1][2]);
            b = (unsigned short)(func_0014C620(Angle(degrees)) * (colors[2][3] - colors[1][3]) + colors[1][3]);
            break;
        }
        case 2: {
            float degrees = t * 90.0f;
            a = (unsigned short)((1.0f - func_0014C640(Angle(degrees))) * (colors[2][0] - colors[1][0]) + colors[1][0]);
            r = (unsigned short)((1.0f - func_0014C640(Angle(degrees))) * (colors[2][1] - colors[1][1]) + colors[1][1]);
            g = (unsigned short)((1.0f - func_0014C640(Angle(degrees))) * (colors[2][2] - colors[1][2]) + colors[1][2]);
            b = (unsigned short)((1.0f - func_0014C640(Angle(degrees))) * (colors[2][3] - colors[1][3]) + colors[1][3]);
            break;
        }
        }
        color = ((((a << 8) | r) << 8) | g) << 8 | b;
    } else {
        color = ((((colors[2][0] << 8) | colors[2][1]) << 8) | colors[2][2]) << 8 | colors[2][3];
    }

    if (fade != 1.0f) {
        color = ((unsigned short)((color >> 24) * fade) << 24) + (color & 0xffffff);
    }
    return color;
}
