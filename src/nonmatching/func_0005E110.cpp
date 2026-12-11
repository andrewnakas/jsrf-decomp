/* fuzzy: 62.0 */
double func_0017C61D(double value);
double func_0017C54F(double value);
unsigned int func_0014C690(float value);

struct Vector3 {
    float x;
    float y;
    float z;
};

// Three angles (x, y, z).
struct Angles_000C1300 {
    int x;
    int y;
    int z;
};

void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
void __fastcall func_0005D3B0(const short *to, const short *from, int *out, float t, int either);

// The keys of a bone in a motion (0x10 bytes): flags (bit 0: positions, bit 2: scales, bit 4: rotations) and the
// position, rotation (three 16-bit angles) and scale keys.
struct Key_0005F060 {
    unsigned char flags;
    char unknown_01[3];
    Vector3 *positions;
    short (*rotations)[3];
    Vector3 *scales;
};

// A motion: its bone count at +0x1, frame count at +0x2 and the keys of each bone at +0x4.
struct Motion_000E1240 {
    char unknown_00;
    unsigned char bones;
    short frames;
    Key_0005F060 *keys;
};

// What func_0005E110 gives: a position, angles and a scale.
struct Pose_000E1240 {
    Vector3 position;
    Angles_000C1300 angles;
    Vector3 unknown_18;
};

// Samples bone `bone` of `motion` at `time` into `out`: the position, rotation (the shorter way when the frames run
// backwards) and scale between the frames below and above the time where the bone has those keys; zero position
// and angles and a scale of 1 where it has none. Gives 0 (with `out` cleared that way) when the time is negative or
// not below the frame count, or the bone is past the motion's last; else 1.
int func_0005E110(Motion_000E1240 *motion, float time, unsigned int bone, Pose_000E1240 *out)
{
    out->position.x = 0;
    out->position.y = 0;
    out->position.z = 0;
    Angles_000C1300 *angles = &out->angles;
    angles->x = 0;
    angles->y = 0;
    angles->z = 0;
    Vector3 *scale = &out->unknown_18;
    scale->x = 1.0f;
    scale->z = 1.0f;
    scale->y = 1.0f;
    if (time < 0.0f) {
        return 0;
    }
    if ((float)motion->frames <= time) {
        return 0;
    }
    if (bone >= motion->bones) {
        return 0;
    }
    Key_0005F060 *key = &motion->keys[bone];
    int first = func_0014C690((float)func_0017C61D(time));
    int second = func_0014C690((float)func_0017C54F(time));
    float blend = time - (float)first;
    if (key->flags & 1) {
        func_0014C8B0(&out->position, &key->positions[first], &key->positions[second], blend);
    }
    if (key->flags & 0x10) {
        if (first <= second) {
            func_0005D3B0(key->rotations[second], key->rotations[first], &angles->x, blend, 0);
        } else {
            func_0005D3B0(key->rotations[second], key->rotations[first], &angles->x, blend, 1);
        }
    }
    if (key->flags & 4) {
        func_0014C8B0(scale, &key->scales[first], &key->scales[second], blend);
    }
    return 1;
}
