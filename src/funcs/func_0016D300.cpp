/* const: 0x10000 */
/* const: 0x20000 */

struct Vec3_0016D300 {
    float x;
    float y;
    float z;
};

struct Pair_0016D300 {
    unsigned long a;
    unsigned long b;
};

struct Block2_0016D300 {
    unsigned long w[2];
};

struct Block5_0016D300 {
    unsigned long w[5];
};

struct Block6_0016D300 {
    unsigned long w[6];
};

struct Block9_0016D300 {
    unsigned long w[9];
};

struct Block10_0016D300 {
    unsigned long w[10];
};

struct Block11_0016D300 {
    unsigned long w[11];
};

struct Block13_0016D300 {
    unsigned long w[13];
};

struct Block30_0016D300 {
    unsigned long w[30];
};

struct Block94_0016D300 {
    unsigned long w[94];
};

struct Listener3D_0016D300 {
    unsigned long size;
    Vec3_0016D300 vec0;
    Vec3_0016D300 vec1;
    Vec3_0016D300 vec2;
    Vec3_0016D300 vec3;
    float f34;
    float f38;
    float f3c;
};

struct Params3D_0016D300 {
    unsigned long size;
    Vec3_0016D300 vec0;
    Vec3_0016D300 vec1;
    unsigned long inside;
    unsigned long outside;
    Vec3_0016D300 cone;
    long f30;
    float f34;
    float f38;
    unsigned long f3c;
    float f40;
    float f44;
    float f48;
};

struct SubData12_0016D300 {
    unsigned long w[12];
};

struct SubData9_0016D300 {
    unsigned long w[9];
};

struct MixList_0016D300 {
    unsigned long count;
    Pair_0016D300 *pairs;
};

struct Fx_0016D300 {
    unsigned long size;
    unsigned long flags;
    unsigned long index;
    unsigned long pairCount;
    Pair_0016D300 *pairs;
    Block2_0016D300 b14;
    Block2_0016D300 b1c;
    Block11_0016D300 b24;
    unsigned long w50;
    unsigned long w54;
    Block2_0016D300 b58;
    Block2_0016D300 b60;
    Block30_0016D300 b68;
    Block94_0016D300 be0;
    Vec3_0016D300 b258;
    Block5_0016D300 b264;
    Block5_0016D300 b278;
    Block13_0016D300 b28c;
    Block9_0016D300 b2c0;
    Block6_0016D300 b2e4;
    Block6_0016D300 b2fc;
    Block10_0016D300 b314;
    Block6_0016D300 b33c;
};

struct FxState_0016D300 {
    unsigned long flags;
    unsigned long unknown_04;
    MixList_0016D300 mixList;
    Block2_0016D300 b10;
    Block2_0016D300 b18;
    Block11_0016D300 b20;
    unsigned long w4c;
    unsigned long w50;
    Block2_0016D300 b54;
    Block2_0016D300 b5c;
    Block30_0016D300 b64;
    Block94_0016D300 bdc;
    Vec3_0016D300 b254;
    Block5_0016D300 b260;
    Block5_0016D300 b274;
    Block13_0016D300 b288;
    Block9_0016D300 b2bc;
    Block6_0016D300 b2e0;
    Block6_0016D300 b2f8;
    Block10_0016D300 b310;
    Block6_0016D300 b338;
};

struct Format_0016D300 {
    unsigned long unknown_00;
    unsigned long unknown_04;
    unsigned long rate;
};

struct Params_0016D300 {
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
    Fx_0016D300 *fx;
    void *params3d;
};

struct Child_0016D300 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual long __stdcall slot7(void *argument);
};

struct ChildNode_0016D300 {
    ChildNode_0016D300 *next;
    ChildNode_0016D300 *previous;
    Child_0016D300 *value;
};

struct ChildList_0016D300 {
    struct iterator {
        ChildNode_0016D300 *node;
        iterator(ChildNode_0016D300 *n) : node(n) {}
        bool operator!=(const iterator &o) const { return node != o.node; }
        iterator &operator++() { node = node->next; return *this; }
        Child_0016D300 *&operator*() const { return node->value; }
    };
    unsigned long unknown_00;
    ChildNode_0016D300 *head;
    unsigned long size;
    iterator begin() { return iterator(head == 0 ? 0 : head->next); }
    iterator end() { return iterator(head); }
};

