/* fuzzy: 19.8 */
// The three writers (SSE): destination in ecx, first in edx, then the words at +0xC and +0x10.
void __fastcall func_0015A6A0(void *destination, unsigned long first, unsigned long third, unsigned long fourth);
void __fastcall func_0015A720(void *destination, unsigned long first, unsigned long third, unsigned long fourth);
void __fastcall func_0015A810(void *destination, unsigned long first, unsigned long third, unsigned long fourth);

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

// Not byte-matchable: retail loads `this` into eax before the call to the writer (func_0015A6A0, func_0015A720 or
// func_0015A810) and keeps using eax after it, relying on eax surviving the call (the writers do not touch it); this
// source reloads `this`.
//
// Slot 5: writes one 0x80-byte block at +0x1C from first with the writer kind picks (0, 1 or 2; the words at +0xC
// and +0x10 too), then steps +0xC up and +0x10 down by the value at +0x14, moves +0x1C on and counts the block at
// +0x20. E_INVALIDARG for any other kind.
long __stdcall Object_001E144C::func_0015A880(unsigned long first, unsigned long kind)
{
    if (kind == 0) {
        func_0015A6A0(output, first, current_bits, second_bits);
    } else if (kind == 1) {
        func_0015A720(output, first, current_bits, second_bits);
    } else if (kind == 2) {
        func_0015A810(output, first, current_bits, second_bits);
    } else {
        return 0x80070057;
    }
    current += value;
    output += 0x80;
    count++;
    second -= value;
    return 0;
}
