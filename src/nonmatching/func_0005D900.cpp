/* fuzzy: 99.9 */
// The func_0005D3B0 family (motion keys): one source in every member's unit. The seven helpers are static and
// called only from this file (func_0005D3B0 from func_0005D6F0, func_0005D900, func_0005DAB0, func_0005E110,
// func_0005E270, func_0005E880 and func_0005E9B0; func_0005D5C0, func_0005D650 and func_0005D6F0 from
// func_0005E480; func_0005D800, func_0005D880 and func_0005D900 from func_0005E620), so the compiler picks their
// argument registers itself, as retail's link-time code generation did. Each unit is credited for its own function.
// The binary does not show the order of a static's parameters; the orders here (func_0005D5C0, func_0005D650 and
// func_0005D6F0 take (first, secondKeys, second, firstKeys, ...), func_0005D900 takes `out` first) are the
// ones that give retail's register choices in the callers: func_0005E480 keeps `sample->keys` in ecx for the first
// test at 0x5E4BC and func_0005E620 sets up the func_0005D900 call as at 0x5E6AD.
extern "C" void *memset(void *destination, int value, unsigned int size);
double func_0017C61D(double value);
double func_0017C54F(double value);
unsigned int func_0014C690(float value);

struct Vector3 {
    float x;
    float y;
    float z;
};

// Three 16-bit angles (65536 a turn).
struct Angles_0005D3B0 {
    short x;
    short y;
    short z;
};

// Three angles (x, y, z).
struct Angles_000C1300 {
    int x;
    int y;
    int z;
};

struct Matrix_001BA950 {
    float m[4][4];
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *position);
void __fastcall func_001BAAE0(float *matrix);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
void __fastcall func_0014C300(Vector3 *out, const Vector3 *a, const Vector3 *b);
// The larger of two ints.
int __fastcall func_0014C840(int first, int second);

struct Model_0001B3A0;

// The collision world (data_0022FCE8).
struct Object_00016200 {
    void func_0001B3A0(Model_0001B3A0 *model);
};

extern Object_00016200 data_0022FCE8;

// The keys of a bone in a motion (0x10 bytes): flags (bit 0: positions, bit 2: scales, bit 4: rotations) and the
// position, rotation and scale keys, also read as an array of the three (func_0005E880).
struct Key_0005F060 {
    unsigned int flags;
    union {
        struct {
            Vector3 *positions;
            Angles_0005D3B0 *rotations;
            Vector3 *scales;
        };
        void *tracks[3];
    };
};

// A motion sampled at a time: the keys of the bone it is on, the frames on either side of the time and how far
// between them, and (for func_0005E9B0) how the frames are posed.
struct Sample_0005F060 {
    Key_0005F060 *keys;
    int first;
    int second;
    float blend;
    int mode;
};

// A node of a model: its first child at +0x64 and next sibling at +0x68.
struct Node_0005E480 {
    char unknown_00[0x64];
    Node_0005E480 *child;
    Node_0005E480 *sibling;
};

// A bone of a collision model: its rest position, angles and scale, its model, first child and next sibling.
struct Bone_0005E880 {
    Vector3 position;
    int angles[3];
    Vector3 scale;
    Model_0001B3A0 *model;
    Bone_0005E880 *child;
    Bone_0005E880 *sibling;
};

// A frame of an object (0x6c bytes): drawn when +0 is set, its matrix index at +8, its position at +0x14, its first
// child at +0x64 and next sibling at +0x68.
struct Frame_000479D0 {
    int unknown_00;
    char unknown_04[0x4];
    int matrix;
    char unknown_0c[0x8];
    float position[3];
    char unknown_20[0x44];
    Frame_000479D0 *child;
    Frame_000479D0 *sibling;
};

// An object with frames: its matrices (0x40 bytes each) at +0x20.
struct Object_00047470 {
    virtual ~Object_00047470();

    char unknown_04[0x1c];
    Matrix_001BA950 *matrices;
};

extern void (*data_001FA1B0[])(Object_00047470 *object, Frame_000479D0 *frame);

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