long __stdcall func_001A081E(void *object, void *params, unsigned long apply);
long __stdcall func_001A08D0(void *object, float x, float y, float z, unsigned long apply);
long __stdcall func_001A0929(void *object, float x, float y, float z, unsigned long apply);
long __stdcall func_001A0886(void *object, float fx, float fy, float fz, float tx, float ty, float tz, unsigned long apply);
long __stdcall func_001A083E(void *object, float value, unsigned long apply);
long __stdcall func_001A0905(void *object, float value, unsigned long apply);
long __stdcall func_001A0862(void *object, float value, unsigned long apply);
long __stdcall func_001A095E(void *object, void *subData, unsigned long apply);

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

struct TargetBuffer_0016D300 {
    long __stdcall call_001A0033(void *subData, unsigned long apply)
    {
        return func_001A0033(this, subData, apply);
    }
};

struct TargetListener_0016D300 {
    long __stdcall call_001A081E(void *params, unsigned long apply)
    {
        return func_001A081E(this, params, apply);
    }
    long __stdcall call_001A08D0(float x, float y, float z, unsigned long apply)
    {
        return func_001A08D0(this, x, y, z, apply);
    }
    long __stdcall call_001A0929(float x, float y, float z, unsigned long apply)
    {
        return func_001A0929(this, x, y, z, apply);
    }
    long __stdcall call_001A0886(float fx, float fy, float fz, float tx, float ty, float tz, unsigned long apply)
    {
        return func_001A0886(this, fx, fy, fz, tx, ty, tz, apply);
    }
    long __stdcall call_001A083E(float value, unsigned long apply)
    {
        return func_001A083E(this, value, apply);
    }
    long __stdcall call_001A0905(float value, unsigned long apply)
    {
        return func_001A0905(this, value, apply);
    }
    long __stdcall call_001A0862(float value, unsigned long apply)
    {
        return func_001A0862(this, value, apply);
    }
};

struct Target3D_0016D300 {
    long __stdcall call_0019FE5C(void *params, unsigned long apply)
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

struct Object_001E3B90 {
    virtual void slot0();
    virtual long __stdcall func_0016D300(void *argument);

    long __stdcall func_0016C4F0(long position);
    long __stdcall func_0016C550(long value);

