extern "C" void *memset(void *destination, int value, unsigned int size);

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

void func_001BAA00();
void __fastcall func_001BAA50();
void __fastcall func_001BAC00(Vector3 *out, const Vector3 *in);
void __fastcall func_001BAC50(int *angles, int order);
void __fastcall func_001BB7C0(Quaternion_00060220 *rotation);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *from, const Vector3 *to);
float __fastcall func_0014C530(const Vector3 *a, const Vector3 *b);

extern unsigned short data_00251DC4;

struct Object_00066980 {
    float func_00066950();

    unsigned short randShort(unsigned short max)
    {
        data_00251DC4 = (unsigned short)(func_00066950() * max);
        if (data_00251DC4 >= max) {
            data_00251DC4 = max - 1;
        }
        return data_00251DC4;
    }
};

extern Object_00066980 data_00251F28;

struct Particle_00062520 {
    Vector3 pos;
    Vector3 dir;
    float speed;
    float spin_1c;
    Vector3 vel;
    int life;
    char unknown_30[8];
    float rot_38[3];
    float field_44[3];
    float field_50[3];
    float field_5c[3];
    char unknown_68[8];
    int trailCount;
    float trailScale;
    Vector3 *ring;
    int unknown_7c;
    short field_80;
    char unknown_82[6];

    Particle_00062520(Vector3 pos, Vector3 dir, float speed)
    {
        memset(this, 0, sizeof(*this));
        this->speed = speed;
        this->pos = pos;
        this->dir = dir;
        this->vel.x = this->dir.x * speed;
        this->vel.y = this->dir.y * speed;
        this->vel.z = this->dir.z * speed;
    }
};

struct Object_00062390 {
    char unknown_000[0x4c];
    int count_4c;
    char unknown_050[0x10];
    Vector3 prevOrigin_60;
    char unknown_06c[0x18];
    float *values_84;
    Vector3 *vec_88;
    unsigned char *bytes_8c;
    char unknown_090[0x90];
    float angle_120;
    char unknown_124[0x158];
    Vector3 position_27c;
    Vector3 direction_288;
    char unknown_294[0x24];
    float value_2b8;
    char unknown_2bc[0x20];
    float randVec_2dc[3];
    char unknown_2e8[0x90];
    float radiusMax_378;
    char unknown_37c[0x18];
    float spreadAngle_394;
    int lifeBase_398;
    float speedBase_39c;
    float speedSpread_3a0;
    float inheritVel_3a4;
    float base_3a8;
    char unknown_3ac[8];
    float base_3b4;
    char unknown_3b8[4];
    unsigned short count_3bc;
    short unknown_3be;
    int base_3c0;
    int flag_3c4;
    int maxParticles_3c8;
    char unknown_3cc[0xc];
    int trailBase_3d8;
    float trailScaleBase_3dc;
    int mode_3e0;
    int unknown_3e4;
    int randAngle_3e8;
    char unknown_3ec[0x20];
    float base_40c[3];
    float base_418[3];
    float base_424[3];
    char unknown_430[0x20];
    float spread_450;
    float value_454;
    char unknown_458[0x308];
    int spin_760;
    int radial_764;
    char unknown_768[0x10];
    int local_778;
    char unknown_77c[8];
    unsigned int lifeSpread_784;
    int unknown_788;
    float spread_78c;
    int unknown_790;
    unsigned int trailSpread_794;
    float trailScaleSpread_798;
    unsigned int spread_79c;
    float spread_7a0[3];
    float spread_7ac[3];
    float spread_7b8[3];
    int uniform_7c4;
    char unknown_7c8[0xd0c];
    Particle_00062520 **particles_14d4;
    Vector3 *prevPos_14d8;
    float *value_14dc;
    char unknown_14e0[0x20];
    float emitAngles_1500[3];

    Vector3 *func_0005FDB0(Vector3 *out, Vector3 direction);
    Quaternion_00060220 *func_00060220(Quaternion_00060220 *out, Vector3 axis, float degrees);
    Vector3 *func_00061C10(Vector3 *out, Vector3 direction);
    int func_00062520();
};

