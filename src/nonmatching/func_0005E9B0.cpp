/* fuzzy: 79.8 */
struct Vector3 {
    float x;
    float y;
    float z;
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
void __fastcall func_0005D3B0(const short *to, const short *from, int *out, float t, int either);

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

// The keys of a bone in a motion (0x10 bytes): flags (bit 0: positions, bit 2: scales, bit 4: rotations) and the
// position, rotation (three 16-bit angles) and scale keys.
struct Key_0005F060 {
    unsigned char flags;
    char unknown_01[3];
    Vector3 *positions;
    short (*rotations)[3];
    Vector3 *scales;
};

// What func_0005E880 poses the bones with: the keys, the frames on either side of the time and how far between them,
// and (for func_0005E9B0) how the frames are posed.
struct Sample_0005F060 {
    Key_0005F060 *keys;
    int first;
    int second;
    float blend;
    int mode;
};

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
        short (*rotations)[3] = sample->keys->rotations;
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
                func_0005D3B0(rotations[sample->second], rotations[sample->first], angles, sample->blend, 0);
            } else {
                func_0005D3B0(rotations[sample->second], rotations[sample->first], angles, sample->blend, 1);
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
