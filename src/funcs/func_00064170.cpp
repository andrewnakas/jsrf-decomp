extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Quaternion_00060220 {
    float w;
    float x;
    float y;
    float z;
};

struct Matrix_001BA950 {
    float m[4][4];
};

struct Vertex_00060120 {
    float x;
    float y;
    float z;
    unsigned int color;
    float u;
    float v;
};

struct Corners_00060010 {
    Vector3 corner[4];
};

struct Axes_00060120 {
    Vector3 unknown_00[2];
    Vector3 first;
    Vector3 second;
};

struct Particle_00064170 {
    Vector3 pos;
    char unknown_0c[0x34];
    float angle;
    char unknown_44[0x2c];
    int trailCount;
    float trailScale;
    Vector3 *ring;
    unsigned short ringHead;
};

struct Object_0006E130 {
    int func_0006E130(int id);
};

extern Object_0006E130 data_00252790;
extern int data_00251D54;
extern Vector3 data_001FB7D4[4];

struct VertexBuffer_00064170 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4(void **out, int flags);
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8(int stage);
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14(int count);
};

struct Device_00251D6C {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28(int stage, int value);
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual void __stdcall slot37();
    virtual void __stdcall slot38();
    virtual void __stdcall slot39();
    virtual void __stdcall slot40();
    virtual void __stdcall slot41();
    virtual void __stdcall slot42();
    virtual void __stdcall slot43();
    virtual void __stdcall slot44();
    virtual void __stdcall slot45();
    virtual void __stdcall slot46();
    virtual void __stdcall slot47();
    virtual void __stdcall slot48();
    virtual void __stdcall slot49();
    virtual void __stdcall slot50();
    virtual void __stdcall slot51();
    virtual void __stdcall slot52();
    virtual void __stdcall slot53();
    virtual void __stdcall slot54();
    virtual void __stdcall slot55();
    virtual void __stdcall slot56();
    virtual void __stdcall slot57();
    virtual void __stdcall slot58();
    virtual void __stdcall slot59();
    virtual void __stdcall slot60();
    virtual void __stdcall slot61();
    virtual void __stdcall slot62();
    virtual void __stdcall slot63();
    virtual void __stdcall slot64();
    virtual void __stdcall slot65();
    virtual void __stdcall slot66();
    virtual void __stdcall slot67();
    virtual void __stdcall slot68();
    virtual void __stdcall slot69();
    virtual void __stdcall slot70();
    virtual void __stdcall slot71();
    virtual void __stdcall slot72();
    virtual void __stdcall slot73();
    virtual void __stdcall slot74();
    virtual void __stdcall slot75();
    virtual void __stdcall slot76();
    virtual void __stdcall slot77();
    virtual void __stdcall slot78();
    virtual void __stdcall slot79();
    virtual void __stdcall slot80();
    virtual void __stdcall slot81(int stage, int texture);
};

extern Device_00251D6C *data_00251D6C;

void __fastcall func_001BA8F0(Matrix_001BA950 *matrix);
void __fastcall func_001BA950(Matrix_001BA950 *matrix);
void __fastcall func_001BA9C0();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC50(int *angles, int zero);
void __fastcall func_001BADB0(Vector3 *position);
void __fastcall func_001BB380(int angle);
void func_001BB460();
void __fastcall func_001BB7C0(Quaternion_00060220 *rotation);
void func_001BB960(float scale);
void func_001BB980(float scale);

struct Object_00062390 {
    char unknown_000[0x48];
    VertexBuffer_00064170 *vb_48;
    char unknown_04c[0x2c];
    Vertex_00060120 *quads_78;
    char unknown_07c[4];
    int *order_80;
    char unknown_084[0xc];
    int activeCount_90;
    Matrix_001BA950 world_94;
    Vector3 matrix_d4;
    char unknown_0e0[0x1a8];
    Vector3 axis;
    char unknown_294[0x124];
    int columns_3b8;
    char unknown_3bc[0xc];
    int maxVerts_3c8;
    char unknown_3cc[8];
    int trailMode_3d4;
    int trailDiv_3d8;
    char unknown_3dc[0x70];
    int fade_44c;
    char unknown_450[0x31c];
    int useMatrix_76c;
    char unknown_770[0x64];
    int texture_7d4;
    char unknown_7d8[0xcfc];
    Particle_00064170 **particles_14d4;
    Vector3 *prevPos_14d8;
    char unknown_14dc[4];
    float angles[4];

