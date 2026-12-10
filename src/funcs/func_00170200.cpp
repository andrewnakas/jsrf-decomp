/* const: 0x10000 */
/* const: 0x20000 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

long __stdcall func_0019F083(void *device, unsigned long effect, unsigned long offset, void *data, unsigned long size);

struct Vec3_00170200 {
    unsigned long x;
    unsigned long y;
    unsigned long z;
};

struct Block2_00170200 {
    unsigned long w[2];
};

struct Block6_00170200 {
    unsigned long w[6];
};

struct Block10_00170200 {
    unsigned long w[10];
};

struct Block11_00170200 {
    unsigned long w[11];
};

struct Block30_00170200 {
    unsigned long w[30];
};

struct Block94_00170200 {
    unsigned long w[94];
};

struct Params3D_00170200 {
    unsigned long size;
    Vec3_00170200 vec0;
    Vec3_00170200 vec1;
    unsigned long inside;
    unsigned long outside;
    Vec3_00170200 cone;
    unsigned long f30;
    unsigned long f34;
    unsigned long f38;
    unsigned long f3c;
    unsigned long f40;
    unsigned long f44;
    unsigned long f48;
};

struct SubData_00170200 {
    unsigned long w[9];
};

struct Fx_00170200 {
    unsigned long size;
    unsigned long flags;
    unsigned long index;
    unsigned long w0c;
    unsigned long w10;
    Block2_00170200 b14;
    Block2_00170200 b1c;
    Block11_00170200 b24;
    unsigned long w50;
    unsigned long w54;
    Block2_00170200 b58;
    Block2_00170200 b60;
    Block30_00170200 b68;
    Block94_00170200 be0;
    Vec3_00170200 b258;
    char unknown_264[0x98];
    Block6_00170200 b2fc;
    Block10_00170200 b314;
    Block6_00170200 b33c;
};

struct FxState_00170200 {
    unsigned long flags;
    unsigned long unknown_04;
    unsigned long w08;
    unsigned long w0c;
    Block2_00170200 b10;
    Block2_00170200 b18;
    Block11_00170200 b20;
    unsigned long w4c;
    unsigned long w50;
    Block2_00170200 b54;
    Block2_00170200 b5c;
    Block30_00170200 b64;
    Block94_00170200 bdc;
    Vec3_00170200 b254;
    char unknown_260[0x98];
    Block6_00170200 b2f8;
    Block10_00170200 b310;
    Block6_00170200 b338;
};

struct StreamInfo_00170200 {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08;
    unsigned long unknown_0c;
    unsigned long value_10;
    unsigned long value_14;
    unsigned long value_18;
    unsigned long unknown_1c[5];
};

struct Format_00170200 {
    unsigned long unknown_00;
    unsigned long unknown_04;
    unsigned long rate;
};

struct Stream_00170200 {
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
    virtual void slot10();
    virtual long __stdcall slot11(StreamInfo_00170200 *info);
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual long __stdcall slot21(unsigned long a, unsigned long b, unsigned long *pos);
};

struct Params_00170200 {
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
    SubData_00170200 *subData;
    Fx_00170200 *fx;
    Params3D_00170200 *params3d;
};

struct Object_001E3C08 {
    virtual void slot0();
    virtual long __stdcall func_00170200(void *argument);

    long __stdcall func_0016FE20(long *position);
    long __stdcall func_0016FE80(long *value);

    char unknown_04[8];
    void *device;
    void *unknown_10;
    void *flag3d;
    char unknown_18[0x60];
    Params3D_00170200 params3d;
    SubData_00170200 subData;
    char unknown_e8[0xc];
    Format_00170200 *format;
    char unknown_f8[0x18];
    unsigned long unknown_110;
    char unknown_114[0x18];
    Stream_00170200 *stream;
    char unknown_130[0x2b8];
    FxState_00170200 fxState;
};

// Queries selected sound parameters (volume, pan, 3D settings, stream metrics, sub-parameters,
// and DSP effect blocks via func_0019F083) into the 0x48-byte descriptor in `argument`.
long __stdcall Object_001E3C08::func_00170200(void *argument)
{
    long result;
    if (unknown_10) {
        Params_00170200 *params = (Params_00170200 *)argument;
        if (params && params->size == 0x48) {
            result = 0;
            if (params->flags & 1)
                result = 0x80004001;
            if (params->flags & 2)
                result = func_0016FE20(&params->volume);
            if (params->flags & 4)
                result = func_0016FE80(&params->pan);
            if ((params->flags & 0x7f8) && flag3d) {
                Params3D_00170200 *p3d = params->params3d;
                if ((params->flags & 0x7f8) == 0x7f8) {
                    *p3d = params3d;
                } else if (p3d && p3d->size == 0x4c) {
                    if (params->flags & 8)
                        p3d->vec0 = params3d.vec0;
                    if (params->flags & 0x10)
                        p3d->vec1 = params3d.vec1;
                    if (params->flags & 0x20) {
                        p3d->inside = params3d.inside;
                        p3d->outside = params3d.outside;
                    }
                    if (params->flags & 0x40)
                        p3d->cone = params3d.cone;
                    if (params->flags & 0x80)
                        p3d->f30 = params3d.f30;
                    if (params->flags & 0x100)
                        p3d->f34 = params3d.f34;
                    if (params->flags & 0x200)
                        p3d->f38 = params3d.f38;
                    if (params->flags & 0x400)
                        p3d->f3c = params3d.f3c;
                    if (params->flags & 0x40)
                        p3d->f40 = params3d.f40;
                    if (params->flags & 0x80)
                        p3d->f44 = params3d.f44;
                    if (params->flags & 0x100)
                        p3d->f48 = params3d.f48;
                }
            }
            if (params->flags & 0x1000)
                params->value_18 = unknown_110;
            if (params->flags & 0x2000) {
                StreamInfo_00170200 info;
                memset(&info, 0, sizeof(info));
                info.size = 0x30;
                info.flags = 4;
                stream->slot11(&info);
                params->value_1c = info.value_10;
            }
            if (params->flags & 0x4000) {
                StreamInfo_00170200 info;
                memset(&info, 0, sizeof(info));
                info.size = 0x30;
                info.flags = 8;
                stream->slot11(&info);
                if (params->flags & 0x2000000)
                    params->value_20 = info.value_14;
                else
                    params->value_20 = info.value_14 * 1000 / format->rate;
            }
            if (params->flags & 0x8000) {
                StreamInfo_00170200 info;
                memset(&info, 0, sizeof(info));
                info.size = 0x30;
                info.flags = 0x10;
                stream->slot11(&info);
                if (params->flags & 0x2000000)
                    params->value_24 = info.value_18;
                else
                    params->value_24 = info.value_18 * 1000 / format->rate;
            }
            if (params->flags & 0x1000000)
                params->value_2c = 0;
            if (params->flags & 0x800000) {
                unsigned long pos;
                stream->slot21(0, 0, &pos);
                if (params->flags & 0x2000000)
                    params->value_30 = pos;
                else
                    params->value_30 = (unsigned long)((__int64)((unsigned __int64)pos * 1000) / format->rate);
            }
            if (params->flags & 0x800)
                params->value_14 = 3;
            if ((params->flags & 0x10000) && params->value_34 == 3 && params->subFlags) {
                SubData_00170200 *sub = params->subData;
                if (sub && !(params->subFlags & 0x40000000)) {
                    if ((params->subFlags & 0x1ff) == 0x1ff) {
                        *sub = subData;
                    } else {
                        if (params->subFlags & 1)
                            sub->w[0] = subData.w[0];
                        if (params->subFlags & 2)
                            sub->w[1] = subData.w[1];
                        if (params->subFlags & 4)
                            sub->w[2] = subData.w[2];
                        if (params->subFlags & 8)
                            sub->w[3] = subData.w[3];
                        if (params->subFlags & 0x10)
                            sub->w[4] = subData.w[4];
                        if (params->subFlags & 0x60) {
                            sub->w[5] = subData.w[5];
                            sub->w[6] = subData.w[6];
                        } else if (params->subFlags & 0x20) {
                            sub->w[5] = subData.w[5];
                        } else if (params->subFlags & 0x40) {
                            sub->w[6] = subData.w[6];
                        }
                        if (params->subFlags & 0x180) {
                            sub->w[7] = subData.w[7];
                            sub->w[8] = subData.w[8];
                        } else if (params->subFlags & 0x80) {
                            sub->w[7] = subData.w[7];
                        } else if (params->subFlags & 0x100) {
                            sub->w[8] = subData.w[8];
                        }
                    }
                }
            }
            if (params->flags & 0x20000) {
                Fx_00170200 *fx = params->fx;
                if (fx && fx->size == 0x354) {
                    fx->w0c = fxState.w08;
                    fx->w10 = fxState.w0c;
                    if (fx->flags & 0x80000000)
                        fx->flags = fxState.flags;
                    if (fx->flags & 1) {
                        func_0019F083(device, fx->index, 0x20, &fxState.b10, 8);
                        fx->b14 = fxState.b10;
                    }
                    if (fx->flags & 2) {
                        func_0019F083(device, fx->index, 0x28, &fxState.b18, 8);
                        fx->b1c = fxState.b18;
                    }
                    if (fx->flags & 4) {
                        func_0019F083(device, fx->index, 0x1c, &fxState.b20, 0x2c);
                        fx->b24 = fxState.b20;
                    }
                    if (fx->flags & 8) {
                        func_0019F083(device, fx->index, 0x1c, &fxState.w4c, 4);
                        fx->w50 = fxState.w4c;
                    }
                    if (fx->flags & 0x10) {
                        func_0019F083(device, fx->index, 0x24, &fxState.w50, 4);
                        fx->w54 = fxState.w50;
                    }
                    if (fx->flags & 0x20) {
                        func_0019F083(device, fx->index, 0x20, &fxState.b54, 8);
                        fx->b58 = fxState.b54;
                    }
                    if (fx->flags & 0x40) {
                        func_0019F083(device, fx->index, 0x28, &fxState.b5c, 8);
                        fx->b60 = fxState.b5c;
                    }
                    if (fx->flags & 0x80) {
                        func_0019F083(device, fx->index, 0x48, &fxState.b64, 0x78);
                        fx->b68 = fxState.b64;
                    }
                    if (fx->flags & 0x100) {
                        func_0019F083(device, fx->index, 0xa8, &fxState.bdc, 0x178);
                        fx->be0 = fxState.bdc;
                    }
                    if (fx->flags & 0x200) {
                        func_0019F083(device, fx->index, 0x1c, &fxState.b254, 0xc);
                        fx->b258 = fxState.b254;
                    }
                    if (fx->flags & 0x8000)
                        fx->b2fc = fxState.b2f8;
                    if (fx->flags & 0x10000)
                        fx->b314 = fxState.b310;
                    if (fx->flags & 0x20000)
                        fx->b33c = fxState.b338;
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
