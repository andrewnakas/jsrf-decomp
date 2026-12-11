/* fuzzy: 63.3 */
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
    if (count == 1 || (int)key < first || length <= 0) {
        *position = points[0];
        direction->x = 0.0f;
        direction->y = 0.0f;
        direction->z = -1.0f;
        *value = values[0];
        return;
    }
    if ((int)key > last) {
        *position = points[count - 1];
        direction->x = position->x - points[count - 2].x;
        direction->y = position->y - points[count - 2].y;
        direction->z = position->z - points[count - 2].z;
        *value = values[count - 1];
        return;
    }
    float span = (float)length;
    float time = (float)(key - first) / span;
    if (data->eased[path])
        time = func_0001EAA0(path, time);
    unsigned int segment = (int)(time * (float)(count - 1));
    float start = (float)segment * span / (float)(count - 1);
    float end = (float)(segment + 1) * span / (float)(count - 1);
    float at = time * span;
    if (at == span) {
        *position = points[segment];
        *value = values[segment];
        return;
    }
    Vector3 *point = &points[segment];
    float before = end - at;
    float after = at - start;
    position->x = (before * point[0].x + after * point[1].x) / (end - start);
    position->y = (before * point[0].y + after * point[1].y) / (end - start);
    position->z = (before * point[0].z + after * point[1].z) / (end - start);
    *value = values[segment];
    if (segment == count - 1) {
        direction->x = point[0].x - point[-1].x;
        direction->y = point[0].y - point[-1].y;
        direction->z = point[0].z - point[-1].z;
        return;
    }
    Vector3 one;
    one.x = point[1].x - point[0].x;
    if (segment == count - 2) {
        direction->x = one.x;
        direction->y = point[1].y - point[0].y;
        direction->z = point[1].z - point[0].z;
        return;
    }
    one.y = point[1].y - point[0].y;
    one.z = point[1].z - point[0].z;
    func_0014C410(&one, &one);
    Vector3 two;
    two.x = point[2].x - point[1].x;
    two.y = point[2].y - point[1].y;
    two.z = point[2].z - point[1].z;
    func_0014C410(&two, &two);
    direction->x = (before * one.x + after * two.x) / (end - start);
    direction->y = (before * one.y + after * two.y) / (end - start);
    direction->z = (before * one.z + after * two.z) / (end - start);
}