    char unknown_04[8];
    void *device;
    TargetBuffer_0016D300 *unknown_10;
    TargetListener_0016D300 *listener3d;
    Target3D_0016D300 *buffer3d;
    char unknown_1c[4];
    unsigned long unknown_20;
    unsigned long value_24;
    char unknown_28[0xc];
    Params_0016D300 deferredParams;
    Listener3D_0016D300 deferredListener;
    Params3D_0016D300 deferredParams3d;
    SubData12_0016D300 deferredSubData12;
    SubData9_0016D300 deferredSubData9;
    Listener3D_0016D300 listenerParams;
    Params3D_0016D300 params3d;
    SubData12_0016D300 subData12;
    SubData9_0016D300 subData9;
    char unknown_23c[0xc];
    Format_0016D300 *format;
    char unknown_24c[0x18];
    unsigned long value_264;
    unsigned long value_268;
    unsigned long value_26c;
    unsigned long value_270;
    unsigned long value_274;
    unsigned long value_278;
    unsigned long value_27c;
    char unknown_280[0x248];
    ChildList_0016D300 childList;
    unsigned long unknown_4d4;
    Child_0016D300 **childVecFirst;
    Child_0016D300 **childVecLast;
    char unknown_4e0[0x30];
    FxState_0016D300 fxState;
};

// Applies selected sound/listener parameters (deferred queue, volume, pan, 3D listener/buffer
// settings, timing metrics, sub-parameters, DSP effect blocks) and forwards to child targets.
long __stdcall Object_001E3B90::func_0016D300(void *argument)
{
    long result;
    if (device) {
        Params_0016D300 *params = (Params_0016D300 *)argument;
        if (params && params->size == 0x48) {
            if (params->flags & 0x80000000) {
                deferredParams = *params;
                deferredParams.flags &= 0x7fffffff;
                if (params->flags & 0x10000) {
                    if (params->subFlags & 0x40000000) {
                        deferredSubData12 = *(SubData12_0016D300 *)params->subData;
                        deferredParams.subData = &deferredSubData12;
                    } else {
                        deferredSubData9 = *(SubData9_0016D300 *)params->subData;
                        deferredParams.subData = &deferredSubData9;
                    }
                }
                if (params->flags & 0x7f8) {
                    if (listener3d) {
                        deferredListener = *(Listener3D_0016D300 *)params->params3d;
                        deferredParams.params3d = &deferredListener;
                    } else if (buffer3d) {
                        deferredParams3d = *(Params3D_0016D300 *)params->params3d;
                        deferredParams.params3d = &deferredParams3d;
                    }
                }
                result = 0;
            } else {
                deferredParams.flags = 0;
                result = 0;
                if (params->flags & 1)
                    result = 0x80004001;
                if (params->flags & 2)
                    result = func_0016C4F0(params->volume);
                if (params->flags & 4)
                    result = func_0016C550(params->pan);
                if (params->flags & 0x7f8) {
                    if (listener3d) {
                        Listener3D_0016D300 *p = (Listener3D_0016D300 *)params->params3d;
                        if ((params->flags & 0x1f8) == 0x1f8) {
                            listenerParams = *p;
                            result = listener3d->call_001A081E(p, 1);
                        } else if (p && p->size == 0x40) {
                            if (params->flags & 8) {
                                listenerParams.vec0 = p->vec0;
                                result = listener3d->call_001A08D0(p->vec0.x, p->vec0.y, p->vec0.z, 1);
                            }
                            if (params->flags & 0x10) {
                                listenerParams.vec1 = p->vec1;
                                result = listener3d->call_001A0929(p->vec1.x, p->vec1.y, p->vec1.z, 1);
                            }
                            if (params->flags & 0x20) {
                                listenerParams.vec2 = p->vec2;
                                result = listener3d->call_001A0886(p->vec2.x, p->vec2.y, p->vec2.z,
                                                                   p->vec3.x, p->vec3.y, p->vec3.z, 1);
                            }
                            if (params->flags & 0x40) {
                                listenerParams.f34 = p->f34;
                                result = listener3d->call_001A083E(p->f34, 1);
                            }
                            if (params->flags & 0x80) {
                                listenerParams.f38 = p->f38;
                                result = listener3d->call_001A0905(p->f38, 1);
                            }
                            if (params->flags & 0x100) {
                                listenerParams.f3c = p->f3c;
                                result = listener3d->call_001A0862(p->f3c, 1);
                            }
                        } else {
                            result = 0x80070057;
                        }
                    } else if (buffer3d) {
                        Params3D_0016D300 *p = (Params3D_0016D300 *)params->params3d;
                        if ((params->flags & 0x7f8) == 0x7f8) {
                            params3d = *p;
                            result = buffer3d->call_0019FE5C(p, 1);
                        } else if (p && p->size == 0x4c) {
                            if (params->flags & 8) {
                                params3d.vec0 = p->vec0;
                                result = buffer3d->call_0019FF5D(p->vec0.x, p->vec0.y, p->vec0.z, 1);
                            }
                            if (params->flags & 0x10) {
                                params3d.vec1 = p->vec1;
                                result = buffer3d->call_0019FF92(p->vec1.x, p->vec1.y, p->vec1.z, 1);
                            }
                            if (params->flags & 0x20) {
                                params3d.inside = p->inside;
                                params3d.outside = p->outside;
                                result = buffer3d->call_0019FE7C(p->inside, p->outside, 1);
                            }
                            if (params->flags & 0x40) {
                                params3d.cone = p->cone;
                                result = buffer3d->call_0019FEA0(p->cone.x, p->cone.y, p->cone.z, 1);
                            }
                            if (params->flags & 0x80) {
                                params3d.f30 = p->f30;
                                result = buffer3d->call_0019FED5(p->f30, 1);
                            }
                            if (params->flags & 0x100) {
                                params3d.f34 = p->f34;
                                result = buffer3d->call_0019FF19(p->f34, 1);
                            }
                            if (params->flags & 0x200) {
                                params3d.f38 = p->f38;
                                result = buffer3d->call_0019FEF5(p->f38, 1);
                            }
                            if (params->flags & 0x400) {
                                params3d.f3c = p->f3c;
                                result = buffer3d->call_0019FF3D(p->f3c, 1);
                            }
                            if (params->flags & 0x40) {
                                params3d.f40 = p->f40;
                                result = buffer3d->call_0019FFC7(p->f40, 1);
                            }
                            if (params->flags & 0x80) {
                                params3d.f44 = p->f44;
                                result = buffer3d->call_001A000F(p->f44, 1);
                            }
                            if (params->flags & 0x100) {
                                params3d.f48 = p->f48;
                                result = buffer3d->call_0019FFEB(p->f48, 1);
                            }
                        } else {
                            result = 0x80070057;
                        }
                    }
                }
                if (params->flags & 0x1000)
                    value_264 = params->value_18;
                if (params->flags & 0x1000000) {
                    if (params->flags & 0x2000000)
                        value_278 = params->value_2c;
                    else
                        value_278 = (unsigned long)((__int64)((unsigned __int64)format->rate * params->value_2c) / 1000);
                }
                if (params->flags & 0x800000) {
                    if (params->value_30) {
                        if (params->flags & 0x2000000)
                            value_27c = params->value_30;
                        else
                            value_27c = (unsigned long)((__int64)((unsigned __int64)format->rate * params->value_30) / 1000);
                    } else {
                        value_27c = value_24;
                    }
                }
                if (params->flags & 0x400000)
                    value_274 = params->value_28;
                if (params->flags & 0x2000)
                    value_268 = params->value_1c;
                if (params->flags & 0x4000) {
                    if (params->flags & 0x2000000)
                        value_26c = params->value_20;
                    else
                        value_26c = (format->rate * params->value_20) / 1000;
                }
                if (params->flags & 0x8000) {
                    if (params->value_24) {
                        if (params->flags & 0x2000000)
                            value_270 = params->value_24;
                        else
                            value_270 = (format->rate * params->value_24) / 1000;
                    } else {
                        value_270 = value_27c;
                    }
                }
                if ((params->flags & 0x10000) && params->value_34 == 3 && params->subFlags && params->subData &&
                    (unknown_20 & 0x10)) {
                    deferredParams.subFlags |= params->subFlags;
                    if (params->subFlags & 0x40000000) {
                        SubData12_0016D300 *s12 = (SubData12_0016D300 *)params->subData;
                        if ((params->subFlags & 0x40000fff) == 0x40000fff) {
                            subData12 = *s12;
                        } else {
                            unsigned long flags = params->subFlags & ~0x40000000;
                            if (flags & 0x40000001)
                                subData12.w[0] = s12->w[0];
                            if (flags & 0x40000002)
                                subData12.w[1] = s12->w[1];
                            if (flags & 0x40000004)
                                subData12.w[2] = s12->w[2];
                            if (flags & 0x40000008)
                                subData12.w[3] = s12->w[3];
                            if (flags & 0x40000010)
                                subData12.w[4] = s12->w[4];
                            if (flags & 0x40000020)
                                subData12.w[5] = s12->w[5];
                            if (flags & 0x40000040)
                                subData12.w[6] = s12->w[6];
                            if (flags & 0x40000080)
                                subData12.w[7] = s12->w[7];
                            if (flags & 0x40000100)
                                subData12.w[8] = s12->w[8];
                            if (flags & 0x40000200)
                                subData12.w[9] = s12->w[9];
                            if (flags & 0x40000400)
                                subData12.w[10] = s12->w[10];
                            if (flags & 0x40000800)
                                subData12.w[11] = s12->w[11];
                        }
                        func_001A095E(device, &subData12, 1);
                    } else {
                        SubData9_0016D300 *s9 = (SubData9_0016D300 *)params->subData;
                        if ((params->subFlags & 0x1ff) == 0x1ff) {
                            subData9 = *s9;
                        } else {
                            if (params->subFlags & 1)
                                subData9.w[0] = s9->w[0];
                            if (params->subFlags & 2)
                                subData9.w[1] = s9->w[1];
                            if (params->subFlags & 4)
                                subData9.w[2] = s9->w[2];
                            if (params->subFlags & 8)
                                subData9.w[3] = s9->w[3];
                            if (params->subFlags & 0x10)
                                subData9.w[4] = s9->w[4];
                            if (params->subFlags & 0x60) {
                                subData9.w[5] = s9->w[5];
                                subData9.w[6] = s9->w[6];
                            } else if (params->subFlags & 0x20) {
                                subData9.w[5] = s9->w[5];
                            } else if (params->subFlags & 0x40) {
                                subData9.w[6] = s9->w[6];
                            }
                            if (params->subFlags & 0x180) {
                                subData9.w[7] = s9->w[7];
                                subData9.w[8] = s9->w[8];
                            } else if (params->subFlags & 0x80) {
                                subData9.w[7] = s9->w[7];
                            } else if (params->subFlags & 0x100) {
                                subData9.w[8] = s9->w[8];
                            }
                        }
                        result = unknown_10->call_001A0033(&subData9, 1);
                    }
                }
                if (params->flags & 0x20000) {
                    Fx_0016D300 *fx = params->fx;
                    if (fx && fx->size == 0x354) {
                        if (unknown_10 && fx->pairCount) {
                            fxState.mixList.count = fx->pairCount;
                            for (unsigned long i = 0; i < fx->pairCount; i++)
                                fxState.mixList.pairs[i] = fx->pairs[i];
                            func_0019F160(unknown_10, &fxState.mixList);
                        }
                        fxState.flags |= fx->flags;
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
            for (ChildList_0016D300::iterator it = childList.begin();
                 it != childList.end(); ++it) {
                if (*it)
                    (*it)->slot7(params);
            }
            for (Child_0016D300 **it = childVecFirst; it != childVecLast; ++it) {
                if (*it)
                    (*it)->slot7(params);
            }
        } else {
            result = 0x80070057;
        }
    } else {
        result = 0x800401f0;
    }
    return result;
}
