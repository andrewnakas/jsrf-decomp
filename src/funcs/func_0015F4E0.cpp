struct Vector3 {
    float x;
    float y;
    float z;
};

struct Keys {
    int unknown_00;
    int count;
    char *data;
    int stride;
    char *current;
    char *next;
};

unsigned int func_0014C6A0(float value);
// The key pair around a position, and the value between them (hand-written helpers).
void __fastcall func_0015F3D0(Keys *keys, int index);
void __fastcall func_0015F3F0(Keys *keys, void *out, float time);

// A class whose table is at 0x1E1798 (9 slots, constructor 0x15F190): its keys are at +0x44.
struct Object_001E1798 {
    virtual void __stdcall func_0015F4E0(Vector3 *out, float time);  // slot 8

    char unknown_04[0x40];
    Keys *keys;
    float length;
};

// Slot 8: writes the keys' vector at time (from 0 to 1) to out: the first key at 0, the key at count at 1,
// otherwise the pair of keys around time times the length at +0x48, mixed by the fraction (func_0015F3F0).
void __stdcall Object_001E1798::func_0015F4E0(Vector3 *out, float time)
{
    const Vector3 *key;
    if (time != 0.0f) {
        if (time != 1.0f) {
            float position = time * length;
            int index = func_0014C6A0(position);
            func_0015F3D0(keys, index);
            func_0015F3F0(keys, out, position - (float)index);
        } else {
            key = (const Vector3 *)(keys->data + keys->stride * keys->count);
            out->x = key->x;
            out->y = key->y;
            out->z = key->z;
        }
    } else {
        key = (const Vector3 *)keys->data;
        out->x = key->x;
        out->y = key->y;
        out->z = key->z;
    }
}