// The angle `t` of the way from `from` to `to` (three 16-bit angles, 65536 a turn) into `out`: `from` at 0, `to` at
// 1. With `either` set the other form of `to` (x and z half a turn on, y mirrored about half a turn) is used when its
// angles are closer in total. Retail passes `to` in ecx and `from` in edx, the rest on the stack.
static void func_0005D3B0(int *out, const short *from, const short *to, float t, int either)
{
    if (t == 0.0f) {
        out[0] = from[0];
        out[1] = from[1];
        out[2] = from[2];
        return;
    }
    if (t == 1.0f) {
        out[0] = to[0];
        out[1] = to[1];
        out[2] = to[2];
        return;
    }
    short dx;
    short dy;
    short dz;
    short x = from[0];
    short y = from[1];
    short z = from[2];
    short toX = to[0];
    short toY = to[1];
    short toZ = to[2];
    if (!either) {
        dx = (short)(int)((short)(toX - x) * t);
        dy = (short)(int)((short)(toY - y) * t);
        dz = (short)(int)((short)(toZ - z) * t);
    } else {
        short otherX = toX - 0x8000;
        short otherY = -0x8000 - toY;
        short otherZ = toZ - 0x8000;
        toX -= x;
        toY -= y;
        toZ -= z;
        otherX -= x;
        otherY -= y;
        otherZ -= z;
        unsigned int direct = func_0014C840(toX, -toX) + func_0014C840(toY, -toY)
            + func_0014C840(toZ, -toZ);
        unsigned int other = func_0014C840(otherX, -otherX) + func_0014C840(otherY, -otherY)
            + func_0014C840(otherZ, -otherZ);
        if (direct <= other) {
            dx = (short)(int)(toX * t);
            dy = (short)(int)(toY * t);
            dz = (short)(int)(toZ * t);
        } else {
            dx = (short)(int)(otherX * t);
            dy = (short)(int)(otherY * t);
            dz = (short)(int)(otherZ * t);
        }
    }
    out[0] = dx + x;
    out[1] = dy + y;
    out[2] = dz + z;
}

// Blends the positions of two samples: each sample's position between its two keys (zero without position keys),
// then `t` of the way from the first to the second into `out`. Retail passes `first` in eax, `firstKeys` in edx,
// `second` in esi and `secondKeys` in edi; `unused` (the bone) is pushed by the caller but never read.
static void func_0005D5C0(Sample_0005F060 *first, const Vector3 *secondKeys, Sample_0005F060 *second, const Vector3 *firstKeys, int unused, Vector3 *out, float t)
{
    Vector3 b;
    Vector3 a;
    if (first->keys->flags & 1) {
        func_0014C8B0(&a, &firstKeys[first->first], &firstKeys[first->second], first->blend);
    } else {
        memset(&a, 0, sizeof(a));
    }
    if (second->keys->flags & 1) {
        func_0014C8B0(&b, &secondKeys[second->first], &secondKeys[second->second], second->blend);
    } else {
        memset(&b, 0, sizeof(b));
    }
    func_0014C8B0(out, &a, &b, t);
}

// Blends the scales of two samples: each sample's scale between its two keys (1 without scale keys), then `t` of
// the way from the first to the second into `out`. Retail passes `first` in eax, `firstKeys` in edx, `second` in
// esi and `secondKeys` in edi; `unused` (the bone) is pushed by the caller but never read.
static void func_0005D650(Sample_0005F060 *first, const Vector3 *secondKeys, Sample_0005F060 *second, const Vector3 *firstKeys, int unused, Vector3 *out, float t)
{
    Vector3 b;
    Vector3 a;
    if (first->keys->flags & 4) {
        func_0014C8B0(&a, &firstKeys[first->first], &firstKeys[first->second], first->blend);
    } else {
        a.x = a.y = a.z = 1.0f;
    }
    if (second->keys->flags & 4) {
        func_0014C8B0(&b, &secondKeys[second->first], &secondKeys[second->second], second->blend);
    } else {
        b.x = b.y = b.z = 1.0f;
    }
    func_0014C8B0(out, &a, &b, t);
}

