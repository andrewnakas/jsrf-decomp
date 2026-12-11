/* fuzzy: 49.6 */
struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_0014C8B0(Vector3 *out, const Vector3 *from, const Vector3 *to, float amount);
void __fastcall func_0005D3B0(const short *to, const short *from, int *out, float t, int either);

// The keys of a bone in a motion (0x10 bytes): flags (bit 0: positions, bit 2: scales, bit 4: rotations) and the
// position, rotation (three 16-bit angles) and scale keys.
struct Key_0005F060 {
    unsigned int flags;
    Vector3 *positions;
    short (*rotations)[3];
    Vector3 *scales;
};

// A motion sampled at a time: the keys of the bone it is on, the frames on either side of the time and how far
// between them.
struct Sample_0005F060 {
    Key_0005F060 *keys;
    int first;
    int second;
    float blend;
    int mode;
};

// A bone: its first child at +0x64 and next sibling at +0x68.
struct Bone_0005E270 {
    char unknown_00[0x64];
    Bone_0005E270 *child;
    Bone_0005E270 *sibling;
};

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
        short (*rotations)[3] = (*firstKeys)->rotations;
        Vector3 *scales = (*firstKeys)->scales;
        func_001BA9C0();
        int has = second->keys->flags & 1;
        if (has || (blend->keys->flags & 1)) {
            Vector3 *out = &positions[frame];
            if (blend->keys->flags & 1) {
                func_0014C8B0(out, &blend->keys->positions[blend->first], &blend->keys->positions[blend->second],
                              blend->blend);
            } else if (has) {
                func_0014C8B0(out, &second->keys->positions[second->first], &second->keys->positions[second->second],
                              second->blend);
            }
            (*firstKeys)->flags |= 1;
        } else {
            (*firstKeys)->flags &= ~1;
        }
        has = second->keys->flags & 0x10;
        if (has || (blend->keys->flags & 0x10)) {
            int angles[3];
            if (blend->keys->flags & 0x10) {
                if (blend->first <= blend->second) {
                    func_0005D3B0(blend->keys->rotations[blend->second], blend->keys->rotations[blend->first], angles,
                                  blend->blend, 0);
                } else {
                    func_0005D3B0(blend->keys->rotations[blend->second], blend->keys->rotations[blend->first], angles,
                                  blend->blend, 1);
                }
            } else if (has) {
                if (second->first <= second->second) {
                    func_0005D3B0(second->keys->rotations[second->second], second->keys->rotations[second->first], angles,
                                  second->blend, 0);
                } else {
                    func_0005D3B0(second->keys->rotations[second->second], second->keys->rotations[second->first], angles,
                                  second->blend, 1);
                }
            }
            rotations[frame][0] = (short)angles[0];
            rotations[frame][1] = (short)angles[1];
            rotations[frame][2] = (short)angles[2];
            (*firstKeys)->flags |= 0x10;
        } else {
            (*firstKeys)->flags &= ~0x10;
        }
        has = second->keys->flags & 4;
        if (has || (blend->keys->flags & 4)) {
            Vector3 *out = &scales[frame];
            if (blend->keys->flags & 4) {
                func_0014C8B0(out, &blend->keys->scales[blend->first], &blend->keys->scales[blend->second],
                              blend->blend);
            } else if (has) {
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
        Bone_0005E270 *bone = (Bone_0005E270 *)target;
        if (bone->child) {
            func_0005E270(bone->child, firstKeys, frame, second, blend);
        }
        func_001BAA50();
        target = bone->sibling;
    }
}