    void func_0005FC40(int quad, int index);
    void func_00060010(Vertex_00060120 *out, Vector3 *center, Corners_00060010 *corners, float size, float unused,
                       unsigned int color);
    void func_00060120(Vertex_00060120 *out, Vector3 *center, Axes_00060120 *axes, unsigned int color);
    Quaternion_00060220 *func_00060220(Quaternion_00060220 *out, Vector3 axis, float degrees);
    unsigned int func_000613F0(int index);
    float func_000619D0(int index, int axis);
    void func_00061F10();
    void func_00064170();
};

// Builds billboarded two-triangle quad vertices (with optional per-particle Z rotation, UV sheet animation, and
// velocity/ring-buffer trails) into the vertex buffer (+0x48), binds texture (+0x7d4), and draws the triangles.
// Retail was built with link-time code generation and this function saw its callees func_00060010 and
// func_00060120: with plain declarations the ring copy `trailPos = p->ring[ringIdx]` stores y before loading z
// (+0x6b2) where retail loads z first. Their bodies ride along below, copied unchanged from their own matched
// units (src/funcs/func_00060010.cpp, src/funcs/func_00060120.cpp).

void Object_00062390::func_00064170()
{
    func_00061F10();
    if (activeCount_90 == 0) {
        return;
    }

    func_001BA9C0();
    func_001BA8F0(&world_94);
    if (useMatrix_76c) {
        func_001BADB0(&matrix_d4);
    }

    int turn[4];
    turn[0] = (int)(angles[0] * 182.04445f);
    turn[1] = (int)(angles[1] * 182.04445f);
    turn[2] = (int)(angles[2] * 182.04445f);
    turn[3] = (int)(angles[3] * 182.04445f);
    func_001BAC50(turn, 0);

    // The rotation's out buffer lives only for the call (retail's 0x148 frame reuses its slot; MATCHING_GUIDE,
    // stack slot sharing, rule 1).
    Quaternion_00060220 rotation;
    {
        Quaternion_00060220 made;
        rotation = *func_00060220(&made, axis, angles[3]);
    }
    func_001BB7C0(&rotation);

    Matrix_001BA950 mat;
    func_001BA950(&mat);
    if (mat.m[0][0] <= 0.001f && mat.m[0][0] >= 0.0f) {
        mat.m[0][0] = 0.001f;
    } else if (mat.m[0][0] >= -0.001f && mat.m[0][0] <= 0.0f) {
        mat.m[0][0] = -0.001f;
    }
    if (mat.m[1][1] <= 0.001f && mat.m[1][1] >= 0.0f) {
        mat.m[1][1] = 0.001f;
    } else if (mat.m[1][1] >= -0.001f && mat.m[1][1] <= 0.0f) {
        mat.m[1][1] = -0.001f;
    }
    if (mat.m[2][2] <= 0.001f && mat.m[2][2] >= 0.0f) {
        mat.m[2][2] = 0.001f;
    } else if (mat.m[2][2] >= -0.001f && mat.m[2][2] <= 0.0f) {
        mat.m[2][2] = -0.001f;
    }
    func_001BA8F0(&mat);
    func_001BB460();

    Matrix_001BA950 invMat;
    func_001BA950(&invMat);

    Corners_00060010 corners;
    func_001BAC00(&corners.corner[0], &data_001FB7D4[0]);
    func_001BAC00(&corners.corner[1], &data_001FB7D4[1]);
    func_001BAC00(&corners.corner[2], &data_001FB7D4[2]);
    func_001BAC00(&corners.corner[3], &data_001FB7D4[3]);
    func_001BAA50();

    Axes_00060120 axes;
    axes.unknown_00[0] = corners.corner[0];
    axes.unknown_00[1] = corners.corner[1];
    axes.first = corners.corner[2];
    axes.second = corners.corner[3];

    if (useMatrix_76c) {
        func_001BADB0(&matrix_d4);
    }
    func_001BA9C0();

    int quadCount = 0;
    for (int i = 0; i < activeCount_90; i++) {
        int idx = order_80[i];
        Particle_00064170 *p = particles_14d4[idx];
        unsigned int color = func_000613F0(idx);
        unsigned int alpha = color >> 24;
        float scale[3];
        for (int k = 0; k <= 1; k++) {
            scale[k] = func_000619D0(idx, k);
        }

        if (p->angle != 0.0f) {
            func_001BA8F0(&invMat);
            func_001BB380((int)(p->angle * 182.04445f));
            func_001BB960(scale[0]);
            func_001BB980(scale[1]);
            func_001BAC00(&axes.first, &data_001FB7D4[2]);
            func_001BAC00(&axes.second, &data_001FB7D4[3]);
            func_00060120(&quads_78[quadCount * 6], &p->pos, &axes, color);
        } else {
            func_00060010(&quads_78[quadCount * 6], &p->pos, &corners, scale[0], scale[1], color);
        }

        if (columns_3b8) {
            func_0005FC40(quadCount, idx);
        }

        quadCount++;
        if (quadCount >= maxVerts_3c8) {
            break;
        }

        if (p->trailCount != 0) {
            Vector3 trailPos;
            if (trailMode_3d4 == 0) {
                int j = 0;
                float stepX = (p->pos.x - prevPos_14d8[idx].x) * p->trailScale / (float)trailDiv_3d8;
                float stepY = (p->pos.y - prevPos_14d8[idx].y) * p->trailScale / (float)trailDiv_3d8;
                float stepZ = (p->pos.z - prevPos_14d8[idx].z) * p->trailScale / (float)trailDiv_3d8;
                for (; j < p->trailCount; j++) {
                    trailPos.x = p->pos.x - stepX * (float)(j + 1);
                    trailPos.y = p->pos.y - stepY * (float)(j + 1);
                    trailPos.z = p->pos.z - stepZ * (float)(j + 1);
                    int a = (int)((1.0f - (1.0f - fade_44c * 0.01f) * (float)(j + 1) / p->trailCount) * (float)alpha);
                    unsigned int trailColor = (a << 24) | (color & 0xffffff);
                    if (p->angle != 0.0f) {
                        func_00060120(&quads_78[quadCount * 6], &trailPos, &axes, trailColor);
                    } else {
                        func_00060010(&quads_78[quadCount * 6], &trailPos, &corners, scale[0], scale[1], trailColor);
                    }
                    if (columns_3b8) {
                        func_0005FC40(quadCount, idx);
                    }
                    quadCount++;
                    if (quadCount >= maxVerts_3c8) {
                        break;
                    }
                }
                if (j < p->trailCount) {
                    break;
                }
            } else {
                int j = 0;
                for (; j < p->trailCount; j++) {
                    int ringIdx;
                    if (p->ringHead + j >= p->trailCount) {
                        ringIdx = p->ringHead - p->trailCount + j;
                    } else {
                        ringIdx = p->ringHead + j;
                    }
                    trailPos = p->ring[ringIdx];
                    int a = (int)((1.0f - (1.0f - fade_44c * 0.01f) * (j + 1) / p->trailCount) * (float)alpha);
                    unsigned int trailColor = (a << 24) | (color & 0xffffff);
                    if (p->angle != 0.0f) {
                        func_00060120(&quads_78[quadCount * 6], &trailPos, &axes, trailColor);
                    } else {
                        func_00060010(&quads_78[quadCount * 6], &trailPos, &corners, scale[0], scale[1], trailColor);
                    }
                    if (columns_3b8) {
                        func_0005FC40(quadCount, idx);
                    }
                    quadCount++;
                    if (quadCount >= maxVerts_3c8) {
                        break;
                    }
                }
                if (j < p->trailCount) {
                    break;
                }
            }
        }
    }

    func_001BAA50();

    void *locked;
    vb_48->slot4(&locked, 0x20);
    memcpy(locked, quads_78, quadCount * 6 * sizeof(Vertex_00060120));
    vb_48->slot5();

    if (data_00251D54 != data_00252790.func_0006E130(texture_7d4)) {
        data_00251D54 = data_00252790.func_0006E130(texture_7d4);
        data_00251D6C->slot81(0, data_00252790.func_0006E130(texture_7d4));
    }

    data_00251D6C->slot28(0, -1);
    vb_48->slot9();
    vb_48->slot8(0);
    vb_48->slot14(quadCount * 2);
}

