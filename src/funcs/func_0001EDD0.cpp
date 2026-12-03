extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct View_00050860 {
    Vector3 eye;
    Vector3 target;
    int unknown_18;
    int unknown_1c;
    char unknown_20[0x20];
};

struct Path_00050860;

void func_0005DC90(const View_00050860 *view, Path_00050860 *path, float time, View_00050860 *out);
void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAAA0(float *vector);
void __fastcall func_001BB330(int angle);

// What +0x8 of an entry points at, per range: flags (+0x68), the entry it follows (+0x70, 0: none), its offset
// (+0x74), its angles (+0x78), the first key (+0x60), the start time (+0x6c) and the speed (+0x7c).
struct Info_0001EDD0 {
    char unknown_00[0x60];
    unsigned int *starts;
    char unknown_64[4];
    int *flags;
    unsigned int *times;
    unsigned int *parents;
    Vector3 *offsets;
    Vector3 *angles;
    float *speeds;
};

struct Entry_0001EDD0 {
    char unknown_00[8];
    Info_0001EDD0 *info;
};

// What +0xdc points at: the entry count (+0x18) and the camera paths (+0xd0).
struct Data_0001EDD0 {
    char unknown_00[0x18];
    unsigned int count;
    char unknown_1c[0xb4];
    Path_00050860 **paths;
};

// Node child with the table at 0x1C4BA8.
struct Object_00022990 {
    char unknown_00[0xdc];
    Data_0001EDD0 *data;
    Entry_0001EDD0 **entries;
    Vector3 target;
    int unknown_f0;
    int unknown_f4;
    int flags;

    void func_0001EDD0(unsigned int index, int range, unsigned int key, Vector3 *position);
    int func_0001F340(unsigned int index, unsigned int key, Vector3 *position, int *value, Vector3 *direction,
                      int *out, int extra);
};

// A camera range of entry `index` (func_0001F340's kind 2): keeps the range's flags (+0xf8); places the path at its
// parent entry's pose at the key (or its own offset) turned by its angle, samples it (func_0005DC90) at
// (key - first key) * speed / 2 + start time; the position is the path's eye with flag 2, otherwise the entry's own
// pose (func_0001F340) or the offset, and the path's target and two words go to +0xe4.
void Object_00022990::func_0001EDD0(unsigned int index, int range, unsigned int key, Vector3 *position)
{
    Info_0001EDD0 *info = entries[index]->info;
    int value;
    int out;
    Vector3 place;
    Vector3 direction;
    View_00050860 result;
    View_00050860 view;
    flags = info->flags[range];
    func_001BAA00();
    if (info->parents[range] == 0) {
        func_001BAAA0(&info->offsets[range].x);
    } else if (info->parents[range] < data->count) {
        if (func_0001F340(info->parents[range], key, &place, &value, &direction, &out, 0))
            func_001BAAA0(&place.x);
        else
            func_001BAAA0(&info->offsets[range].x);
    } else {
        func_001BAAA0(&info->offsets[range].x);
    }
    memset(&view, 0, sizeof(view));
    func_001BB330((int)(info->angles[range].y * 182.04445f));
    func_0005DC90(&view, data->paths[range],
                  ((float)(int)key - (float)info->starts[range]) * info->speeds[range] * 0.5f +
                      (float)info->times[range],
                  &result);
    func_001BAA50();
    if (flags & 2) {
        position->x = result.eye.x;
        position->y = result.eye.y;
        position->z = result.eye.z;
    } else if (!func_0001F340(index, key, position, &value, &direction, &out, 0)) {
        *position = info->offsets[range];
    }
    target.x = result.target.x;
    target.y = result.target.y;
    target.z = result.target.z;
    unknown_f0 = result.unknown_18;
    unknown_f4 = result.unknown_1c;
}