// Blends the rotations of two samples: each sample's rotation between its two keys (func_0005D3B0, the shorter way
// when the keys run backwards; zero without rotation keys), then `t` of the way from the first to the second into
// `out`. Retail passes `first` in eax, `firstKeys` in edx, `second` in ebx and `secondKeys` in edi; `unused` (the
// bone) is pushed by the caller but never read.
static void func_0005D6F0(Sample_0005F060 *first, const Angles_0005D3B0 *secondKeys, Sample_0005F060 *second, const Angles_0005D3B0 *firstKeys, int unused, int *out, float t)
{
    int a[3];
    int b[3];
    if (first->keys->flags & 0x10) {
        if (first->first <= first->second) {
            func_0005D3B0(a, &firstKeys[first->first].x, &firstKeys[first->second].x, first->blend, 0);
        } else {
            func_0005D3B0(a, &firstKeys[first->first].x, &firstKeys[first->second].x, first->blend, 1);
        }
    } else {
        memset(a, 0, sizeof(a));
    }
    if (second->keys->flags & 0x10) {
        if (second->first <= second->second) {
            func_0005D3B0(b, &secondKeys[second->first].x, &secondKeys[second->second].x, second->blend, 0);
        } else {
            func_0005D3B0(b, &secondKeys[second->first].x, &secondKeys[second->second].x, second->blend, 1);
        }
    } else {
        memset(b, 0, sizeof(b));
    }
    short from[3];
    short to[3];
    from[0] = a[0];
    from[1] = a[1];
    from[2] = a[2];
    to[0] = b[0];
    to[1] = b[1];
    to[2] = b[2];
    func_0005D3B0(out, from, to, t, 1);
}

// The position of `first` between its keys (zero without position keys) plus that of `second`, into `out`. Retail
// passes `first` in eax, `out` in edi and `second` in esi; `node` (the bone) is pushed by the caller but never read.
static void func_0005D800(Sample_0005F060 *first, Vector3 *out, Sample_0005F060 *second, void *node)
{
    if (first->keys->flags & 1) {
        func_0014C8B0(out, &first->keys->positions[first->first], &first->keys->positions[first->second], first->blend);
    } else {
        memset(out, 0, sizeof(*out));
    }
    if (second->keys->flags & 1) {
        Vector3 add;
        func_0014C8B0(&add, &second->keys->positions[second->first], &second->keys->positions[second->second],
                      second->blend);
        func_0014C300(out, out, &add);
    }
}

// The scale of `first` between its keys (1 without scale keys) plus that of `second`, into `out`. Retail passes
// `first` in eax, `out` in esi and `second` in edi; `node` (the bone) is pushed by the caller but never read.
static void func_0005D880(Sample_0005F060 *first, Vector3 *out, Sample_0005F060 *second, void *node)
{
    if (first->keys->flags & 4) {
        func_0014C8B0(out, &first->keys->scales[first->first], &first->keys->scales[first->second], first->blend);
    } else {
        out->x = out->y = out->z = 1.0f;
    }
    if (second->keys->flags & 4) {
        Vector3 add;
        func_0014C8B0(&add, &second->keys->scales[second->first], &second->keys->scales[second->second],
                      second->blend);
        func_0014C300(out, out, &add);
    }
}

// The rotation of `first` between its keys (func_0005D3B0, the shorter way when the keys run backwards; zero
// without rotation keys) plus that of `second`, into `out`. Retail passes `first` in ecx, `second` in eax and `out`
// in ebx; `node` (the bone) is pushed by the caller but never read.
static void func_0005D900(int *out, Sample_0005F060 *first, Sample_0005F060 *second, void *node)
{
    if (first->keys->flags & 0x10) {
        Angles_0005D3B0 *rotations = first->keys->rotations;
        if (first->first <= first->second) {
            func_0005D3B0(out, &rotations[first->first].x, &rotations[first->second].x, first->blend, 0);
        } else {
            func_0005D3B0(out, &rotations[first->first].x, &rotations[first->second].x, first->blend, 1);
        }
    } else {
        memset(out, 0, sizeof(int) * 3);
    }
    if (second->keys->flags & 0x10) {
        int add[3];
        Angles_0005D3B0 *rotations = second->keys->rotations;
        if (second->first <= second->second) {
            func_0005D3B0(add, &rotations[second->first].x, &rotations[second->second].x, second->blend, 0);
        } else {
            func_0005D3B0(add, &rotations[second->first].x, &rotations[second->second].x, second->blend, 1);
        }
        out[0] += add[0];
        out[1] += add[1];
        out[2] += add[2];
    }
}

