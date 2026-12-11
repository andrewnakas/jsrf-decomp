/* fuzzy: 32.2 */
struct Vector3 {
    float x;
    float y;
    float z;
};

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
    int unknown_10;
};

typedef Sample_0005F060 Channel_0005D800;
typedef Sample_0005F060 Channel_0005D880;
typedef Sample_0005F060 Channel_0005D900;

// A node of a model: its first child at +0x64 and next sibling at +0x68.
struct Node_0005E620 {
    char unknown_00[0x64];
    Node_0005E620 *child;
    Node_0005E620 *sibling;
};

void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void func_0005D800(Channel_0005D800 *first, Vector3 *out, Channel_0005D800 *second);
void func_0005D880(Channel_0005D880 *first, Vector3 *out, Channel_0005D880 *second);
void func_0005D900(Channel_0005D900 *first, Channel_0005D900 *second, int *out);

// Adds two samples into frame `frame` of the keys for the bone `target`, its children and its siblings (one key set
// each, in tree order, inside a pushed matrix per bone): the positions, rotations and scales where either sample has
// those keys (the flag bit set, else cleared). The three key cursors move on one bone per bone. Retail calls the
// three helpers with their inputs in registers and pushes the bone for them as well (see their units); here they are
// ordinary parameters.
void func_0005E620(void *target, Key_0005F060 **keys, int frame, Sample_0005F060 *sample, Sample_0005F060 *other)
{
    Node_0005E620 *node = (Node_0005E620 *)target;
    while (node) {
        Vector3 *positions = (*keys)->positions;
        short (*rotations)[3] = (*keys)->rotations;
        Vector3 *scales = (*keys)->scales;
        func_001BA9C0();
        if ((sample->keys->flags & 1) || (other->keys->flags & 1)) {
            func_0005D800(sample, &positions[frame], other);
            (*keys)->flags |= 1;
        } else {
            (*keys)->flags &= ~1;
        }
        if ((sample->keys->flags & 0x10) || (other->keys->flags & 0x10)) {
            int rotation[3];
            func_0005D900(sample, other, rotation);
            rotations[frame][0] = (short)rotation[0];
            rotations[frame][1] = (short)rotation[1];
            rotations[frame][2] = (short)rotation[2];
            (*keys)->flags |= 0x10;
        } else {
            (*keys)->flags &= ~0x10;
        }
        if ((sample->keys->flags & 4) || (other->keys->flags & 4)) {
            func_0005D880(sample, &scales[frame], other);
            (*keys)->flags |= 4;
        } else {
            (*keys)->flags &= ~4;
        }
        (*keys)++;
        sample->keys++;
        other->keys++;
        if (node->child) {
            func_0005E620(node->child, keys, frame, sample, other);
        }
        func_001BAA50();
        node = node->sibling;
    }
}
