extern "C" void *memcpy(void *destination, const void *source, unsigned int size);

struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vertex_00063760 {
    float x;
    float y;
    float z;
    unsigned int color;
};

struct Particle_00063760 {
    Vector3 pos;
    char unknown_0c[0x24];
    int targetIndex;
    char unknown_34[0x3c];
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

struct VertexBuffer_00063760 {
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
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21(int count);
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
    virtual void __stdcall slot82();
    virtual void __stdcall slot83();
    virtual void __stdcall slot84();
    virtual void __stdcall slot85();
    virtual void __stdcall slot86();
    virtual void __stdcall slot87();
    virtual void __stdcall slot88();
    virtual void __stdcall slot89();
    virtual void __stdcall slot90();
    virtual void __stdcall slot91();
    virtual void __stdcall slot92();
    virtual void __stdcall slot93();
    virtual void __stdcall slot94();
    virtual void __stdcall slot95();
    virtual void __stdcall slot96();
    virtual void __stdcall slot97();
    virtual void __stdcall slot98();
    virtual void __stdcall slot99();
    virtual void __stdcall slot100();
    virtual void __stdcall slot101();
    virtual void __stdcall slot102();
    virtual void __stdcall slot103();
    virtual void __stdcall slot104();
    virtual void __stdcall slot105();
    virtual void __stdcall slot106(float size);
    virtual void __stdcall slot107();
};

extern Device_00251D6C *data_00251D6C;

void __fastcall func_001BADB0(Vector3 *position);

struct Object_00062390 {
    char unknown_000[0x48];
    VertexBuffer_00063760 *vb_48;
    char unknown_04c[0xc];
    float morphBlend_58;
    Vector3 *morphTargets_5c;
    char unknown_060[0xc];
    Vertex_00063760 *vertices_6c;
    char unknown_070[0x10];
    int *order_80;
    char unknown_084[0xc];
    int activeCount_90;
    char unknown_094[0x40];
    Vector3 matrix_d4;
    char unknown_0e0[0x1d8];
    float pointSize_2b8;
    char unknown_2bc[0x10c];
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
    Particle_00063760 **particles_14d4;
    Vector3 *prevPos_14d8;

    void func_00061F10();
    unsigned int func_000613F0(int index);
    void func_00063760();
};

// Builds point-sprite vertices (with morph blending and optional velocity/ring-buffer trails) into the vertex
// buffer (+0x48), binds the texture (+0x7d4), and renders the points via the device.
void Object_00062390::func_00063760()
{
    Vector3 *morphTargets = morphTargets_5c;
    void *locked = 0;
    int vertCount = 0;

    func_00061F10();
    if (activeCount_90 == 0) {
        return;
    }

    for (int i = 0; i < activeCount_90; i++) {
        int idx = order_80[i];
        Particle_00063760 *p = particles_14d4[idx];
        if (morphBlend_58 > 0.0f && morphTargets_5c) {
            vertices_6c[vertCount].x = morphTargets[p->targetIndex].x * morphBlend_58 + (1.0f - morphBlend_58) * p->pos.x;
            vertices_6c[vertCount].y = morphTargets[p->targetIndex].y * morphBlend_58 + (1.0f - morphBlend_58) * p->pos.y;
            vertices_6c[vertCount].z = morphTargets[p->targetIndex].z * morphBlend_58 + (1.0f - morphBlend_58) * p->pos.z;
        } else {
            vertices_6c[vertCount].x = p->pos.x;
            vertices_6c[vertCount].y = p->pos.y;
            vertices_6c[vertCount].z = p->pos.z;
        }

        unsigned int color = func_000613F0(idx);
        int alpha = color >> 24;
        vertices_6c[vertCount].color = color;
        vertCount++;
        if (vertCount >= maxVerts_3c8) {
            break;
        }

        if (p->trailCount != 0) {
            int j = 0;
            if (trailMode_3d4 == 0) {
                Vector3 step;
                step.x = (p->pos.x - prevPos_14d8[idx].x) * p->trailScale / (float)trailDiv_3d8;
                step.y = (p->pos.y - prevPos_14d8[idx].y) * p->trailScale / (float)trailDiv_3d8;
                step.z = (p->pos.z - prevPos_14d8[idx].z) * p->trailScale / (float)trailDiv_3d8;
                for (; j < p->trailCount; j++) {
                    vertices_6c[vertCount].x = p->pos.x - step.x * (float)(j + 1);
                    vertices_6c[vertCount].y = p->pos.y - step.y * (float)(j + 1);
                    vertices_6c[vertCount].z = p->pos.z - step.z * (float)(j + 1);
                    int a = (int)((1.0f - (1.0f - fade_44c * 0.01f) * (float)(j + 1) / p->trailCount) * (float)alpha);
                    vertices_6c[vertCount].color = (a << 24) | (color & 0xffffff);
                    vertCount++;
                    if (vertCount >= maxVerts_3c8) {
                        break;
                    }
                }
                if (j < trailDiv_3d8) {
                    break;
                }
            } else {
                for (; j < p->trailCount; j++) {
                    int ringIdx;
                    if (p->ringHead + j >= p->trailCount) {
                        ringIdx = p->ringHead - p->trailCount + j;
                    } else {
                        ringIdx = p->ringHead + j;
                    }
                    vertices_6c[vertCount].x = p->ring[ringIdx].x;
                    vertices_6c[vertCount].y = p->ring[ringIdx].y;
                    vertices_6c[vertCount].z = p->ring[ringIdx].z;
                    int a = (int)((1.0f - (1.0f - fade_44c * 0.01f) * (j + 1) / p->trailCount) * (float)alpha);
                    vertices_6c[vertCount].color = (a << 24) | (color & 0xffffff);
                    vertCount++;
                    if (vertCount >= maxVerts_3c8) {
                        break;
                    }
                }
                if (j < trailDiv_3d8) {
                    break;
                }
            }
        }
    }

    vb_48->slot4(&locked, 0x20);
    memcpy(locked, vertices_6c, vertCount * sizeof(Vertex_00063760));
    vb_48->slot5();

    if (data_00251D54 != data_00252790.func_0006E130(texture_7d4)) {
        data_00251D54 = data_00252790.func_0006E130(texture_7d4);
        data_00251D6C->slot81(0, data_00252790.func_0006E130(texture_7d4));
    }

    data_00251D6C->slot28(0, -1);
    if (useMatrix_76c) {
        func_001BADB0(&matrix_d4);
    }
    vb_48->slot9();
    vb_48->slot8(0);
    data_00251D6C->slot106(pointSize_2b8);
    vb_48->slot21(vertCount);
    data_00251D6C->slot107();
}
