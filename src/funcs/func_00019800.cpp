extern "C" void *memset(void *destination, int value, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Plane_0007F030 {
    Vector3 point;
    float distance;
    Vector3 normal;
};

// A line: a point on it and its direction (0x20 bytes).
struct Line_00019800 {
    Vector3 point;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
};

void __fastcall func_0014C410(Vector3 *out, const Vector3 *vector);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);

// Called by func_0007F140 and func_00082FB0: the line where two planes meet. When `line` is given it takes a point of
// the line and its direction (the normals' cross product, normalised by func_0014C410). Returns 0; for parallel planes
// the line is cleared and the result is func_0014BD00 of the first plane's point against the second plane.
float func_00019800(Line_00019800 *line, const Plane_0007F030 *a, const Plane_0007F030 *b)
{
    Vector3 cross;
    cross.x = b->normal.z * a->normal.y - a->normal.z * b->normal.y;
    cross.y = a->normal.z * b->normal.x - a->normal.x * b->normal.z;
    cross.z = a->normal.x * b->normal.y - b->normal.x * a->normal.y;
    float length = cross.z * cross.z + cross.y * cross.y + cross.x * cross.x;
    if (length != 0.0f) {
        float scale = 1.0f / length;
        Vector3 point;
        point.x = ((cross.z * b->normal.y - cross.y * b->normal.z) * a->distance -
                   (cross.z * a->normal.y - cross.y * a->normal.z) * b->distance) * scale;
        point.y = ((cross.x * b->normal.z - cross.z * b->normal.x) * a->distance -
                   (cross.x * a->normal.z - cross.z * a->normal.x) * b->distance) * scale;
        point.z = ((cross.x * a->normal.y - cross.y * a->normal.x) * b->distance -
                   (cross.x * b->normal.y - cross.y * b->normal.x) * a->distance) * scale;
        if (line) {
            line->point.x = point.x;
            line->point.y = point.y;
            line->point.z = point.z;
            func_0014C410(&cross, &cross);
            line->direction.x = cross.x;
            line->direction.y = cross.y;
            line->direction.z = cross.z;
        }
        return 0.0f;
    }
    memset(line, 0, sizeof(Line_00019800));
    return func_0014BD00(0, &a->point, b);
}
