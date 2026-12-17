extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

// The keys of an animation track (0x10 bytes): positions, rotations (three 16-bit angles each) and scales.
struct Track_0005D9C0 {
    int unknown_00;
    Vector3 *positions;
    short (*rotations)[3];
    Vector3 *scales;
};

// An animation: flags (0x15: position, rotation and scale keys), its track count and frame count, then the tracks.
struct Animation_0005D9C0 {
    unsigned char flags;
    unsigned char count;
    short frames;
    Track_0005D9C0 *tracks;
};

// Allocates a cleared animation of `count` tracks with `frames` keys each (the rotation keys padded to 4 bytes),
// all in one block after the header, with every scale key at 1. Static with its single caller func_0005E790 in view,
// so the compiler passes `count` in eax and `frames` in ecx.
static Animation_0005D9C0 *func_0005D9C0(int frames, unsigned int count)
{
    unsigned int tracks = count * 0x10;
    unsigned int size = tracks + 8;
    for (unsigned int k = 0; k < count; k++) {
        size += frames * sizeof(Vector3);
        size += (frames * 3 + (frames & 1)) * sizeof(short);
        size += frames * sizeof(Vector3);
    }
    Animation_0005D9C0 *animation = (Animation_0005D9C0 *)operator new(size);
    if (!animation) {
        return 0;
    }
    memset(animation, 0, size);
    char *data = (char *)(animation + 1);
    animation->tracks = (Track_0005D9C0 *)data;
    Track_0005D9C0 *track = (Track_0005D9C0 *)data;
    data += tracks;
    animation->flags = 0x15;
    animation->frames = frames;
    animation->count = count;
    unsigned int i;
    for (i = 0; i < count; i++) {
        track[i].positions = (Vector3 *)data;
        data += frames * 12;
        track[i].rotations = (short (*)[3])data;
        data += (frames * 3 + (frames & 1)) * 2;
        track[i].scales = (Vector3 *)data;
        data += frames * 12;
    }
    for (i = 0; i < count; i++) {
        Vector3 *scale = animation->tracks[i].scales;
        for (int j = 0; j < animation->frames; j++) {
            scale[j].x = scale[j].y = scale[j].z = 1.0f;
        }
    }
    return animation;
}

// Rides along: the body of src/funcs/func_0005E790.cpp, the only caller. The function above is static, so it needs the
// caller in view; that is also why the compiler passes `count` in eax and `frames` in ecx.
int func_0005E790(void *source, int flags)
{
    return (int)func_0005D9C0(flags, ((Animation_0005D9C0 *)source)->count);
}
