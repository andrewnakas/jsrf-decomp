/* fuzzy: 77.0 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *position);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB270(float *scale);
void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
void __fastcall func_0005D3B0(const short *to, const short *from, int *out, float t, int either);

struct Model_0001B3A0;

// The collision world (data_0022FCE8).
struct Object_00016200 {
    void func_0001B3A0(Model_0001B3A0 *model);
};

extern Object_00016200 data_0022FCE8;

// The keys of a bone in a motion (0x10 bytes): flags (bit 0: positions, bit 2: scales, bit 4: rotations) and the
// position, rotation (three 16-bit angles) and scale keys.
struct Key_0005F060 {
    unsigned char flags;
    char unknown_01[3];
    Vector3 *positions;
    short (*rotations)[3];
    Vector3 *scales;
};

// What func_0005E880 poses the bones with: the keys, the frames on either side of the time and how far between them.
struct Sample_0005F060 {
    Key_0005F060 *keys;
    int first;
    int second;
    float blend;
    int unknown_10;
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

// Poses `bone`, its children and its siblings (in tree order, inside a pushed matrix per bone): each bone's rest
// position, angles and scale, each followed by the motion's own where the bone has those keys (between the
// sample's two frames; rotations the shorter way when the frames run backwards), then transforms the bone's model
// (func_0001B3A0). The sample's key cursor moves on one bone per bone.
void func_0005E880(Bone_0005E880 *bone, Sample_0005F060 *sample)
{
    while (bone) {
        Vector3 *positions = sample->keys->positions;
        short (*rotations)[3] = sample->keys->rotations;
        Vector3 *scales = sample->keys->scales;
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
                func_0005D3B0(rotations[sample->second], rotations[sample->first], angles, sample->blend, 0);
            } else {
                func_0005D3B0(rotations[sample->second], rotations[sample->first], angles, sample->blend, 1);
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
