struct Vector3 {
    float x;
    float y;
    float z;
};

void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);

// What +0x8 of an entry points at, per range: its path (+0x18) and its first and last keys (+0x1c, +0x20).
struct Info_0001EFC0 {
    char unknown_00[0x18];
    int *paths;
    int *firsts;
    int *lasts;
};

struct Entry_0001EFC0 {
    char unknown_00[8];
    Info_0001EFC0 *info;
};

// What +0xdc points at, per path: the point count (+0x24), whether it is eased (+0x28), the points (+0x30) and a
// value per point (+0x34).
struct Data_0001EFC0 {
    char unknown_00[0x24];
    unsigned int *counts;
    int *eased;
    char unknown_2c[4];
    Vector3 **points;
    int **values;
};

// Node child with the table at 0x1C4BA8.
struct Object_00022990 {
    char unknown_00[0xdc];
    Data_0001EFC0 *data;
    Entry_0001EFC0 **entries;

    float func_0001EAA0(int path, float time);
    void func_0001EFC0(unsigned int index, int range, unsigned int key, Vector3 *position, Vector3 *direction,
                       int *value);
};

// A path range of entry `index` (func_0001F340's default kind): the position, direction and value on the range's
// path at the key. Before the range, with one point or an empty range: the first point, straight down -z. After it:
// the last point and the last segment. Otherwise the point between the two points around the key's share of the
// range (eased by func_0001EAA0 when the path says so), with the direction blended from the two segments' units.
void Object_00022990::func_0001EFC0(unsigned int index, int range, unsigned int key, Vector3 *position,
                                    Vector3 *direction, int *value)
{
    Info_0001EFC0 *info = entries[index]->info;
    int first = info->firsts[range];
    int last = info->lasts[range];
    int path = info->paths[range];
    int length = last - first;
    unsigned int count = data->counts[path];
    Vector3 *points = data->points[path];
    int *values = data->values[path];
    if (count != 1 && (int)key >= first && length > 0) {
        if ((int)key > last) {
            *position = points[count - 1];
            direction->x = position->x - points[count - 2].x;
            direction->y = position->y - points[count - 2].y;
            direction->z = position->z - points[count - 2].z;
            *value = values[count - 1];
            return;
        }
        float time = (float)(key - first) / (float)length;
        if (data->eased[path])
            time = func_0001EAA0(path, time);
        unsigned int segment = (int)(time * (float)(count - 1));
        float start = (float)segment * (float)length / (float)(count - 1);
        float end = (float)(segment + 1) * (float)length / (float)(count - 1);
        float at = time * (float)length;
        if (at == (float)length) {
            *position = points[segment];
            *value = values[segment];
            return;
        }
        position->x = ((end - at) * points[segment].x + (at - start) * points[segment + 1].x) / (end - start);
        float py = (end - at) * points[segment].y;
        position->y = (py + (at - start) * points[segment + 1].y) / (end - start);
        position->z = ((end - at) * points[segment].z + (at - start) * points[segment + 1].z) / (end - start);
        *value = values[segment];
        if (segment == count - 1) {
            direction->x = points[segment].x - points[segment - 1].x;
            direction->y = points[segment].y - points[segment - 1].y;
            direction->z = points[segment].z - points[segment - 1].z;
            return;
        }
        if (segment == count - 2) {
            direction->x = points[segment + 1].x - points[segment].x;
            direction->y = points[segment + 1].y - points[segment].y;
            direction->z = points[segment + 1].z - points[segment].z;
            return;
        }
        Vector3 one;
        Vector3 two;
        one.x = points[segment + 1].x - points[segment].x;
        one.y = points[segment + 1].y - points[segment].y;
        one.z = points[segment + 1].z - points[segment].z;
        func_0014C410(&one, &one);
        two.x = points[segment + 2].x - points[segment + 1].x;
        two.y = points[segment + 2].y - points[segment + 1].y;
        two.z = points[segment + 2].z - points[segment + 1].z;
        func_0014C410(&two, &two);
        direction->x = (one.x * (end - at) + two.x * (at - start)) / (end - start);
        float dy = one.y * (end - at);
        direction->y = (dy + two.y * (at - start)) / (end - start);
        direction->z = (one.z * (end - at) + two.z * (at - start)) / (end - start);
    } else {
        *position = points[0];
        direction->x = 0.0f;
        direction->y = 0.0f;
        direction->z = -1.0f;
        *value = values[0];
    }
}
