struct Buffer {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual long __stdcall slot4(void **data, unsigned long flags);
    virtual long __stdcall slot5();
};

extern void *data_00265118;
extern void *data_0026511C;

// Hand-written (SSE): converts one record. It never writes edx, and the compiler saw that: retail keeps `values` in edx
// over the call.
// FAKEMATCH: the hand-written callee's own assembly (0x15C280); naked, because the compiler puts a frame around any __asm
__declspec(naked) void __fastcall func_0015C280(char *record, const float *values, unsigned long extra)
{
    __asm {
        mov eax, data_0026511C
        mov eax, dword ptr [eax]
        movss xmm0, dword ptr [edx]
        movss xmm1, dword ptr [edx + 4]
        movss xmm2, dword ptr [edx + 8]
        shufps xmm0, xmm0, 0
        shufps xmm1, xmm1, 0
        shufps xmm2, xmm2, 0
        mulps xmm0, [eax]
        mulps xmm1, [eax + 0x10]
        mulps xmm2, [eax + 0x20]
        addps xmm0, [eax + 0x30]
        addps xmm2, xmm1
        addps xmm2, xmm0
        movss xmm0, xmm2
        shufps xmm2, xmm2, 0xf9
        movaps xmm1, xmm2
        shufps xmm2, xmm2, 0xf9
        push ebx
        push esi
        push edi
        push ebp
        mov eax, dword ptr [edx + 0x14]
        mov ebx, 0x18
        mov esi, dword ptr [esp + 0x14]
        imul eax, ebx
        lea esi, [esi + eax*4]
        mov edi, dword ptr [edx + 0xc]
        test edi, edi
        jne L15c410
        mov ebp, dword ptr [edx + 0x10]
        movss xmm3, dword ptr [edx + 0x18]
        movss xmm4, dword ptr [edx + 0x1c]
        movss xmm5, dword ptr [esi]
        movss xmm6, dword ptr [esi + 4]
        movss xmm7, dword ptr [esi + 8]
        mulss xmm5, xmm3
        mulss xmm6, xmm4
        addss xmm5, xmm0
        addss xmm6, xmm1
        addss xmm7, xmm2
        movss dword ptr [ecx], xmm5
        movss dword ptr [ecx + 4], xmm6
        movss dword ptr [ecx + 8], xmm7
        mov dword ptr [ecx + 0xc], ebp
        mov eax, dword ptr [esi + 0xc]
        mov ebx, dword ptr [esi + 0x10]
        mov dword ptr [ecx + 0x10], eax
        mov dword ptr [ecx + 0x14], ebx
        add esi, 0x18
        add ecx, 0x18
        movss xmm5, dword ptr [esi]
        movss xmm6, dword ptr [esi + 4]
        movss xmm7, dword ptr [esi + 8]
        mulss xmm5, xmm3
        mulss xmm6, xmm4
        addss xmm5, xmm0
        addss xmm6, xmm1
        addss xmm7, xmm2
        movss dword ptr [ecx], xmm5
        movss dword ptr [ecx + 4], xmm6
        movss dword ptr [ecx + 8], xmm7
        mov dword ptr [ecx + 0xc], ebp
        mov eax, dword ptr [esi + 0xc]
        mov ebx, dword ptr [esi + 0x10]
        mov dword ptr [ecx + 0x10], eax
        mov dword ptr [ecx + 0x14], ebx
        add esi, 0x18
        add ecx, 0x18
        movss xmm5, dword ptr [esi]
        movss xmm6, dword ptr [esi + 4]
        movss xmm7, dword ptr [esi + 8]
        mulss xmm5, xmm3
        mulss xmm6, xmm4
        addss xmm5, xmm0
        addss xmm6, xmm1
        addss xmm7, xmm2
        movss dword ptr [ecx], xmm5
        movss dword ptr [ecx + 4], xmm6
        movss dword ptr [ecx + 8], xmm7
        mov dword ptr [ecx + 0xc], ebp
        mov eax, dword ptr [esi + 0xc]
        mov ebx, dword ptr [esi + 0x10]
        mov dword ptr [ecx + 0x10], eax
        mov dword ptr [ecx + 0x14], ebx
        add esi, 0x18
        add ecx, 0x18
        movss xmm5, dword ptr [esi]
        movss xmm6, dword ptr [esi + 4]
        movss xmm7, dword ptr [esi + 8]
        mulss xmm5, xmm3
        mulss xmm6, xmm4
        addss xmm5, xmm0
        addss xmm6, xmm1
        addss xmm7, xmm2
        movss dword ptr [ecx], xmm5
        movss dword ptr [ecx + 4], xmm6
        movss dword ptr [ecx + 8], xmm7
        mov dword ptr [ecx + 0xc], ebp
        mov eax, dword ptr [esi + 0xc]
        mov ebx, dword ptr [esi + 0x10]
        mov dword ptr [ecx + 0x10], eax
        mov dword ptr [ecx + 0x14], ebx
        add esi, 0x18
        add ecx, 0x18
        pop ebp
        pop edi
        pop esi
        pop ebx
        ret 4
        mov edi, edi
    L15c410:
        sar edi, 1
        and edi, 0x7ff8
        add edi, data_00265118
        mov ebp, dword ptr [edx + 0x10]
        movss xmm5, dword ptr [esi]
        movss xmm6, dword ptr [esi + 4]
        movss xmm7, dword ptr [esi + 8]
        mulss xmm5, dword ptr [edx + 0x18]
        mulss xmm6, dword ptr [edx + 0x1c]
        movss xmm3, xmm5
        movss xmm4, xmm6
        mulss xmm5, dword ptr [edi + 4]
        mulss xmm6, dword ptr [edi + 4]
        mulss xmm4, dword ptr [edi]
        mulss xmm3, dword ptr [edi]
        subss xmm5, xmm4
        addss xmm6, xmm3
        addss xmm5, xmm0
        addss xmm6, xmm1
        addss xmm7, xmm2
        movss dword ptr [ecx], xmm5
        movss dword ptr [ecx + 4], xmm6
        movss dword ptr [ecx + 8], xmm7
        mov dword ptr [ecx + 0xc], ebp
        mov eax, dword ptr [esi + 0xc]
        mov ebx, dword ptr [esi + 0x10]
        mov dword ptr [ecx + 0x10], eax
        mov dword ptr [ecx + 0x14], ebx
        add esi, 0x18
        add ecx, 0x18
        movss xmm5, dword ptr [esi]
        movss xmm6, dword ptr [esi + 4]
        movss xmm7, dword ptr [esi + 8]
        mulss xmm5, dword ptr [edx + 0x18]
        mulss xmm6, dword ptr [edx + 0x1c]
        movss xmm3, xmm5
        movss xmm4, xmm6
        mulss xmm5, dword ptr [edi + 4]
        mulss xmm6, dword ptr [edi + 4]
        mulss xmm4, dword ptr [edi]
        mulss xmm3, dword ptr [edi]
        subss xmm5, xmm4
        addss xmm6, xmm3
        addss xmm5, xmm0
        addss xmm6, xmm1
        addss xmm7, xmm2
        movss dword ptr [ecx], xmm5
        movss dword ptr [ecx + 4], xmm6
        movss dword ptr [ecx + 8], xmm7
        mov dword ptr [ecx + 0xc], ebp
        mov eax, dword ptr [esi + 0xc]
        mov ebx, dword ptr [esi + 0x10]
        mov dword ptr [ecx + 0x10], eax
        mov dword ptr [ecx + 0x14], ebx
        add esi, 0x18
        add ecx, 0x18
        movss xmm5, dword ptr [esi]
        movss xmm6, dword ptr [esi + 4]
        movss xmm7, dword ptr [esi + 8]
        mulss xmm5, dword ptr [edx + 0x18]
        mulss xmm6, dword ptr [edx + 0x1c]
        movss xmm3, xmm5
        movss xmm4, xmm6
        mulss xmm5, dword ptr [edi + 4]
        mulss xmm6, dword ptr [edi + 4]
        mulss xmm4, dword ptr [edi]
        mulss xmm3, dword ptr [edi]
        subss xmm5, xmm4
        addss xmm6, xmm3
        addss xmm5, xmm0
        addss xmm6, xmm1
        addss xmm7, xmm2
        movss dword ptr [ecx], xmm5
        movss dword ptr [ecx + 4], xmm6
        movss dword ptr [ecx + 8], xmm7
        mov dword ptr [ecx + 0xc], ebp
        mov eax, dword ptr [esi + 0xc]
        mov ebx, dword ptr [esi + 0x10]
        mov dword ptr [ecx + 0x10], eax
        mov dword ptr [ecx + 0x14], ebx
        add esi, 0x18
        add ecx, 0x18
        movss xmm5, dword ptr [esi]
        movss xmm6, dword ptr [esi + 4]
        movss xmm7, dword ptr [esi + 8]
        mulss xmm5, dword ptr [edx + 0x18]
        mulss xmm6, dword ptr [edx + 0x1c]
        movss xmm3, xmm5
        movss xmm4, xmm6
        mulss xmm5, dword ptr [edi + 4]
        mulss xmm6, dword ptr [edi + 4]
        mulss xmm4, dword ptr [edi]
        mulss xmm3, dword ptr [edi]
        subss xmm5, xmm4
        addss xmm6, xmm3
        addss xmm5, xmm0
        addss xmm6, xmm1
        addss xmm7, xmm2
        movss dword ptr [ecx], xmm5
        movss dword ptr [ecx + 4], xmm6
        movss dword ptr [ecx + 8], xmm7
        mov dword ptr [ecx + 0xc], ebp
        mov eax, dword ptr [esi + 0xc]
        mov ebx, dword ptr [esi + 0x10]
        mov dword ptr [ecx + 0x10], eax
        mov dword ptr [ecx + 0x14], ebx
        add esi, 0x18
        add ecx, 0x18
        pop ebp
        pop edi
        pop esi
        pop ebx
        ret 4
    }
}

// A class whose table is at 0x1E1610 (11 slots; Release 0x159420, created by 0x159450).
struct Object_001E1610 {
    virtual void __stdcall slot0();
    virtual void __stdcall slot1();
    virtual void __stdcall slot2();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual long __stdcall func_0015C600(unsigned long first, unsigned long second, unsigned long third);  // slot 6

    Buffer *voice;
    unsigned long unknown_08;
    unsigned long mode;
    unsigned long unknown_10;
    char *destination;
    unsigned long count;
};

// Slot 6: locks the voice buffer, converts `second` input records (stepping source by `third` bytes and output by
// 0x60 bytes) via func_0015C280, stores the record count, and unlocks the buffer.
long __stdcall Object_001E1610::func_0015C600(unsigned long first, unsigned long second, unsigned long third)
{
    char *data = 0;
    if (voice->slot4((void **)&data, 0) >= 0) {
        const char *src = (const char *)first;
        for (unsigned long i = 0; i < second; ++i) {
            func_0015C280(data, (const float *)src, mode);
            data += 0x60;
            src += third;
        }
        count = second;
        voice->slot5();
    }
    return 0;
}
