/* fuzzy: 82.6 */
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

// A plane as the walls keep it (0x20 bytes).
struct Triangle_0006F8C0 {
    Vector3 point;
    float distance;
    Vector3 normal;
    float unknown_1c;
};

struct Model_00018260 {
    void *unknown_00;
    unsigned int count;
    char unknown_08[0xc];
    unsigned int unknown_14;
    char unknown_18[0xc];
};

// A triangle the sweep touched (0x58 bytes): its corners, flags, plane and how deep the sweep went into it.
struct Face_000C9860 {
    Vector3 corners[3];
    unsigned int flags;
    int unknown_28;
    Vector3 point;
    float distance;
    char unknown_3c[0xc];
    Vector3 normal;
    int unknown_54;
};

// An edge the sweep touched (0x84 bytes), with the triangle it belongs to at +0x24.
struct Edge_000C9860 {
    char unknown_00[0x24];
    Face_000C9860 face;
    char unknown_7c[8];
};

struct Hit_00018260 {
    Face_000C9860 *faces;
    unsigned int faceCount;
    Edge_000C9860 *edges;
    unsigned int edgeCount;
};

struct Object_00016200 {
    int func_0001BE50(Model_00018260 *model, Vector3 *from, Vector3 *to, float radius, Hit_00018260 *hit, int mask,
                      int argument, int flags);
};

extern Object_00016200 data_0022FCE8;

void func_0014BD80(Plane_0007F030 *plane, const Vector3 *a, const Vector3 *b, const Vector3 *c);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C6B0(const Vector3 *vector);
float __fastcall func_0014C800(const Vector3 *a, const Vector3 *b);

// One wall the move touches (0x124 bytes): its plane, how deep the move went into it, up to 20 corner points, the
// flags of the first triangle, and its kind (+0x120).
struct Wall_00082FB0 {
    Triangle_0006F8C0 plane;
    float depth;
    Vector3 points[20];
    unsigned int count;
    unsigned int flags;
    int unknown_11c;
    int kind;
};

struct Object_0007F590 {
    int func_0007F590();
};

// The player.
struct Object_000A1C50 {
    char unknown_000[0x1e0];
    Model_00018260 model_1e0;

    int func_0007F030(const Plane_0007F030 *plane, const Plane_0007F030 *other, const Vector3 *points);
    int func_0007F0A0(const Plane_0007F030 *plane, const Vector3 *points, unsigned int count);
    unsigned int func_00088F30(Vector3 *to, Vector3 *from, Wall_00082FB0 *walls, unsigned int count, int mask,
                               float radius);
};

