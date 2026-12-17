struct Vector3 {
    float x;
    float y;
    float z;
};

// A face: a point on it, its distance and its normal (+0x10).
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

// The same line as func_0014BE90 takes it.
struct Segment_0006F8C0 {
    Vector3 point;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
};

// A wall's face as the move keeps it (0x20 bytes).
struct Face_00082FB0 {
    Plane_0007F030 plane;
    float unknown_1c;
};

// One wall of a move (0x124 bytes; the player passes them in a row): its face and how far the move reaches into it.
struct Move_0007F110 {
    Face_00082FB0 face;
    float length;
    char unknown_24[0x100];
};

float func_00019800(Line_00019800 *line, const Plane_0007F030 *a, const Plane_0007F030 *b);
float func_0014BE90(Vector3 *a, Vector3 *b, const Segment_0006F8C0 *first, const Segment_0006F8C0 *second);
float func_0014C7F0(float value);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

// The player.
struct Object_000A1C50 {
    void func_0007F140(Vector3 *out, const Move_0007F110 *move);
};

// Case 2 of func_00089950: the step for two walls. When the walls face nearly the same way (the cosine of their
// normals above 0.866) and both lengths are set, it is the mean of the two normals scaled by their lengths.
// Otherwise both faces are pulled back along their normals by their lengths and the step is the difference of the
// nearest points (func_0014BE90) of the line where the original faces meet and the line where the pulled-back faces
// meet (func_00019800). It does not use `this`.
void Object_000A1C50::func_0007F140(Vector3 *out, const Move_0007F110 *move)
{
    if (func_0014C7F0(func_0014C800(&move->face.plane.normal, &move[1].face.plane.normal)) > 0.866f &&
        move->length != 0.0f && move[1].length != 0.0f)
    {
        out->x = (move[1].length * move[1].face.plane.normal.x + move->length * move->face.plane.normal.x) * 0.5f;
        out->y = (move[1].face.plane.normal.y * move[1].length + move->face.plane.normal.y * move->length) * 0.5f;
        out->z = (move[1].face.plane.normal.z * move[1].length + move->face.plane.normal.z * move->length) * 0.5f;
        return;
    }
    Face_00082FB0 first = move->face;
    Line_00019800 pulled;
    first.plane.point.x = first.plane.point.x - (first.plane.normal.x * move->length);
    first.plane.point.y = first.plane.point.y - (first.plane.normal.y * move->length);
    first.plane.point.z = first.plane.point.z - (first.plane.normal.z * move->length);
    first.plane.distance = func_0014C800(&first.plane.point, &first.plane.normal);
    Face_00082FB0 second = move[1].face;
    second.plane.point.x = second.plane.point.x - (second.plane.normal.x * move[1].length);
    second.plane.point.y = second.plane.point.y - (second.plane.normal.y * move[1].length);
    second.plane.point.z = second.plane.point.z - (second.plane.normal.z * move[1].length);
    second.plane.distance = func_0014C800(&second.plane.point, &second.plane.normal);
    Line_00019800 meet;
    func_00019800(&meet, &move->face.plane, &move[1].face.plane);
    func_00019800(&pulled, &first.plane, &second.plane);
    Vector3 meetPoint;
    Vector3 pulledPoint;
    func_0014BE90(&meetPoint, &pulledPoint, (Segment_0006F8C0 *)&meet, (Segment_0006F8C0 *)&pulled);
    out->x = meetPoint.x - pulledPoint.x;
    out->y = meetPoint.y - pulledPoint.y;
    out->z = meetPoint.z - pulledPoint.z;
}