// Writes frame `frame` of the keys for `target`, its children and its siblings (one key set each, in tree order)
// from the keys at `others` sampled by `sample`: each position, rotation (the shorter way when the frames run
// backwards) and scale between the two frames where the bone has those keys (the flag bit set), else zero angles
// and position and a scale of 1 (the flag bit cleared). The two key cursors move on one bone per bone.
void func_0005DAB0(void *target, Key_0005F060 **keys, int frame, Key_0005F060 **others, Sample_0005F060 *sample)
{
    while (target) {
        Node_0005E480 *bone = (Node_0005E480 *)target;
        Key_0005F060 *out = *keys;
        Key_0005F060 *in = *others;
        Vector3 *position = &out->positions[frame];
        Angles_0005D3B0 *rotation = &out->rotations[frame];
        Vector3 *scale = &out->scales[frame];
        if (in->flags & 1) {
            Vector3 value;
            func_0014C8B0(&value, &in->positions[sample->first], &in->positions[sample->second], sample->blend);
            out->flags |= 1;
            *position = value;
        } else {
            out->flags &= ~1;
            memset(position, 0, sizeof(*position));
        }
        if (in->flags & 0x10) {
            int angles[3];
            Angles_0005D3B0 *rotations = in->rotations;
            if (sample->first <= sample->second) {
                func_0005D3B0(angles, &rotations[sample->first].x, &rotations[sample->second].x, sample->blend, 0);
            } else {
                func_0005D3B0(angles, &rotations[sample->first].x, &rotations[sample->second].x, sample->blend, 1);
            }
            out->flags |= 0x10;
            Angles_0005D3B0 value;
            value.x = (short)angles[0];
            value.y = (short)angles[1];
            value.z = (short)angles[2];
            *rotation = value;
        } else {
            out->flags &= ~0x10;
            memset(rotation, 0, sizeof(*rotation));
        }
        if (in->flags & 4) {
            Vector3 value;
            func_0014C8B0(&value, &in->scales[sample->first], &in->scales[sample->second], sample->blend);
            out->flags |= 4;
            *scale = value;
        } else {
            out->flags &= ~4;
            scale->z = 1.0f;
            scale->y = 1.0f;
            scale->x = 1.0f;
        }
        *keys = *keys + 1;
        (*others)++;
        if (bone->child) {
            func_0005DAB0(bone->child, keys, frame, others, sample);
        }
        target = bone->sibling;
    }
}

// Samples bone `bone` of `motion` at `time` into `out`: the position, rotation (the shorter way when the frames run
// backwards) and scale between the frames below and above the time where the bone has those keys; zero position
// and angles and a scale of 1 where it has none. Gives 0 (with `out` cleared that way) when the time is negative or
// not below the frame count, or the bone is past the motion's last; else 1.
int func_0005E110(Motion_000E1240 *motion, float time, unsigned int bone, Pose_000E1240 *out)
{
    Vector3 *position = &out->position;
    memset(position, 0, sizeof(*position));
    Angles_000C1300 *angles = &out->angles;
    memset(angles, 0, sizeof(*angles));
    out->unknown_18.z = 1.0f;
    out->unknown_18.x = 1.0f;
    out->unknown_18.y = 1.0f;
    if (time >= 0.0f && (float)motion->frames > time && bone < motion->bones) {
        Key_0005F060 *key = &motion->keys[bone];
        int first = func_0014C690((float)func_0017C61D(time));
        int second = func_0014C690((float)func_0017C54F(time));
        float blend = time - (float)first;
        if (key->flags & 1) {
            func_0014C8B0(position, &key->positions[first], &key->positions[second], blend);
        }
        if (key->flags & 0x10) {
            Angles_0005D3B0 *rotations = key->rotations;
            if (first <= second) {
                func_0005D3B0(&angles->x, &rotations[first].x, &rotations[second].x, blend, 0);
            } else {
                func_0005D3B0(&angles->x, &rotations[first].x, &rotations[second].x, blend, 1);
            }
        }
        if (key->flags & 4) {
            func_0014C8B0(&out->unknown_18, &key->scales[first], &key->scales[second], blend);
        }
        return 1;
    }
    return 0;
}

