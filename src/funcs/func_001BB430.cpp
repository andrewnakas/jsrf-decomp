// The second and third float of a vector, moved as one.
struct Pair_001BB410 {
    float y;
    float z;
};

struct Vector3 {
    float x;
    Pair_001BB410 yz;
};

struct Matrix_001BA950 {
    float m[3][4];
    Vector3 translation;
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
        const Vector3 *from = (const Vector3 *)translation;
        float x = from->x;
        Pair_001BB410 yz = from->yz;
        top->translation.yz = yz;
        top->translation.x = x;
    } else {
        *(float **)&top->translation.x = translation;
        *(float **)&top->translation.yz.y = translation;
        *(float **)&top->translation.yz.z = translation;
    }
}
