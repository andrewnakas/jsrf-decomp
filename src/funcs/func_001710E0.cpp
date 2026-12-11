/* const: 0x10000 */
/* const: 0x20000 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct Vec3_001710E0 {
    float x;
    float y;
    float z;
};

struct Pair_001710E0 {
    unsigned long a;
    unsigned long b;
};

struct Block2_001710E0 {
    unsigned long w[2];
};

struct Block5_001710E0 {
    unsigned long w[5];
};

struct Block6_001710E0 {
    unsigned long w[6];
};

struct Block9_001710E0 {
    unsigned long w[9];
};

struct Block10_001710E0 {
    unsigned long w[10];
};

struct Block11_001710E0 {
    unsigned long w[11];
};

struct Block13_001710E0 {
    unsigned long w[13];
};

struct Block30_001710E0 {
    unsigned long w[30];
};

struct Block94_001710E0 {
    unsigned long w[94];
};

struct Params3D_001710E0 {
    unsigned long size;
    Vec3_001710E0 vec0;
    Vec3_001710E0 vec1;
    unsigned long inside;
    unsigned long outside;
    Vec3_001710E0 cone;
    long f30;
    float f34;
    float f38;
    unsigned long f3c;
    float f40;
    float f44;
    float f48;
};

struct SubData_001710E0 {
    unsigned long w[9];
};

struct MixList_001710E0 {
    unsigned long count;
    Pair_001710E0 *pairs;
};

struct Fx_001710E0 {
    unsigned long size;
    unsigned long flags;
    unsigned long index;
    unsigned long pairCount;
    Pair_001710E0 *pairs;
    Block2_001710E0 b14;
    Block2_001710E0 b1c;
    Block11_001710E0 b24;
    unsigned long w50;
    unsigned long w54;
    Block2_001710E0 b58;
    Block2_001710E0 b60;
    Block30_001710E0 b68;
    Block94_001710E0 be0;
    Vec3_001710E0 b258;
    Block5_001710E0 b264;
    Block5_001710E0 b278;
    Block13_001710E0 b28c;
    Block9_001710E0 b2c0;
    Block6_001710E0 b2e4;
    Block6_001710E0 b2fc;
    Block10_001710E0 b314;
    Block6_001710E0 b33c;
};

struct FxState_001710E0 {
    unsigned long flags;
    unsigned long unknown_04;
    MixList_001710E0 mixList;
    Block2_001710E0 b10;
    Block2_001710E0 b18;
    Block11_001710E0 b20;
    unsigned long w4c;
    unsigned long w50;
    Block2_001710E0 b54;
    Block2_001710E0 b5c;
    Block30_001710E0 b64;
    Block94_001710E0 bdc;
    Vec3_001710E0 b254;
    Block5_001710E0 b260;
    Block5_001710E0 b274;
    Block13_001710E0 b288;
    Block9_001710E0 b2bc;
    Block6_001710E0 b2e0;
    Block6_001710E0 b2f8;
    Block10_001710E0 b310;
    Block6_001710E0 b338;
};

struct StreamInfo_001710E0 {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08;
    unsigned long unknown_0c;
    unsigned long value_10;
    unsigned long value_14;
    unsigned long value_18;
    unsigned long unknown_1c[5];
};

struct Format_001710E0 {
    unsigned long unknown_00;
    unsigned long unknown_04;
    unsigned long rate;
};

struct Stream_001710E0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall slot10(StreamInfo_001710E0 *info);
};

struct Params_001710E0 {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08;
    long volume;
    long pan;
    unsigned long value_14;
    unsigned long value_18;
    unsigned long value_1c;
    unsigned long value_20;
    unsigned long value_24;
    unsigned long unknown_28;
    unsigned long value_2c;
    unsigned long value_30;
    unsigned long value_34;
    unsigned long subFlags;
    SubData_001710E0 *subData;
    Fx_001710E0 *fx;
    Params3D_001710E0 *params3d;
};

long __stdcall func_0019FE5C(void *object, void *params, unsigned long apply);
long __stdcall func_0019FF5D(void *object, float x, float y, float z, unsigned long apply);
long __stdcall func_0019FF92(void *object, float x, float y, float z, unsigned long apply);
long __stdcall func_0019FE7C(void *object, unsigned long inside, unsigned long outside, unsigned long apply);
long __stdcall func_0019FEA0(void *object, float x, float y, float z, unsigned long apply);
long __stdcall func_0019FED5(void *object, long value, unsigned long apply);
long __stdcall func_0019FF19(void *object, float value, unsigned long apply);
long __stdcall func_0019FEF5(void *object, float value, unsigned long apply);
long __stdcall func_0019FF3D(void *object, unsigned long value, unsigned long apply);
long __stdcall func_0019FFC7(void *object, float value, unsigned long apply);
long __stdcall func_001A000F(void *object, float value, unsigned long apply);
long __stdcall func_0019FFEB(void *object, float value, unsigned long apply);
long __stdcall func_001A0033(void *object, void *subData, unsigned long apply);
long __stdcall func_0019F160(void *object, void *mixList);
long __stdcall func_0019F0AA(void *device, unsigned long effect, unsigned long offset, void *data, unsigned long size, unsigned long flags);
long __stdcall func_0019F0F0(void *object, void *data);
long __stdcall func_0019F10C(void *object, void *data);
long __stdcall func_0019F128(void *object, void *data);

struct Target3D_001710E0 {
    long __stdcall call_0019FE5C(Params3D_001710E0 *params, unsigned long apply)
    {
        return func_0019FE5C(this, params, apply);
    }
    long __stdcall call_0019FF5D(float x, float y, float z, unsigned long apply)
    {
        return func_0019FF5D(this, x, y, z, apply);
    }
    long __stdcall call_0019FF92(float x, float y, float z, unsigned long apply)
    {
        return func_0019FF92(this, x, y, z, apply);
    }
    long __stdcall call_0019FE7C(unsigned long inside, unsigned long outside, unsigned long apply)
    {
        return func_0019FE7C(this, inside, outside, apply);
    }
    long __stdcall call_0019FEA0(float x, float y, float z, unsigned long apply)
    {
        return func_0019FEA0(this, x, y, z, apply);
    }
    long __stdcall call_0019FED5(long value, unsigned long apply)
    {
        return func_0019FED5(this, value, apply);
    }
    long __stdcall call_0019FF19(float value, unsigned long apply)
    {
        return func_0019FF19(this, value, apply);
    }
    long __stdcall call_0019FEF5(float value, unsigned long apply)
    {
        return func_0019FEF5(this, value, apply);
    }
    long __stdcall call_0019FF3D(unsigned long value, unsigned long apply)
    {
        return func_0019FF3D(this, value, apply);
    }
    long __stdcall call_0019FFC7(float value, unsigned long apply)
    {
        return func_0019FFC7(this, value, apply);
    }
    long __stdcall call_001A000F(float value, unsigned long apply)
    {
        return func_001A000F(this, value, apply);
    }
    long __stdcall call_0019FFEB(float value, unsigned long apply)
    {
        return func_0019FFEB(this, value, apply);
    }
};

struct Object_001E3C08 {
    virtual void slot0();
    virtual long __stdcall func_001710E0(void *argument);

    long __stdcall func_00170890(long position);
    long __stdcall func_001708F0(long value);

    char unknown_04[8];
    void *device;
    void *unknown_10;
    Target3D_001710E0 *flag3d;
    char unknown_18[4];
    unsigned long unknown_1c;
    char unknown_20[0x10];
    Params_001710E0 deferredParams;
    Params3D_001710E0 params3d;
    SubData_001710E0 subData;
    char unknown_e8[0xc];
    Format_001710E0 *format;
    char unknown_f8[0x18];
    unsigned long unknown_110;
    char unknown_114[0x18];
    Stream_001710E0 *stream;
    char unknown_130[0x2b8];
    FxState_001710E0 fxState;
};

// Applies selected sound parameters (deferred queue, volume, pan, 3D settings, stream metrics,
// sub-parameters, and DSP effect blocks) from the 0x48-byte descriptor in `argument`.
long __stdcall Object_001E3C08::func_001710E0(void *argument)
{
    long result;
    if (unknown_10) {
        Params_001710E0 *params = (Params_001710E0 *)argument;
        if (params && params->size == 0x48) {
            if (params->flags & 0x80000000) {
                deferredParams = *params;
                deferredParams.flags &= 0x7fffffff;
                result = 0;
            } else {
                result = 0;
                deferredParams.flags = 0;
                if (params->flags & 1)
                    result = 0x80004001;
                if (params->flags & 2)
                    result = func_00170890(params->volume);
                if (params->flags & 4)
                    result = func_001708F0(params->pan);
                if ((params->flags & 0x7f8) && flag3d) {
                    Params3D_001710E0 *p3d = params->params3d;
                    if ((params->flags & 0x7f8) == 0x7f8) {
                        params3d = *p3d;
                        result = flag3d->call_0019FE5C(p3d, 1);
                    } else if (p3d && p3d->size == 0x4c) {
                        if (params->flags & 8) {
                            params3d.vec0 = p3d->vec0;
                            result = flag3d->call_0019FF5D(p3d->vec0.x, p3d->vec0.y, p3d->vec0.z, 1);
                        }
                        if (params->flags & 0x10) {
                            params3d.vec1 = p3d->vec1;
                            result = flag3d->call_0019FF92(p3d->vec1.x, p3d->vec1.y, p3d->vec1.z, 1);
                        }
                        if (params->flags & 0x20) {
                            params3d.inside = p3d->inside;
                            params3d.outside = p3d->outside;
                            result = flag3d->call_0019FE7C(p3d->inside, p3d->outside, 1);
                        }
                        if (params->flags & 0x40) {
                            params3d.cone = p3d->cone;
                            result = flag3d->call_0019FEA0(p3d->cone.x, p3d->cone.y, p3d->cone.z, 1);
                        }
                        if (params->flags & 0x80) {
                            params3d.f30 = p3d->f30;
                            result = flag3d->call_0019FED5(p3d->f30, 1);
                        }
                        if (params->flags & 0x100) {
                            params3d.f34 = p3d->f34;
                            result = flag3d->call_0019FF19(p3d->f34, 1);
                        }
                        if (params->flags & 0x200) {
                            params3d.f38 = p3d->f38;
                            result = flag3d->call_0019FEF5(p3d->f38, 1);
                        }
                        if (params->flags & 0x400) {
                            params3d.f3c = p3d->f3c;
                            result = flag3d->call_0019FF3D(p3d->f3c, 1);
                        }
                        if (params->flags & 0x40) {
                            params3d.f40 = p3d->f40;
                            result = flag3d->call_0019FFC7(p3d->f40, 1);
                        }
                        if (params->flags & 0x80) {
                            params3d.f44 = p3d->f44;
                            result = flag3d->call_001A000F(p3d->f44, 1);
                        }
                        if (params->flags & 0x100) {
                            params3d.f48 = p3d->f48;
                            result = flag3d->call_0019FFEB(p3d->f48, 1);
                        }
                    } else {
                        result = 0x80070057;
                    }
                }
                if (params->flags & 0x1000)
                    unknown_110 = params->value_18;
                if (params->flags & 0x2000) {
                    StreamInfo_001710E0 info;
                    memset(&info, 0, sizeof(info));
                    info.size = 0x30;
                    info.flags = 4;
                    info.value_10 = params->value_1c;
                    result = stream->slot10(&info);
                }
                if (params->flags & 0x4000) {
                    StreamInfo_001710E0 info;
                    memset(&info, 0, sizeof(info));
                    info.size = 0x30;
                    info.flags = 8;
                    if (params->flags & 0x2000000)
                        info.value_14 = params->value_20;
                    else
                        info.value_14 = (format->rate * params->value_20) / 1000;
                    result = stream->slot10(&info);
                }
                if (params->flags & 0x8000) {
                    StreamInfo_001710E0 info;
                    memset(&info, 0, sizeof(info));
                    info.size = 0x30;
                    info.flags = 0x10;
                    if (params->flags & 0x2000000)
                        info.value_18 = params->value_24;
                    else
                        info.value_18 = (format->rate * params->value_24) / 1000;
                    result = stream->slot10(&info);
                }
                if ((params->flags & 0x10000) && params->value_34 == 3 && params->subFlags && params->subData &&
                    (unknown_1c & 0x10)) {
                    deferredParams.subFlags |= params->subFlags;
                    if (!(params->subFlags & 0x40000000)) {
                        SubData_001710E0 *sub = params->subData;
                        if ((params->subFlags & 0x1ff) == 0x1ff) {
                            subData = *sub;
                        } else {
                            if (params->subFlags & 1)
                                subData.w[0] = sub->w[0];
                            if (params->subFlags & 2)
                                subData.w[1] = sub->w[1];
                            if (params->subFlags & 4)
                                subData.w[2] = sub->w[2];
                            if (params->subFlags & 8)
                                subData.w[3] = sub->w[3];
                            if (params->subFlags & 0x10)
                                subData.w[4] = sub->w[4];
                            if (params->subFlags & 0x60) {
                                subData.w[5] = sub->w[5];
                                subData.w[6] = sub->w[6];
                            } else if (params->subFlags & 0x20) {
                                subData.w[5] = sub->w[5];
                            } else if (params->subFlags & 0x40) {
                                subData.w[6] = sub->w[6];
                            }
                            if (params->subFlags & 0x180) {
                                subData.w[7] = sub->w[7];
                            } else if (params->subFlags & 0x80) {
                                subData.w[7] = sub->w[7];
                            } else if (params->subFlags & 0x100) {
                                subData.w[8] = sub->w[8];
                            }
                        }
                        func_001A0033(unknown_10, &subData, 1);
                    }
                }
                if (params->flags & 0x20000) {
                    Fx_001710E0 *fx = params->fx;
                    if (fx && fx->size == 0x354) {
                        if (unknown_10 && fx->pairCount) {
                            fxState.mixList.count = fx->pairCount;
                            for (unsigned long i = 0; i < fx->pairCount; i++)
                                fxState.mixList.pairs[i] = fx->pairs[i];
                            func_0019F160(unknown_10, &fxState.mixList);
                        }
                        if (fx->flags & 1) {
                            fxState.b10 = fx->b14;
                            func_0019F0AA(device, fx->index, 0x20, &fxState.b10, 8, 0);
                        }
                        if (fx->flags & 2) {
                            fxState.b18 = fx->b1c;
                            func_0019F0AA(device, fx->index, 0x28, &fxState.b18, 8, 0);
                        }
                        if (fx->flags & 4) {
                            fxState.b20 = fx->b24;
                            func_0019F0AA(device, fx->index, 0x1c, &fxState.b20, 0x2c, 0);
                        }
                        if (fx->flags & 8) {
                            fxState.w4c = fx->w50;
                            func_0019F0AA(device, fx->index, 0x1c, &fxState.w4c, 4, 0);
                        }
                        if (fx->flags & 0x10) {
                            fxState.w50 = fx->w54;
                            func_0019F0AA(device, fx->index, 0x24, &fxState.w50, 4, 0);
                        }
                        if (fx->flags & 0x20) {
                            fxState.b54 = fx->b58;
                            func_0019F0AA(device, fx->index, 0x20, &fxState.b54, 8, 0);
                        }
                        if (fx->flags & 0x40) {
                            fxState.b5c = fx->b60;
                            func_0019F0AA(device, fx->index, 0x28, &fxState.b5c, 8, 0);
                        }
                        if (fx->flags & 0x80) {
                            fxState.b64 = fx->b68;
                            func_0019F0AA(device, fx->index, 0x48, &fxState.b64, 0x78, 0);
                        }
                        if (fx->flags & 0x100) {
                            fxState.bdc = fx->be0;
                            func_0019F0AA(device, fx->index, 0xa8, &fxState.bdc, 0x178, 0);
                        }
                        if (fx->flags & 0x200) {
                            fxState.b254 = fx->b258;
                            func_0019F0AA(device, fx->index, 0x1c, &fxState.b254, 0xc, 0);
                        }
                        if (fx->flags & 0x400) {
                            fxState.b260 = fx->b264;
                            func_0019F0AA(device, fx->index, 0x1c, &fxState.b260, 0x14, 0);
                        }
                        if (fx->flags & 0x800) {
                            fxState.b274 = fx->b278;
                            func_0019F0AA(device, fx->index, 0x24, &fxState.b274, 0x14, 0);
                        }
                        if (fx->flags & 0x1000) {
                            fxState.b288 = fx->b28c;
                            func_0019F0AA(device, fx->index, 0x30, &fxState.b288, 0x34, 0);
                        }
                        if (fx->flags & 0x2000) {
                            fxState.b2bc = fx->b2c0;
                            func_0019F0AA(device, fx->index, 0x38, &fxState.b2bc, 0x24, 0);
                        }
                        if (fx->flags & 0x4000) {
                            fxState.b2e0 = fx->b2e4;
                            func_0019F0AA(device, fx->index, 0x1c, &fxState.b2e0, 0x18, 0);
                        }
                        if (fx->flags & 0x8000) {
                            fxState.b2f8 = fx->b2fc;
                            func_0019F0F0(unknown_10, &fxState.b2f8);
                        }
                        if (fx->flags & 0x10000) {
                            fxState.b310 = fx->b314;
                            func_0019F10C(unknown_10, &fxState.b310);
                        }
                        if (fx->flags & 0x20000) {
                            fxState.b338 = fx->b33c;
                            func_0019F128(unknown_10, &fxState.b338);
                        }
                    }
                }
            }
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