// Writes frame `frame` of the keys for the bone `target`, its children and its siblings (one key set each, in tree
// order, inside a pushed matrix per bone) from `blend` where it has the keys, else from `second`: each position,
// rotation (the shorter way when the frames run backwards) and scale between the sample's two frames; the flag bit
// is set when either sample has those keys and cleared (the key left alone) when neither has. The three key cursors
// move on one bone per bone.
void func_0005E270(void *target, Key_0005F060 **firstKeys, int frame, Sample_0005F060 *second,
                   Sample_0005F060 *blend)
{
    while (target) {
        Vector3 *positions = (*firstKeys)->positions;
        Angles_0005D3B0 *rotations = (*firstKeys)->rotations;
        Vector3 *scales = (*firstKeys)->scales;
        func_001BA9C0();
        if ((second->keys->flags & 1) || (blend->keys->flags & 1)) {
            Vector3 *out = &positions[frame];
            if (blend->keys->flags & 1) {
                func_0014C8B0(out, &blend->keys->positions[blend->first], &blend->keys->positions[blend->second],
                              blend->blend);
            } else if (second->keys->flags & 1) {
                func_0014C8B0(out, &second->keys->positions[second->first], &second->keys->positions[second->second],
                              second->blend);
            }
            (*firstKeys)->flags |= 1;
        } else {
            (*firstKeys)->flags &= ~1;
        }
        if ((second->keys->flags & 0x10) || (blend->keys->flags & 0x10)) {
            int angles[3];
            if (blend->keys->flags & 0x10) {
                Angles_0005D3B0 *keyed = blend->keys->rotations;
                if (blend->first <= blend->second) {
                    func_0005D3B0(angles, &keyed[blend->first].x, &keyed[blend->second].x, blend->blend, 0);
                } else {
                    func_0005D3B0(angles, &keyed[blend->first].x, &keyed[blend->second].x, blend->blend, 1);
                }
            } else if (second->keys->flags & 0x10) {
                Angles_0005D3B0 *keyed = second->keys->rotations;
                if (second->first <= second->second) {
                    func_0005D3B0(angles, &keyed[second->first].x, &keyed[second->second].x, second->blend, 0);
                } else {
                    func_0005D3B0(angles, &keyed[second->first].x, &keyed[second->second].x, second->blend, 1);
                }
            }
            rotations[frame].x = (short)angles[0];
            rotations[frame].y = (short)angles[1];
            rotations[frame].z = (short)angles[2];
            (*firstKeys)->flags |= 0x10;
        } else {
            (*firstKeys)->flags &= ~0x10;
        }
        if ((second->keys->flags & 4) || (blend->keys->flags & 4)) {
            Vector3 *out = &scales[frame];
            if (blend->keys->flags & 4) {
                func_0014C8B0(out, &blend->keys->scales[blend->first], &blend->keys->scales[blend->second],
                              blend->blend);
            } else if (second->keys->flags & 4) {
                func_0014C8B0(out, &second->keys->scales[second->first], &second->keys->scales[second->second],
                              second->blend);
            }
            (*firstKeys)->flags |= 4;
        } else {
            (*firstKeys)->flags &= ~4;
        }
        (*firstKeys)++;
        second->keys++;
        blend->keys++;
        Node_0005E480 *bone = (Node_0005E480 *)target;
        if (bone->child) {
            func_0005E270(bone->child, firstKeys, frame, second, blend);
        }
        func_001BAA50();
        target = bone->sibling;
    }
}

// Blends two samples into frame `frame` of the keys for the bone `target`, its children and its siblings (one key
// set each, in tree order): the position, rotation and scale `weight` of the way from `sample` to `other` where
// either sample has those keys (the flag bit set, else cleared). The three key cursors move on one bone per bone.
void func_0005E480(void *target, Key_0005F060 **keys, int frame, Sample_0005F060 *sample, Sample_0005F060 *other,
                   float weight)
{
    while (target) {
        Node_0005E480 *node = (Node_0005E480 *)target;
        Key_0005F060 *track = *keys;
        Key_0005F060 *a = sample->keys;
        Key_0005F060 *b = other->keys;
        Vector3 *positions = track->positions;
        Angles_0005D3B0 *rotations = track->rotations;
        Vector3 *scales = track->scales;
        unsigned int flags;
        if ((sample->keys->flags & 1) || (other->keys->flags & 1)) {
            func_0005D5C0(sample, b->positions, other, a->positions, (int)node, &positions[frame], weight);
            flags = track->flags | 1;
        } else {
            flags = track->flags & ~1;
        }
        track->flags = flags;
        if ((sample->keys->flags & 0x10) || (other->keys->flags & 0x10)) {
            int rotation[3];
            // FAKEMATCH: `weight` is passed through a volatile read. Retail loads it into ecx (0x5E529 `mov ecx, [esp +
            // 0x44]`) and then reloads `a` from its slot (0x5E532); the plain read takes edx and keeps `a` in ecx, which
            // reorders the whole call setup (dist 17). Ours now loads it with fld/fstp and still keeps `a` (dist 9).
            func_0005D6F0(sample, b->rotations, other, a->rotations, (int)node, rotation, *(volatile float *)&weight);
            rotations[frame].x = (short)rotation[0];
            rotations[frame].y = (short)rotation[1];
            rotations[frame].z = (short)rotation[2];
            flags = track->flags | 0x10;
        } else {
            // FAKEMATCH: the clear arms of blocks 2 and 3 read the flags through a volatile lvalue. Retail reloads them
            // (0x5E521 and 0x5E59D `mov eax, [ebp]`) and merges the store at the join (0x5E58C, 0x5E5DC); a plain read
            // is forwarded from the value stored at the previous join (dist 23; 15 with `|=` / `&=`).
            flags = *(volatile unsigned int *)&track->flags & ~0x10;
        }
        track->flags = flags;
        if ((sample->keys->flags & 4) || (other->keys->flags & 4)) {
            func_0005D650(sample, b->scales, other, a->scales, (int)node, &scales[frame], weight);
            flags = track->flags | 4;
        } else {
            // FAKEMATCH: as in block 2 (0x5E59D).
            flags = *(volatile unsigned int *)&track->flags & ~4;
        }
        track->flags = flags;
        (*keys)++;
        sample->keys++;
        other->keys++;
        if (node->child) {
            func_0005E480(node->child, keys, frame, sample, other, weight);
        }
        target = node->sibling;
    }
}

