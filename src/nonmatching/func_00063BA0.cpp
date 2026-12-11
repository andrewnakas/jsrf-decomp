/* fuzzy: 95.1 */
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

struct Sprite_00063BA0 {
    Vector3 pos;
    int angle;
    unsigned int color;
    int quad;
    float scaleX;
    float scaleY;
};

struct Particle_00063BA0 {
    Vector3 pos;
    char unknown_0c[0x24];
    int targetIndex;
    char unknown_34[0xc];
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

struct Interface_00251DAC {
    virtual long __stdcall slot0();
    virtual long __stdcall slot1();
    virtual long __stdcall slot2();
    virtual long __stdcall slot3();
    virtual long __stdcall slot4();
    virtual long __stdcall slot5();
    virtual long __stdcall slot6(Sprite_00063BA0 *sprites, int count, int stride);
    virtual long __stdcall slot7();
    virtual long __stdcall slot8(void *vertices, int count);
    virtual long __stdcall slot9();
    virtual long __stdcall slot10(int count);
};

extern Interface_00251DAC *data_00251DAC;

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
    virtual void __stdcall slot28();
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

void __fastcall func_001BAC50(int *angles, int zero);
void __fastcall func_001BADB0(Vector3 *position);
void __fastcall func_001BB7C0(Quaternion_00060220 *rotation);

struct Object_00062390 {
    char unknown_000[0x58];
    float morphBlend_58;
    Vector3 *morphTargets_5c;
    char unknown_060[0x10];
    Sprite_00063BA0 *sprites_70;
    void *vertices_74;
    char unknown_078[8];
    int *order_80;
    char unknown_084[0xc];
    int activeCount_90;
    char unknown_094[0x40];
    Vector3 matrix_d4;
    char unknown_0e0[0x1a8];
    Vector3 axis;
    char unknown_294[0x134];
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
    Particle_00063BA0 **particles_14d4;
    Vector3 *prevPos_14d8;
    char unknown_14dc[4];
    float angles[4];

