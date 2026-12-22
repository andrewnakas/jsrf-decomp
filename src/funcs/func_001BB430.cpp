struct Matrix_001BA950 {
    float m[3][4];
    float translation[3];
    float w;
};

extern Matrix_001BA950 **data_00264C04;

// The compiler's own barrier intrinsic: it emits no code, but memory operations are not moved across it.
extern "C" void __cdecl _ReadWriteBarrier(void);

// Sets the translation of the matrix on top of the stack, or clears it when there is none.
void __fastcall func_001BB430(float *translation)
{
    Matrix_001BA950 *top = *data_00264C04;
    // FAKEMATCH: the barrier keeps the test of `translation` (0x001BB437) behind the two loads. Without it the compiler's
    // scheduler always issues a compare that feeds the block's closing branch as soon as its operands are ready.
    _ReadWriteBarrier();
    // FAKEMATCH: the flag set in a one-pass loop hides that the pointer is null in the else arm until late, so no zero
    // register is loaded: retail tests ecx itself (0x001BB437) and stores it as the zero (0x001BB44D-0x001BB453).
    bool given = false;
    bool more = true;
    while (more) {
        if (translation)
            given = true;
        more = false;
    }
    if (given) {
        float x = translation[0];
        int y = *(int *)&translation[1];
        int z = *(int *)&translation[2];
        // FAKEMATCH: the barrier keeps the first float's store away from its load. Retail loads all three words before it
        // stores any and carries the first through the x87 stack (`fld` at 0x001BB43B, `fstp` at 0x001BB443).
        _ReadWriteBarrier();
        top->translation[0] = x;
        *(int *)&top->translation[1] = y;
        *(int *)&top->translation[2] = z;
    } else {
        *(float **)&top->translation[0] = translation;
        *(float **)&top->translation[1] = translation;
        *(float **)&top->translation[2] = translation;
    }
}