// Adds two samples into frame `frame` of the keys for the bone `target`, its children and its siblings (one key set
// each, in tree order, inside a pushed matrix per bone): the positions, rotations and scales where either sample has
// those keys (the flag bit set, else cleared). The three key cursors move on one bone per bone.
void func_0005E620(void *volatile target, Key_0005F060 **keys, int frame, Sample_0005F060 *sample, Sample_0005F060 *other)
{
    // FAKEMATCH: `volatile` keeps `target` in its argument slot for the whole loop, as retail does: retail never
    // gives it a register (0x5E620 `mov eax, [esp + 4]` for the first test, the three bone pushes read the slot at
    // 0x5E675, 0x5E6AD and 0x5E71A, the node is read back from it at 0x5E749 and the sibling is stored to it at
    // 0x5E76F) while the plain parameter is kept in esi (dist 49).
    if (!target) {
        return;
    }
    Node_0005E480 *node;
    void *next;
    do {
        Vector3 *positions = (*keys)->positions;
        Angles_0005D3B0 *rotations = (*keys)->rotations;
        Vector3 *scales = (*keys)->scales;
        func_001BA9C0();
        if ((sample->keys->flags & 1) || (other->keys->flags & 1)) {
            Vector3 *out = &positions[frame];
            func_0005D800(sample, out, other, target);
            (*keys)->flags |= 1;
        } else {
            (*keys)->flags &= ~1;
        }
        if ((sample->keys->flags & 0x10) || (other->keys->flags & 0x10)) {
            int rotation[3];
            func_0005D900(rotation, sample, other, target);
            rotations[frame].x = (short)rotation[0];
            rotations[frame].y = (short)rotation[1];
            rotations[frame].z = (short)rotation[2];
            (*keys)->flags |= 0x10;
        } else {
            (*keys)->flags &= ~0x10;
        }
        if ((sample->keys->flags & 4) || (other->keys->flags & 4)) {
            Vector3 *out = &scales[frame];
            // FAKEMATCH: `other` is passed through a volatile read of its argument slot. Retail loads the slot into edi
            // for the call (0x5E71E `mov edi, [esp + 0x38]`, after the frame, scales and target loads at 0x5E712-0x5E71A,
            // frame in eax); the plain `other` is copied from eax (`mov edi, eax`, frame in ecx; dist 11). Left: after the
            // call retail copies edi back (0x5E73D `mov eax, edi`), ours reloads the slot (dist 4).
            func_0005D880(sample, out, *(Sample_0005F060 *volatile *)&other, target);
            (*keys)->flags |= 4;
        } else {
            (*keys)->flags &= ~4;
        }
        (*keys)++;
        sample->keys++;
        other->keys++;
        // FAKEMATCH: the node is read from the argument slot through a plain `Node_0005E480 *` lvalue, not through the
        // volatile parameter. Retail reads the slot into esi (0x5E749 `mov esi, [esp + 0x28]`) and loads the sibling
        // into eax (0x5E76A `mov eax, [esi + 0x68]`); `node = (Node_0005E480 *)target` puts the sibling in esi (dist
        // 11), this read gives eax (dist 8).
        node = *(Node_0005E480 **)&target;
        if (node->child) {
            func_0005E620(node->child, keys, frame, sample, other);
        }
        func_001BAA50();
        next = node->sibling;
        target = next;
    } while (next);
}

