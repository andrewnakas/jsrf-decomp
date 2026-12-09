struct Vector3 {
    float x;
    float y;
    float z;
};

int func_00118710(int handle);
int func_00118BD0(int handle, Vector3 *position);
int func_00119540(int bank, int index, void *position);

// Maps (first, second) to a sound bank (0x34 for 0..4) and base offset (0, or 0x1a for first in {1, 3} with
// second == 1); if handle is already active (func_00118710), updates its position via func_00118BD0 and returns it,
// otherwise starts the sound at (bank, offset + third, position) via func_00119540.
int func_000BA800(int first, int second, int third, void *position, int handle)
{
    int bank;
    int offset;
    switch (first) {
    case 0:
    case 2:
    case 4:
        bank = 0x34;
        offset = 0;
        break;
    case 1:
    case 3:
        bank = 0x34;
        switch (second) {
        case 0:
            offset = 0;
            break;
        case 1:
            offset = 0x1a;
            break;
        }
        break;
    }
    if (!func_00118710(handle)) {
        return func_00119540(bank, offset + third, position);
    }
    func_00118BD0(handle, (Vector3 *)position);
    return handle;
}
