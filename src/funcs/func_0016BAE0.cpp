/* const: 0x10000 */
/* const: 0x20000 */

long __stdcall func_0019F083(void *device, unsigned long effect, unsigned long offset, void *data, unsigned long size);

struct Vec3_0016BAE0 {
    unsigned long x;
    unsigned long y;
    unsigned long z;
};

struct Block2_0016BAE0 {
    unsigned long w[2];
};

struct Block6_0016BAE0 {
    unsigned long w[6];
};

struct Block10_0016BAE0 {
    unsigned long w[10];
};

struct Block11_0016BAE0 {
    unsigned long w[11];
};

struct Block30_0016BAE0 {
    unsigned long w[30];
};

struct Block94_0016BAE0 {
    unsigned long w[94];
};

struct Listener3D_0016BAE0 {
    unsigned long size;
    Vec3_0016BAE0 vec0;
    Vec3_0016BAE0 vec1;
    Vec3_0016BAE0 vec2;
    Vec3_0016BAE0 vec3;
    unsigned long f34;
    unsigned long f38;
    unsigned long f3c;
};

struct Params3D_0016BAE0 {
    unsigned long size;
    Vec3_0016BAE0 vec0;
    Vec3_0016BAE0 vec1;
    unsigned long inside;
    unsigned long outside;
    Vec3_0016BAE0 cone;
    unsigned long f30;
    unsigned long f34;
    unsigned long f38;
    unsigned long f3c;
    unsigned long f40;
    unsigned long f44;
    unsigned long f48;
};

struct SubData12_0016BAE0 {
    unsigned long w[12];
};

struct SubData9_0016BAE0 {
    unsigned long w[9];
};

struct Fx_0016BAE0 {
    unsigned long size;
    unsigned long flags;
    unsigned long index;
    unsigned long w0c;
    unsigned long w10;
    Block2_0016BAE0 b14;
    Block2_0016BAE0 b1c;
    Block11_0016BAE0 b24;
    unsigned long w50;
    unsigned long w54;
    Block2_0016BAE0 b58;
    Block2_0016BAE0 b60;
    Block30_0016BAE0 b68;
    Block94_0016BAE0 be0;
    Vec3_0016BAE0 b258;
    char unknown_264[0x98];
    Block6_0016BAE0 b2fc;
    Block10_0016BAE0 b314;
    Block6_0016BAE0 b33c;
};

struct FxState_0016BAE0 {
    unsigned long flags;
    unsigned long unknown_04;
    unsigned long w08;
    unsigned long w0c;
    Block2_0016BAE0 b10;
    Block2_0016BAE0 b18;
    Block11_0016BAE0 b20;
    unsigned long w4c;
    unsigned long w50;
    Block2_0016BAE0 b54;
    Block2_0016BAE0 b5c;
    Block30_0016BAE0 b64;
    Block94_0016BAE0 bdc;
    Vec3_0016BAE0 b254;
    char unknown_260[0x98];
    Block6_0016BAE0 b2f8;
    Block10_0016BAE0 b310;
    Block6_0016BAE0 b338;
};

struct Format_0016BAE0 {
    unsigned long unknown_00;
    unsigned long unknown_04;
    unsigned long rate;
};

struct Params_0016BAE0 {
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
    unsigned long value_28;
    unsigned long value_2c;
    unsigned long value_30;
    unsigned long value_34;
    unsigned long subFlags;
    void *subData;
    Fx_0016BAE0 *fx;
    void *params3d;
};

struct Object_001E3B90 {
    virtual void slot0();
    virtual long __stdcall func_0016BAE0(void *argument);

    long __stdcall func_0016B840(long *position);
    long __stdcall func_0016B8A0(long *value);

    char unknown_04[8];
    void *device;
    void *unknown_10;
    void *listener3d;
    void *buffer3d;
    char unknown_1c[0x140];
    Listener3D_0016BAE0 listenerParams;
    Params3D_0016BAE0 params3d;
    SubData12_0016BAE0 subData12;
    SubData9_0016BAE0 subData9;
    char unknown_23c[0xc];
    Format_0016BAE0 *format;
    char unknown_24c[0x18];
    unsigned long value_264;
    unsigned long value_268;
    unsigned long value_26c;
    unsigned long value_270;
    unsigned long value_274;
    unsigned long value_278;
    unsigned long value_27c;
    char unknown_280[0x290];
    FxState_0016BAE0 fxState;
};

