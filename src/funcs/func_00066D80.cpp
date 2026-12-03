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

struct Segment_0006F8C0 {
    Vector3 start;
    float unknown_0c;
    Vector3 direction;
    float unknown_1c;
    Vector3 end;
};

struct Triangle_0006F8C0 {
    Vector3 point;
    float distance;
    Vector3 normal;
    char unknown_1c[0x14];
};

int __fastcall func_0014C100(Vector3 *out, const Segment_0006F8C0 *segment, const Triangle_0006F8C0 *triangle);
int __fastcall func_0014B800(const Segment_0006F8C0 *segment, const Vector3 *point);
int __fastcall func_0014BCB0(const Triangle_0006F8C0 *triangle, const Vector3 *point);
float __fastcall func_0014BD00(Vector3 *out, const Vector3 *point, const Plane_0007F030 *plane);

struct Face_00066D80 {
    Triangle_0006F8C0 front;
    Triangle_0006F8C0 back;
    char unknown_60[0xc];
};

struct Mesh_00066D80 {
    Face_00066D80 *faces;
    int count;
    int enabled;
    char unknown_0c[4];
    Mesh_00066D80 *next;
};

struct Probe_00066D80 {
    Segment_0006F8C0 segment;
    char unknown_2c[4];
    int hit;
    Vector3 normal;
    int active;
    int index;
    float distance;
    int lap;
    char unknown_50[4];
    Probe_00066D80 *next;
};

struct Object_00065730 {
    char unknown_00[4];
    Mesh_00066D80 *meshes;
    char unknown_08[4];
    Probe_00066D80 *probes;

    void func_00066D80();
};

// Tests each probe segment against the two-sided checkpoint faces at +4, recording any hit normal, and for active
// probes advances or retreats their checkpoint index and lap count before computing signed distance to the current gate.
void Object_00065730::func_00066D80()
{
    for (Probe_00066D80 *probe = probes; probe; probe = probe->next) {
        probe->hit = 0;
        for (Mesh_00066D80 *mesh = meshes; mesh; mesh = mesh->next) {
            for (unsigned int i = 0; i < (unsigned int)mesh->count; i++) {
                Face_00066D80 *face = &mesh->faces[i];
                Vector3 point;
                if (func_0014C100(&point, &probe->segment, &face->front) &&
                    func_0014B800(&probe->segment, &point) &&
                    func_0014BCB0(&face->front, &point)) {
                    probe->hit = 1;
                    probe->normal.x = face->front.normal.x;
                    probe->normal.y = face->front.normal.y;
                    probe->normal.z = face->front.normal.z;
                    break;
                }
                if (func_0014C100(&point, &probe->segment, &face->back) &&
                    func_0014B800(&probe->segment, &point) &&
                    func_0014BCB0(&face->back, &point)) {
                    probe->hit = 1;
                    probe->normal.x = face->back.normal.x;
                    probe->normal.y = face->back.normal.y;
                    probe->normal.z = face->back.normal.z;
                    break;
                }
            }
            if (probe->hit) {
                break;
            }
        }
        if (probe->active) {
            for (Mesh_00066D80 *mesh = meshes; mesh; mesh = mesh->next) {
                if (mesh->enabled) {
                    int moved = 0;
                    int dir = 0;
                    int done = 0;
                    while (!done) {
                        unsigned int step;
                        for (step = 0; step < 2; step++) {
                            if (moved) {
                                if (step == 0 && dir == 0) {
                                    continue;
                                }
                                if (step != 0 && dir != 0) {
                                    continue;
                                }
                            }
                            int idx = probe->index - step * 2;
                            if (idx < 0) {
                                idx = mesh->count - 1;
                            }
                            Face_00066D80 *face = &mesh->faces[idx];
                            Vector3 point;
                            if ((func_0014C100(&point, &probe->segment, &face->front) &&
                                 func_0014B800(&probe->segment, &point) &&
                                 func_0014BCB0(&face->front, &point)) ||
                                (func_0014C100(&point, &probe->segment, &face->back) &&
                                 func_0014B800(&probe->segment, &point) &&
                                 func_0014BCB0(&face->back, &point))) {
                                break;
                            }
                        }
                        switch (step) {
                        case 0:
                            probe->index++;
                            if (probe->index >= mesh->count) {
                                probe->index = 0;
                                probe->lap++;
                            }
                            moved = 1;
                            dir = 1;
                            break;
                        case 1:
                            probe->index--;
                            if (probe->index < 0) {
                                probe->index = mesh->count - 1;
                                probe->lap--;
                            }
                            moved = 1;
                            dir = 0;
                            break;
                        default:
                            done = 1;
                            break;
                        }
                    }
                    probe->distance =
                        func_0014BD00(0, &probe->segment.end, (const Plane_0007F030 *)&mesh->faces[probe->index].front);
                }
            }
        }
    }
}
