// The three writers (SSE, hand-written): destination in ecx, source in edx, then the words at +0xC and +0x10. Retail keeps
// `this` in eax over the calls to them, so the compiler saw that they do not write eax.
// FAKEMATCH: the hand-written callee's own assembly (0x15A6A0); eax survives the call in func_0015A880
__declspec(noinline) void __fastcall func_0015A6A0(void *destination, unsigned long first, unsigned long third, unsigned long fourth)
{
    __asm {
        movss xmm0, dword ptr [esp + 4]
        movss xmm1, dword ptr [esp + 8]
        unpcklps xmm0, xmm1
        shufps xmm0, xmm0, 0x4e
        prefetchnta byte ptr [ecx]
        prefetchnta byte ptr [ecx + 0x20]
        prefetchnta byte ptr [ecx + 0x40]
        prefetchnta byte ptr [ecx + 0x60]
        movlps xmm0, [edx]
        movlps xmm1, [edx + 8]
        movhps xmm1, [edx + 0x10]
        movaps [ecx], xmm0
        movaps [ecx + 0x10], xmm1
        movlps xmm0, [edx + 0x18]
        movlps xmm1, [edx + 0x20]
        movhps xmm1, [edx + 0x28]
        movaps [ecx + 0x20], xmm0
        movaps [ecx + 0x30], xmm1
        movlps xmm0, [edx + 0x30]
        movlps xmm1, [edx + 0x38]
        movhps xmm1, [edx + 0x40]
        movaps [ecx + 0x40], xmm0
        movaps [ecx + 0x50], xmm1
        movlps xmm0, [edx + 0x48]
        movlps xmm1, [edx + 0x50]
        movhps xmm1, [edx + 0x58]
        movaps [ecx + 0x60], xmm0
        movaps [ecx + 0x70], xmm1
    }
}

// FAKEMATCH: the hand-written callee's own assembly (0x15A720); eax survives the call in func_0015A880
__declspec(noinline) void __fastcall func_0015A720(void *destination, unsigned long first, unsigned long third, unsigned long fourth)
{
    __asm {
        movss xmm0, dword ptr [esp + 4]
        movss xmm1, dword ptr [esp + 8]
        unpcklps xmm0, xmm1
        shufps xmm0, xmm0, 0x4e
        prefetchnta byte ptr [ecx]
        prefetchnta byte ptr [ecx + 0x20]
        prefetchnta byte ptr [ecx + 0x40]
        movlps xmm0, [edx]
        movlps xmm1, [edx + 8]
        movhps xmm1, [edx + 0x10]
        movaps [ecx], xmm0
        movaps [ecx + 0x10], xmm1
        movaps xmm2, xmm0
        movlps xmm2, [edx + 0x18]
        movlps xmm3, [edx + 0x20]
        movhps xmm3, [edx + 0x28]
        movaps [ecx + 0x60], xmm2
        movaps [ecx + 0x70], xmm3
        movaps xmm4, xmm0
        movaps xmm5, xmm1
        movaps xmm6, xmm3
        shufps xmm0, xmm2, 0x44
        shufps xmm1, xmm3, 0xee
        shufps xmm0, xmm0, 0x6c
        shufps xmm1, xmm3, 0x6c
        movhps [ecx + 0x20], xmm0
        movhps [ecx + 0x28], xmm4
        movlps [ecx + 0x30], xmm5
        movhps [ecx + 0x38], xmm1
        movlps [ecx + 0x40], xmm0
        movhps [ecx + 0x48], xmm4
        movlps [ecx + 0x50], xmm6
        movlps [ecx + 0x58], xmm1
    }
}

// FAKEMATCH: the hand-written callee's own assembly (0x15A810); eax survives the call in func_0015A880
__declspec(noinline) void __fastcall func_0015A810(void *destination, unsigned long first, unsigned long third, unsigned long fourth)
{
    __asm {
        movss xmm0, dword ptr [esp + 4]
        movss xmm1, dword ptr [esp + 8]
        unpcklps xmm0, xmm1
        shufps xmm0, xmm0, 0x4e
        prefetchnta byte ptr [ecx]
        prefetchnta byte ptr [ecx + 0x20]
        prefetchnta byte ptr [ecx + 0x40]
        prefetchnta byte ptr [ecx + 0x60]
        movlps xmm0, [edx]
        movlps xmm1, [edx + 8]
        movhps xmm1, [edx + 0x10]
        movaps [ecx], xmm0
        movaps [ecx + 0x10], xmm1
        movlps xmm0, [edx + 0x18]
        movlps xmm1, [edx + 0x20]
        movhps xmm1, [edx + 0x28]
        movaps [ecx + 0x20], xmm0
        movaps [ecx + 0x30], xmm1
        movlps xmm0, [edx + 0x30]
        movlps xmm1, [edx + 0x38]
        movhps xmm1, [edx + 0x40]
        movaps [ecx + 0x40], xmm0
        movaps [ecx + 0x50], xmm1
        movaps [ecx + 0x60], xmm0
        movaps [ecx + 0x70], xmm1
    }
}

// The class whose table is at 0x1E144C (11 slots, 0x28 bytes; Release 0x157DB0, created by 0x157CB0).
struct Object_001E144C {
    virtual long __stdcall func_0015A880(unsigned long first, unsigned long kind);  // slot 5

    char unknown_04[8];
    union {
        float current;
        unsigned long current_bits;
    };
    union {
        float second;
        unsigned long second_bits;
    };
    float value;
    float first;
    char *output;
    int count;
};

// Slot 5: writes one 0x80-byte block at +0x1C from first with the writer kind picks (0, 1 or 2; the words at +0xC
// and +0x10 too), then steps +0xC up and +0x10 down by the value at +0x14, moves +0x1C on and counts the block at
// +0x20. E_INVALIDARG for any other kind.
long __stdcall Object_001E144C::func_0015A880(unsigned long first, unsigned long kind)
{
    if (kind == 0) {
        func_0015A6A0(output, first, current_bits, second_bits);
        current += value;
        output += 0x80;
        count++;
        second -= value;
        return 0;
    } else if (kind == 1) {
        func_0015A720(output, first, current_bits, second_bits);
        current += value;
        output += 0x80;
        count++;
        second -= value;
        return 0;
    } else if (kind == 2) {
        func_0015A810(output, first, current_bits, second_bits);
        current += value;
        output += 0x80;
        count++;
        second -= value;
        return 0;
    } else {
        return 0x80070057;
    }
}