// Queries selected sound/listener parameters (volume, pan, 3D listener/buffer settings, timing
// metrics, sub-parameters, and DSP effect blocks via func_0019F083) into the 0x48-byte descriptor.
long __stdcall Object_001E3B90::func_0016BAE0(void *argument)
{
    long result;
    if (device) {
        Params_0016BAE0 *params = (Params_0016BAE0 *)argument;
        if (params && params->size == 0x48) {
            result = 0;
            if (params->flags & 1)
                result = 0x80004001;
            if (params->flags & 2)
                result = func_0016B840(&params->volume);
            if (params->flags & 4)
                result = func_0016B8A0(&params->pan);
            if (params->flags & 0x7f8) {
                if (listener3d) {
                    Listener3D_0016BAE0 *p = (Listener3D_0016BAE0 *)params->params3d;
                    if ((params->flags & 0x1f8) == 0x1f8) {
                        *p = listenerParams;
                    } else if (p && p->size == 0x40) {
                        if (params->flags & 8)
                            p->vec0 = listenerParams.vec0;
                        if (params->flags & 0x10)
                            p->vec1 = listenerParams.vec1;
                        if (params->flags & 0x20) {
                            p->vec2 = listenerParams.vec2;
                            p->vec3 = listenerParams.vec3;
                        }
                        if (params->flags & 0x40)
                            p->f34 = listenerParams.f34;
                        if (params->flags & 0x80)
                            p->f38 = listenerParams.f38;
                        if (params->flags & 0x100)
                            p->f3c = listenerParams.f3c;
                    } else {
                        result = 0x80070057;
                    }
                } else if (buffer3d) {
                    Params3D_0016BAE0 *p = (Params3D_0016BAE0 *)params->params3d;
                    if ((params->flags & 0x7f8) == 0x7f8) {
                        *p = params3d;
                    } else if (p && p->size == 0x4c) {
                        if (params->flags & 8)
                            p->vec0 = params3d.vec0;
                        if (params->flags & 0x10)
                            p->vec1 = params3d.vec1;
                        if (params->flags & 0x20) {
                            p->inside = params3d.inside;
                            p->outside = params3d.outside;
                        }
                        if (params->flags & 0x40)
                            p->cone = params3d.cone;
                        if (params->flags & 0x80)
                            p->f30 = params3d.f30;
                        if (params->flags & 0x100)
                            p->f34 = params3d.f34;
                        if (params->flags & 0x200)
                            p->f38 = params3d.f38;
                        if (params->flags & 0x400)
                            p->f3c = params3d.f3c;
                        if (params->flags & 0x40)
                            p->f40 = params3d.f40;
                        if (params->flags & 0x80)
                            p->f44 = params3d.f44;
                        if (params->flags & 0x100)
                            p->f48 = params3d.f48;
                    } else {
                        result = 0x80070057;
                    }
                }
            }
            if (params->flags & 0x1000)
                params->value_18 = value_264;
            if (params->flags & 0x2000)
                params->value_1c = value_268;
            if (params->flags & 0x4000) {
                if (params->flags & 0x2000000)
                    params->value_20 = value_26c;
                else
                    params->value_20 = (unsigned long)((__int64)((unsigned __int64)value_26c * 1000) / format->rate);
            }
            if (params->flags & 0x8000) {
                if (params->flags & 0x2000000)
                    params->value_24 = value_270;
                else
                    params->value_24 = (unsigned long)((__int64)((unsigned __int64)value_270 * 1000) / format->rate);
            }
            if (params->flags & 0x400000)
                params->value_28 = value_274;
            if (params->flags & 0x1000000) {
                if (params->flags & 0x2000000)
                    params->value_2c = value_278;
                else
                    params->value_2c = (unsigned long)((__int64)((unsigned __int64)value_278 * 1000) / format->rate);
            }
            if (params->flags & 0x800000) {
                if (params->flags & 0x2000000)
                    params->value_30 = value_27c;
                else
                    params->value_30 = (unsigned long)((__int64)((unsigned __int64)value_27c * 1000) / format->rate);
            }
            if (params->flags & 0x800)
                params->value_14 = 3;
            if ((params->flags & 0x10000) && params->value_34 == 3 && params->subFlags) {
                void *sub = params->subData;
                if (sub) {
                    if (params->subFlags & 0x40000000) {
                        SubData12_0016BAE0 *s12 = (SubData12_0016BAE0 *)sub;
                        if ((params->subFlags & 0x40000fff) == 0x40000fff) {
                            *s12 = subData12;
                        } else {
                            unsigned long flags = params->subFlags & ~0x40000000;
                            if (flags & 0x40000001)
                                s12->w[0] = subData12.w[0];
                            if (flags & 0x40000002)
                                s12->w[1] = subData12.w[1];
                            if (flags & 0x40000004)
                                s12->w[2] = subData12.w[2];
                            if (flags & 0x40000008)
                                s12->w[3] = subData12.w[3];
                            if (flags & 0x40000010)
                                s12->w[4] = subData12.w[4];
                            if (flags & 0x40000020)
                                s12->w[5] = subData12.w[5];
                            if (flags & 0x40000040)
                                s12->w[6] = subData12.w[6];
                            if (flags & 0x40000080)
                                s12->w[7] = subData12.w[7];
                            if (flags & 0x40000100)
                                s12->w[8] = subData12.w[8];
                            if (flags & 0x40000200)
                                s12->w[9] = subData12.w[9];
                            if (flags & 0x40000400)
                                s12->w[10] = subData12.w[10];
                            if (flags & 0x40000800)
                                s12->w[11] = subData12.w[11];
                        }
                    } else {
                        SubData9_0016BAE0 *s9 = (SubData9_0016BAE0 *)sub;
                        if ((params->subFlags & 0x1ff) == 0x1ff) {
                            *s9 = subData9;
                        } else {
                            if (params->subFlags & 1)
                                s9->w[0] = subData9.w[0];
                            if (params->subFlags & 2)
                                s9->w[1] = subData9.w[1];
                            if (params->subFlags & 4)
                                s9->w[2] = subData9.w[2];
                            if (params->subFlags & 8)
                                s9->w[3] = subData9.w[3];
                            if (params->subFlags & 0x10)
                                s9->w[4] = subData9.w[4];
                            if (params->subFlags & 0x60) {
                                s9->w[5] = subData9.w[5];
                                s9->w[6] = subData9.w[6];
                            } else if (params->subFlags & 0x20) {
                                s9->w[5] = subData9.w[5];
                            } else if (params->subFlags & 0x40) {
                                s9->w[6] = subData9.w[6];
                            }
                            if (params->subFlags & 0x180) {
                                s9->w[7] = subData9.w[7];
                                s9->w[8] = subData9.w[8];
                            } else if (params->subFlags & 0x80) {
                                s9->w[7] = subData9.w[7];
                            } else if (params->subFlags & 0x100) {
                                s9->w[8] = subData9.w[8];
                            }
                        }
                    }
                }
            }
            if (params->flags & 0x20000) {
                Fx_0016BAE0 *fx = params->fx;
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