    void func_0005FAF0(int quad, int index);
    Quaternion_00060220 *func_00060220(Quaternion_00060220 *out, Vector3 axis, float degrees);
    unsigned int func_000613F0(int index);
    float func_000619D0(int index, int axis);
    void func_00061F10();
    void func_00063BA0();
    __forceinline void setSprite(int idx, unsigned int slot, Vector3 pos, int angle, unsigned int color, float sx, float sy)
    {
        sprites_70[slot].pos.x = pos.x;
        sprites_70[slot].pos.y = pos.y;
        sprites_70[slot].pos.z = pos.z;
        sprites_70[slot].scaleX = sx;
        sprites_70[slot].scaleY = sy;
        sprites_70[slot].angle = angle;
        sprites_70[slot].color = color;
        sprites_70[slot].quad = slot;
        func_0005FAF0(slot, idx);
    }
};

// Builds billboarded quad-sprite entries (with morph blending and optional velocity/ring-buffer trails) into
// sprites_70 (+0x70) and quad UV vertices (+0x74), binds texture (+0x7d4), and renders via data_00251DAC.
void Object_00062390::func_00063BA0()
{
    Vector3 *morphTargets = morphTargets_5c;
    func_00061F10();
    if (activeCount_90 == 0) {
        return;
    }

    if (useMatrix_76c) {
        func_001BADB0(&matrix_d4);
    }

    int turn[4];
    turn[0] = (int)(angles[0] * 182.04445f);
    turn[1] = (int)(angles[1] * 182.04445f);
    turn[2] = (int)(angles[2] * 182.04445f);
    turn[3] = (int)(angles[3] * 182.04445f);
    func_001BAC50(turn, 0);

    Quaternion_00060220 made;
    Quaternion_00060220 rotation = *func_00060220(&made, axis, angles[3]);
    func_001BB7C0(&rotation);

    int vertCount = 0;
    for (int i = 0; i < activeCount_90; i++) {
        Sprite_00063BA0 *sprite = &sprites_70[vertCount];
        int idx = order_80[i];
        Particle_00063BA0 *p = particles_14d4[idx];
        Vector3 pos;
        if (morphBlend_58 > 0.0f && morphTargets_5c) {
            Vector3 *target = &morphTargets[p->targetIndex];
            float inv = 1.0f - morphBlend_58;
            pos.x = p->pos.x * inv + target->x * morphBlend_58;
            pos.y = target->y * morphBlend_58 + p->pos.y * inv;
            pos.z = target->z * morphBlend_58 + p->pos.z * inv;
        } else {
            pos.x = p->pos.x;
            pos.y = p->pos.y;
            pos.z = p->pos.z;
        }

        sprite->pos.x = pos.x;
        sprite->pos.y = pos.y;
        sprite->pos.z = pos.z;

        unsigned int color = func_000613F0(idx);
        int alpha = color >> 24;
        sprite->angle = (int)(p->angle * 182.04445f);
        sprite->scaleX = func_000619D0(idx, 0);
        sprite->scaleY = func_000619D0(idx, 1);
        sprite->color = color;
        sprite->quad = vertCount;
        func_0005FAF0(vertCount, idx);
        vertCount++;
        if (vertCount >= maxVerts_3c8) {
            break;
        }

        if (p->trailCount > 0) {
            Vector3 trailPos;
            int j;
            unsigned int trailColor;
            if (trailMode_3d4 == 0) {
                float stepX, stepY, stepZ;
                stepX = (p->pos.x - prevPos_14d8[idx].x) * p->trailScale / (float)trailDiv_3d8;
                stepY = (p->pos.y - prevPos_14d8[idx].y) * p->trailScale / (float)trailDiv_3d8;
                stepZ = (p->pos.z - prevPos_14d8[idx].z) * p->trailScale / (float)trailDiv_3d8;
                for (j = 0; j < p->trailCount; j++) {
                    trailPos.x = pos.x - stepX * (float)(j + 1);
                    trailPos.y = pos.y - stepY * (float)(j + 1);
                    trailPos.z = pos.z - stepZ * (float)(j + 1);
                    trailColor = ((int)((1.0f - (1.0f - fade_44c * 0.01f) * (float)(j + 1) / p->trailCount) * (float)alpha) << 24) | (color & 0xffffff);
                    int trailAngle = (int)(p->angle * 182.04445f);
                    setSprite(idx, vertCount, trailPos, trailAngle, trailColor, func_000619D0(idx, 0), func_000619D0(idx, 1));
                    vertCount++;
                    if (vertCount >= maxVerts_3c8) {
                        break;
                    }
                }
                if (j < trailDiv_3d8) {
                    break;
                }
            } else {
                for (j = 0; j < p->trailCount; j++) {
                    int ringIdx;
                    if (p->ringHead + j >= p->trailCount) {
                        ringIdx = p->ringHead - p->trailCount + j;
                    } else {
                        ringIdx = p->ringHead + j;
                    }
                    trailPos.x = p->ring[ringIdx].x;
                    trailPos.y = p->ring[ringIdx].y;
                    trailPos.z = p->ring[ringIdx].z;
                    trailColor = ((int)((1.0f - (1.0f - fade_44c * 0.01f) * (j + 1) / p->trailCount) * (float)alpha) << 24) | (color & 0xffffff);
                    int trailAngle = (int)(p->angle * 182.04445f);
                    setSprite(idx, vertCount, trailPos, trailAngle, trailColor, func_000619D0(idx, 0), func_000619D0(idx, 1));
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

    data_00251DAC->slot8(vertices_74, vertCount);
    data_00251DAC->slot6(sprites_70, vertCount, 0x20);

    if (data_00251D54 != data_00252790.func_0006E130(texture_7d4)) {
        data_00251D54 = data_00252790.func_0006E130(texture_7d4);
        data_00251D6C->slot81(0, data_00252790.func_0006E130(texture_7d4));
    }

    data_00251DAC->slot10(vertCount);
}