// Poses `bone`, its children and its siblings (in tree order, inside a pushed matrix per bone): each bone's rest
// position, angles and scale, each followed by the motion's own where the bone has those keys (between the
// sample's two frames; rotations the shorter way when the frames run backwards), then transforms the bone's model
// (func_0001B3A0). The sample's key cursor moves on one bone per bone.
void func_0005E880(Bone_0005E880 *bone, Sample_0005F060 *sample)
{
    while (bone) {
        void **tracks = sample->keys->tracks;
        Vector3 *positions = (Vector3 *)tracks[0];
        Angles_0005D3B0 *rotations = (Angles_0005D3B0 *)tracks[1];
        Vector3 *scales = (Vector3 *)tracks[2];
        func_001BA9C0();
        func_001BAAA0(&bone->position.x);
        if (sample->keys->flags & 1) {
            Vector3 position;
            func_0014C8B0(&position, &positions[sample->first], &positions[sample->second], sample->blend);
            func_001BAAA0(&position.x);
        }
        func_001BAC50(bone->angles, 0);
        if (sample->keys->flags & 0x10) {
            int angles[3];
            if (sample->first <= sample->second) {
                func_0005D3B0(angles, &rotations[sample->first].x, &rotations[sample->second].x, sample->blend, 0);
            } else {
                func_0005D3B0(angles, &rotations[sample->first].x, &rotations[sample->second].x, sample->blend, 1);
            }
            func_001BAC50(angles, 0);
        }
        func_001BB270(&bone->scale.x);
        if (sample->keys->flags & 4) {
            Vector3 scale;
            func_0014C8B0(&scale, &scales[sample->first], &scales[sample->second], sample->blend);
            func_001BB270(&scale.x);
        }
        data_0022FCE8.func_0001B3A0(bone->model);
        sample->keys++;
        if (bone->child) {
            func_0005E880(bone->child, sample);
        }
        func_001BAA50();
        bone = bone->sibling;
    }
}

// Poses the frames of `object` from `frames` on (its children and siblings too, in tree order, inside a pushed
// matrix per frame): the frame's position, then the motion's position, rotation (the shorter way when the frames
// run backwards) and scale where the frame has those keys (between the sample's two frames); the result goes back
// into the frame's position (func_001BAAE0) and its matrix, and a drawn frame (+0 set) is passed to the handler
// data_001FA1B0[mode]. The sample's key cursor moves on one frame per frame.
void func_0005E9B0(void *object, void *frames, Sample_0005F060 *sample)
{
    while (frames) {
        Frame_000479D0 *frame = (Frame_000479D0 *)frames;
        Vector3 *positions = sample->keys->positions;
        Angles_0005D3B0 *rotations = sample->keys->rotations;
        Vector3 *scales = sample->keys->scales;
        func_001BA9C0();
        func_001BAAA0(frame->position);
        if (sample->keys->flags & 1) {
            Vector3 position;
            func_0014C8B0(&position, &positions[sample->first], &positions[sample->second], sample->blend);
            func_001BAAA0(&position.x);
        }
        if (sample->keys->flags & 0x10) {
            int angles[3];
            if (sample->first <= sample->second) {
                func_0005D3B0(angles, &rotations[sample->first].x, &rotations[sample->second].x, sample->blend, 0);
            } else {
                func_0005D3B0(angles, &rotations[sample->first].x, &rotations[sample->second].x, sample->blend, 1);
            }
            func_001BAC50(angles, 0);
        }
        if (sample->keys->flags & 4) {
            Vector3 scale;
            func_0014C8B0(&scale, &scales[sample->first], &scales[sample->second], sample->blend);
            func_001BB270(&scale.x);
        }
        func_001BAAE0(frame->position);
        func_001BA950(&((Object_00047470 *)object)->matrices[frame->matrix]);
        if (frame->unknown_00) {
            data_001FA1B0[sample->mode]((Object_00047470 *)object, frame);
        }
        sample->keys++;
        if (frame->child) {
            func_0005E9B0(object, frame->child, sample);
        }
        func_001BAA50();
        frames = frame->sibling;
    }
}