// Spawns a new particle into the first free slot of particles_14d4 (+0x14d4), computing its initial position
// (func_00061C10), spread/radial emission direction, randomized speed/life/trail/scale/rotation parameters,
// and ring-buffer trail positions; returns the allocated slot index or -1 if full.
int Object_00062390::func_00062520()
{
    int i;
    Vector3 tilted;
    int turn[3];
    Vector3 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    Vector3 pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;

    int idx;
    for (idx = 0; idx < maxParticles_3c8; idx++) {
        if (particles_14d4[idx] == 0) {
            break;
        }
    }
    if (idx >= maxParticles_3c8) {
        return -1;
    }

    Vector3 dir = direction_288;
    func_001BAA00();
    i = 0;
    do {
        turn[i] = (int)(emitAngles_1500[i] * 182.04445f);
        i++;
    } while (i <= 2);
    func_001BAC50(turn, 0);
    func_001BAC00(&dir, &dir);
    func_001BAA50();

    {
        Vector3 made;
        pos = *func_00061C10(&made, dir);
    }
    prevPos_14d8[idx] = pos;

    Vector3 emitDir;
    if (radial_764 == 0) {
        Vector3 normal;
        {
            Vector3 made;
            normal = *func_0005FDB0(&made, dir);
        }
        float spread;
        if (spin_760 == 0) {
            spread = data_00251F28.func_00066950() * spreadAngle_394 * 0.5f;
        } else {
            float dist;
            if (local_778 == 0) {
                dist = func_0014C530(&pos, &position_27c);
            } else {
                dist = func_0014C530(&pos, &zero);
            }
            spread = (dist / radiusMax_378) * (spreadAngle_394 * 0.5f);
        }
        Quaternion_00060220 q;
        {
            Quaternion_00060220 made;
            q = *func_00060220(&made, normal, spread);
        }
        func_001BAA00();
        func_001BB7C0(&q);
        func_001BAC00(&tilted, &dir);
        func_001BAA50();

        if (spin_760 == 0) {
            Quaternion_00060220 made;
            q = *func_00060220(&made, dir, data_00251F28.func_00066950() * 360.0f);
        } else {
            Quaternion_00060220 made;
            q = *func_00060220(&made, dir, angle_120 + 90.0f);
        }
        func_001BAA00();
        func_001BB7C0(&q);
        func_001BAC00(&emitDir, &tilted);
        func_001BAA50();
        func_0014C410(&emitDir, &emitDir);
    } else {
        if (local_778 == 0) {
            func_0014C4C0(&emitDir, &pos, &position_27c);
        } else {
            emitDir = pos;
        }
        func_0014C410(&emitDir, &emitDir);
    }

    value_14dc[idx] = value_454 * value_2b8 * 0.5f;

    for (i = 0; i < 3; i++) {
        if (randVec_2dc[i] != 0.0f) {
            ((float *)&vec_88[idx])[i] = data_00251F28.func_00066950() * randVec_2dc[i] - randVec_2dc[i] * 0.5f;
        } else {
            ((float *)&vec_88[idx])[i] = 0.0f;
        }
    }
    if (uniform_7c4 != 0) {
        vec_88[idx].y = vec_88[idx].x;
        vec_88[idx].z = vec_88[idx].x;
    }

    particles_14d4[idx] = new Particle_00062520(
        pos, emitDir, data_00251F28.func_00066950() * speedSpread_3a0 + speedBase_39c - speedSpread_3a0 * 0.5f);

    particles_14d4[idx]->spin_1c =
        data_00251F28.func_00066950() * spread_78c + base_3a8 - spread_78c * 0.5f;

    if (trailSpread_794 != 0) {
        particles_14d4[idx]->trailCount =
            (int)(data_00251F28.func_00066950() * (float)trailSpread_794 + trailBase_3d8 -
                  (float)trailSpread_794 * 0.5f);
        if (particles_14d4[idx]->trailCount < 0) {
            particles_14d4[idx]->trailCount = 0;
        }
    } else {
        particles_14d4[idx]->trailCount = trailBase_3d8;
    }

    if (trailScaleSpread_798 != 0.0f) {
        particles_14d4[idx]->trailScale =
            data_00251F28.func_00066950() * trailScaleSpread_798 + trailScaleBase_3dc -
            trailScaleSpread_798 * 0.5f;
        if (particles_14d4[idx]->trailScale < 0.0f) {
            particles_14d4[idx]->trailScale = 0.0f;
        }
    } else {
        particles_14d4[idx]->trailScale = trailScaleBase_3dc;
    }

    if (spread_79c != 0) {
        particles_14d4[idx]->field_80 =
            (short)(int)(data_00251F28.func_00066950() * (float)spread_79c + base_3c0 -
                         (float)spread_79c * 0.5f);
    } else {
        particles_14d4[idx]->field_80 = (short)base_3c0;
    }

    if (inheritVel_3a4 > 0.0f) {
        particles_14d4[idx]->vel.x += position_27c.x - prevOrigin_60.x;
        particles_14d4[idx]->vel.y += position_27c.y - prevOrigin_60.y;
        particles_14d4[idx]->vel.z += position_27c.z - prevOrigin_60.z;
    }

    if (lifeSpread_784 != 0) {
        particles_14d4[idx]->life =
            (int)(data_00251F28.func_00066950() * (float)lifeSpread_784 + lifeBase_398 -
                  (float)(lifeSpread_784 / 2));
        if (particles_14d4[idx]->life < 1) {
            particles_14d4[idx]->life = 1;
        }
    } else {
        particles_14d4[idx]->life = lifeBase_398;
    }

    if (particles_14d4[idx]->trailCount > 0) {
        particles_14d4[idx]->ring = new Vector3[particles_14d4[idx]->trailCount];
        for (i = 0; i < particles_14d4[idx]->trailCount; i++) {
            particles_14d4[idx]->ring[i] = pos;
        }
    }

    count_4c++;

    if (mode_3e0 == 2 || mode_3e0 == 1) {
        if (flag_3c4 != 0) {
            bytes_8c[idx] = (unsigned char)data_00251F28.randShort(count_3bc);
        } else {
            bytes_8c[idx] = 0;
        }
    }

    for (i = 0; i <= 2; i++) {
        if (randAngle_3e8 != 0) {
            particles_14d4[idx]->rot_38[i] = (float)data_00251F28.randShort(360);
        } else {
            particles_14d4[idx]->rot_38[i] = 0.0f;
        }
    }

    for (i = 0; i < 3; i++) {
        if (spread_7b8[i] != 0.0f) {
            particles_14d4[idx]->field_44[i] =
                data_00251F28.func_00066950() * spread_7b8[i] + base_40c[i] - spread_7b8[i] * 0.5f;
        } else {
            particles_14d4[idx]->field_44[i] = base_40c[i];
        }
    }

    for (i = 0; i < 3; i++) {
        if (spread_7a0) {
            particles_14d4[idx]->field_50[i] =
                data_00251F28.func_00066950() * spread_7a0[i] + base_418[i] - spread_7a0[i] * 0.5f;
        } else {
            particles_14d4[idx]->field_50[i] = base_418[i];
        }
    }

    for (i = 0; i < 3; i++) {
        if (spread_7ac) {
            particles_14d4[idx]->field_5c[i] =
                data_00251F28.func_00066950() * spread_7ac[i] + base_424[i] - spread_7ac[i] * 0.5f;
        } else {
            particles_14d4[idx]->field_5c[i] = base_424[i];
        }
    }

    if (spread_450 != 0.0f) {
        values_84[idx] = data_00251F28.func_00066950() * spread_450 + base_3b4 - spread_450 * 0.5f;
    } else {
        values_84[idx] = base_3b4;
    }

    return idx;
}