// Like func_00088620, for five sweeps of the player's shape (+0x1e0), from[t] to to[t]: each touched triangle (and
// edge, unless func_0007F590) whose depth (radius minus func_0014BD00 of from[t] against the triangle's plane) is below
// 0 joins the wall whose plane it shares (func_0007F030; only while walls[count] has kind 0) or starts a new wall of
// kind 0 (up to 20). Then a wall of kind 0 that holds all of another's corners on its plane one way only gives way (a
// wall of another kind only removes walls of kind 0). Last, when a wall of kind 0 holds all of a later wall's corners,
// the one flagged 0x100 alone goes, else the shallower one (along a short sweep) or the one facing the sweep less.
// Returns the new wall count.
// Not matching: retail sizes each removal's copy as count * 0x124 - k * 0x124 (0x895A8, 0x89648, 0x897A4, 0x898B9),
// this as (count - k) * 0x124. The registers of the second pass (0x89513 to 0x896C0) seem to hang on that. The last pass
// has retail's registers; some stack slots differ in the first and last passes.
unsigned int Object_000A1C50::func_00088F30(Vector3 *to, Vector3 *from, Wall_00082FB0 *walls, unsigned int count,
                                           int mask, float radius)
{
    unsigned int i;
    unsigned int j;
    float depth;
    Vector3 sweep;
    for (int t = 0; t < 5; t++) {
        Hit_00018260 hits;
        Triangle_0006F8C0 plane;
        if (!data_0022FCE8.func_0001BE50(&model_1e0, &from[t], &to[t], radius, &hits, mask, 0, -1)) {
            continue;
        }
        Face_000C9860 *face = hits.faces;
        for (i = 0; i < hits.faceCount; i++, face++) {
            func_0014BD80((Plane_0007F030 *)&plane, &face->corners[0], &face->corners[1], &face->corners[2]);
            depth = radius - func_0014BD00(0, &from[t], (Plane_0007F030 *)&plane);
            if (depth < 0.0f) {
                for (j = 0; j < count; j++) {
                    if (func_0007F030((Plane_0007F030 *)&walls[j], (Plane_0007F030 *)&plane, face->corners)) {
                        if (walls[count].kind == 0) {
                            for (int k = 0; k < 3; k++) {
                                unsigned int n = walls[j].count;
                                unsigned int m;
                                for (m = 0; m < walls[j].count; m++) {
                                    if (walls[j].points[m].x == face->corners[k].x &&
                                        walls[j].points[m].y == face->corners[k].y &&
                                        walls[j].points[m].z == face->corners[k].z) {
                                        break;
                                    }
                                }
                                if (m >= n && n < 20) {
                                    walls[j].points[n] = face->corners[k];
                                    walls[j].count++;
                                }
                            }
                            if (walls[j].depth < depth) {
                                walls[j].depth = depth;
                            }
                        }
                        break;
                    }
                }
                if (j == count && count < 20) {
                    walls[count].plane = plane;
                    walls[count].depth = depth;
                    walls[count].flags = face->flags;
                    walls[count].unknown_11c = face->unknown_28;
                    walls[count].points[0] = face->corners[0];
                    walls[count].points[1] = face->corners[1];
                    walls[count].points[2] = face->corners[2];
                    walls[count].kind = 0;
                    walls[count].count = 3;
                    count++;
                }
            }
        }
        if (((Object_0007F590 *)this)->func_0007F590()) {
            continue;
        }
        Edge_000C9860 *edges = hits.edges;
        for (i = 0; i < hits.edgeCount; i++) {
            func_0014BD80((Plane_0007F030 *)&plane, &edges[i].face.corners[0], &edges[i].face.corners[1],
                          &edges[i].face.corners[2]);
            float edgeDepth = radius - func_0014BD00(0, &from[t], (Plane_0007F030 *)&plane);
            if (edgeDepth < 0.0f) {
                for (j = 0; j < count; j++) {
                    if (func_0007F030((Plane_0007F030 *)&walls[j], (Plane_0007F030 *)&plane, edges[i].face.corners)) {
                        if (walls[count].kind == 0) {
                            for (unsigned int k = 0; k < 3; k++) {
                                unsigned int n = walls[j].count;
                                unsigned int m;
                                for (m = 0; m < walls[j].count; m++) {
                                    if (walls[j].points[m].x == edges[i].face.corners[k].x &&
                                        walls[j].points[m].y == edges[i].face.corners[k].y &&
                                        walls[j].points[m].z == edges[i].face.corners[k].z) {
                                        break;
                                    }
                                }
                                if (m >= n && n < 20) {
                                    walls[j].points[n] = edges[i].face.corners[k];
                                    walls[j].count++;
                                }
                            }
                            if (walls[j].depth < edgeDepth) {
                                walls[j].depth = edgeDepth;
                            }
                        }
                        break;
                    }
                }
                if (j == count && count < 20) {
                    walls[count].depth = edgeDepth;
                    walls[count].plane = plane;
                    walls[count].flags = edges[i].face.flags;
                    walls[count].unknown_11c = edges[i].face.unknown_28;
                    walls[count].points[0] = edges[i].face.corners[0];
                    walls[count].points[1] = edges[i].face.corners[1];
                    walls[count].points[2] = edges[i].face.corners[2];
                    walls[count].kind = 0;
                    walls[count].count = 3;
                    count++;
                }
            }
        }
    }
    for (unsigned int i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            if (!walls[i].kind) {
                if (func_0007F0A0((Plane_0007F030 *)&walls[i], walls[j].points, walls[j].count)) {
                    if (!func_0007F0A0((Plane_0007F030 *)&walls[j], walls[i].points, walls[i].count)) {
                        count--;
                        for (unsigned int k = j; k < count; k++) {
                            walls[k] = walls[k + 1];
                        }
                        i--;
                        break;
                    }
                } else if (func_0007F0A0((Plane_0007F030 *)&walls[j], walls[i].points, walls[i].count)) {
                    count--;
                    for (unsigned int k = i; k < count; k++) {
                        walls[k] = walls[k + 1];
                    }
                    i--;
                    break;
                }
            } else if (!walls[j].kind && func_0007F0A0((Plane_0007F030 *)&walls[i], walls[j].points, walls[j].count)) {
                count--;
                for (unsigned int k = j; k < count; k++) {
                    walls[k] = walls[k + 1];
                }
                i--;
                break;
            }
        }
    }
    for (unsigned int i = 0; i < count; i++) {
        for (unsigned int j = i + 1; j < count; j++) {
            if (walls[i].kind || !func_0007F0A0((Plane_0007F030 *)&walls[i], walls[j].points, walls[j].count)) {
                continue;
            }
            if ((walls[i].flags & 0x100) && !(walls[j].flags & 0x100)) {
                count--;
                for (unsigned int k = i; k < count; k++) {
                    walls[k] = walls[k + 1];
                }
                i--;
                break;
            } else if ((walls[j].flags & 0x100) && !(walls[i].flags & 0x100)) {
                count--;
                for (unsigned int k = j; k < count; k++) {
                    walls[k] = walls[k + 1];
                }
                i--;
                break;
            } else {
                func_0014C4C0(&sweep, from, to);
                unsigned int gone = j;
                if (func_0014C6B0(&sweep) < 0.005f) {
                    if (!(walls[i].depth < walls[j].depth)) {
                        gone = i;
                    }
                } else {
                    func_0014C410(&sweep, &sweep);
                    float facing = func_0014C800(&sweep, &walls[i].plane.normal);
                    if (!(func_0014C800(&sweep, &walls[j].plane.normal) > facing)) {
                        gone = i;
                    }
                }
                count--;
                for (unsigned int k = gone; k < count; k++) {
                    walls[k] = walls[k + 1];
                }
                i--;
                break;
            }
        }
    }
    return count;
}