// Rides along: the body of src/funcs/func_00060010.cpp. Writes the six vertices of two triangles of a quad: `center` plus each corner scaled by `size`, all in `color`:
// corner 2 (0, 1), corner 0 (0, 0), corner 1 (1, 0), the first and third again and corner 3 (1, 1).
void Object_00062390::func_00060010(Vertex_00060120 *out, Vector3 *center, Corners_00060010 *corners, float size,
                                    float unused, unsigned int color)
{
    Vertex_00060120 *vertex = out;
    vertex->x = size * corners->corner[2].x + center->x;
    vertex->y = size * corners->corner[2].y + center->y;
    vertex->z = size * corners->corner[2].z + center->z;
    vertex->color = color;
    vertex->u = 0.0f;
    vertex->v = 1.0f;
    vertex++;
    vertex->x = size * corners->corner[0].x + center->x;
    vertex->y = size * corners->corner[0].y + center->y;
    vertex->z = size * corners->corner[0].z + center->z;
    vertex->color = color;
    vertex->u = 0.0f;
    vertex->v = 0.0f;
    vertex++;
    vertex->x = size * corners->corner[1].x + center->x;
    vertex->y = size * corners->corner[1].y + center->y;
    vertex->z = size * corners->corner[1].z + center->z;
    vertex->color = color;
    vertex->u = 1.0f;
    vertex->v = 0.0f;
    vertex++;
    *vertex = vertex[-3];
    vertex++;
    *vertex = vertex[-2];
    vertex++;
    vertex->x = size * corners->corner[3].x + center->x;
    vertex->y = size * corners->corner[3].y + center->y;
    vertex->z = size * corners->corner[3].z + center->z;
    vertex->color = color;
    vertex->u = 1.0f;
    vertex->v = 1.0f;
}

