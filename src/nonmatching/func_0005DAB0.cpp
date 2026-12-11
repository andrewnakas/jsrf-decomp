/* fuzzy: 81.2 */
struct Vector3 {
    float x;
    float y;
    float z;
};

// Three 16-bit angles (65536 a turn).
struct Angles_0005DAB0 {
    short x;
    short y;
    short z;
};

// The keys of a bone in a motion (0x10 bytes): flags (bit 0: positions, bit 2: scales, bit 4: rotations) and the
// position, rotation and scale keys.
struct Key_0005F060 {
    unsigned int flags;
    Vector3 *positions;
    Angles_0005DAB0 *rotations;
    Vector3 *scales;
};

// A motion sampled at a time: the frames on either side of the time and how far between them.
struct Sample_0005F060 {
    Key_0005F060 *keys;
    int first;
    int second;
    float blend;
    int unknown_10;
};

// A bone: its first child at +0x64 and next sibling at +0x68.
struct Bone_0005E880 {
    char unknown_00[0x64];
    Bone_0005E880 *child;
    Bone_0005E880 *sibling;
};

void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
void __fastcall func_0005D3B0(const short *to, const short *from, int *out, float t, int either);

// Writes frame `frame` of the keys for `bone`, its children and its siblings (one key set each, in tree order) from
// the keys at `others` sampled by `sample`: each position, rotation (the shorter way when the frames run backwards)
// and scale between the two frames where the bone has those keys (the flag bit set), else zero angles and position
// and a scale of 1 (the flag bit cleared). The two key cursors move on one bone per bone.
void func_0005DAB0(Bone_0005E880 *bone, Key_0005F060 **keys, int frame, Key_0005F060 **others,
                   Sample_0005F060 *sample)
{
    for (; bone; bone = bone->sibling) {
        Key_0005F060 *out = *keys;
        Key_0005F060 *in = *others;
        Vector3 *position = &out->positions[frame];
        Angles_0005DAB0 *rotation = &out->rotations[frame];
        Vector3 *scale = &out->scales[frame];
        if (in->flags & 1) {
            Vector3 value;
            func_0014C8B0(&value, &in->positions[sample->first], &in->positions[sample->second], sample->blend);
            out->flags |= 1;
            *position = value;
        } else {
            out->flags &= ~1;
            position->x = 0;
            position->y = 0;
            position->z = 0;
        }
        if (in->flags & 0x10) {
            int angles[3];
            Angles_0005DAB0 *rotations = in->rotations;
            if (sample->first <= sample->second) {
                func_0005D3B0(&rotations[sample->second].x, &rotations[sample->first].x, angles, sample->blend, 0);
            } else {
                func_0005D3B0(&rotations[sample->second].x, &rotations[sample->first].x, angles, sample->blend, 1);
            }
            out->flags |= 0x10;
            Angles_0005DAB0 value;
            value.x = (short)angles[0];
            value.y = (short)angles[1];
            value.z = (short)angles[2];
            *rotation = value;
        } else {
            out->flags &= ~0x10;
            rotation->x = 0;
            rotation->y = 0;
            rotation->z = 0;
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
    }
}
