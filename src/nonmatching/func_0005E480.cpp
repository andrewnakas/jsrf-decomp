/* fuzzy: 30.7 */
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

typedef Sample_0005F060 Channel_0005D5C0;
typedef Sample_0005F060 Channel_0005D650;
typedef Sample_0005F060 Channel_0005D6F0;

// A node of a model: its first child at +0x64 and next sibling at +0x68.
struct Node_0005E480 {
    char unknown_00[0x64];
    Node_0005E480 *child;
    Node_0005E480 *sibling;
};

void func_0005D5C0(Channel_0005D5C0 *first, const Vector3 *firstKeys, Channel_0005D5C0 *second,
                   const Vector3 *secondKeys, int unused, Vector3 *out, float t);
void func_0005D650(Channel_0005D650 *first, const Vector3 *firstKeys, Channel_0005D650 *second,
                   const Vector3 *secondKeys, int unused, Vector3 *out, float t);
void func_0005D6F0(Channel_0005D6F0 *first, const short (*firstKeys)[3], Channel_0005D6F0 *second,
                   const short (*secondKeys)[3], int unused, int *out, float t);

// Blends two samples into frame `frame` of the keys for the bone `target`, its children and its siblings (one key
// set each, in tree order): the position, rotation and scale `weight` of the way from `sample` to `other` where
// either sample has those keys (the flag bit set, else cleared). The three key cursors move on one bone per bone. Retail calls the three helpers with their inputs in registers (see their units); here they are ordinary
// parameters.
void func_0005E480(void *target, Key_0005F060 **keys, int frame, Sample_0005F060 *sample, Sample_0005F060 *other,
                   float weight)
{
    Node_0005E480 *node = (Node_0005E480 *)target;
    while (node) {
        Key_0005F060 *track = *keys;
        Key_0005F060 *a = sample->keys;
        Key_0005F060 *b = other->keys;
        Vector3 *positions = track->positions;
        short (*rotations)[3] = track->rotations;
        Vector3 *scales = track->scales;
        unsigned int flags;
        if ((sample->keys->flags & 1) || (other->keys->flags & 1)) {
            func_0005D5C0(sample, a->positions, other, b->positions, (int)node, &positions[frame], weight);
            flags = track->flags | 1;
        } else {
            flags = track->flags & ~1;
        }
        track->flags = flags;
        if ((sample->keys->flags & 0x10) || (other->keys->flags & 0x10)) {
            int rotation[3];
            func_0005D6F0(sample, a->rotations, other, b->rotations, (int)node, rotation, weight);
            rotations[frame][0] = (short)rotation[0];
            rotations[frame][1] = (short)rotation[1];
            rotations[frame][2] = (short)rotation[2];
            flags = track->flags | 0x10;
        } else {
            flags = track->flags & ~0x10;
        }
        track->flags = flags;
        if ((sample->keys->flags & 4) || (other->keys->flags & 4)) {
            func_0005D650(sample, a->scales, other, b->scales, (int)node, &scales[frame], weight);
            flags = track->flags | 4;
        } else {
            flags = track->flags & ~4;
        }
        track->flags = flags;
        (*keys)++;
        sample->keys++;
        other->keys++;
        if (node->child) {
            func_0005E480(node->child, keys, frame, sample, other, weight);
        }
        node = node->sibling;
    }
}