// Rides along: the body of src/funcs/func_00060120.cpp. Writes the six vertices of two triangles of a quad around `center` spanned by the two half axes, all in `color`:
// center + first (0, 1), center - second (0, 0), center - first (1, 0), the first and third again and
// center + second (1, 1).
void Object_00062390::func_00060120(Vertex_00060120 *out, Vector3 *center, Axes_00060120 *axes, unsigned int color)
{
    Vertex_00060120 *vertex = out;
    vertex->x = center->x + axes->first.x;
    vertex->y = center->y + axes->first.y;
    vertex->z = center->z + axes->first.z;
    vertex->color = color;
    vertex->u = 0.0f;
    vertex->v = 1.0f;
    vertex++;
    vertex->x = center->x - axes->second.x;
    vertex->y = center->y - axes->second.y;
    vertex->z = center->z - axes->second.z;
    vertex->color = color;
    vertex->u = 0.0f;
    vertex->v = 0.0f;
    vertex++;
    vertex->x = center->x - axes->first.x;
    vertex->y = center->y - axes->first.y;
    vertex->z = center->z - axes->first.z;
    vertex->color = color;
    vertex->u = 1.0f;
    vertex->v = 0.0f;
    vertex++;
    *vertex = vertex[-3];
    vertex++;
    *vertex = vertex[-2];
    vertex++;
    vertex->x = center->x + axes->second.x;
    vertex->y = center->y + axes->second.y;
    vertex->z = center->z + axes->second.z;
    vertex->color = color;
    vertex->u = 1.0f;
    vertex->v = 1.0f;
}
