/* fuzzy: 48.8 */
// The class whose table is at 0x1DE828.
struct Object_00134880 {
    char unknown_000[0x11c];
    unsigned char first[0x118];
    unsigned char second[0x118];

    int func_00135710(int id, int value, int row);
    int func_00135800(int id, int page, int value, int back, int port);
};

// Steps from the entry `value` through the 0x118 entries (down when `back` is set, else up, wrapping) and returns
// the first one that is present (+0x11C), free for `id` outside the row `port` (func_00135710) and, unless `page`
// is -1, has `page` in +0x234; -1 when a full turn finds none.
// Non-matching: retail keeps `this` in ecx across the call to func_00135710 (that callee leaves ecx alone) and reads
// +0x11C and +0x234 through it; the compiler cannot assume a thiscall keeps ecx, so this C++ reloads `this`.
int Object_00134880::func_00135800(int id, int page, int value, int back, int port)
{
    for (int i = 0; i < 0x118; i++) {
        if (back == 0) {
            value++;
            if (value >= 0x118) {
                value = 0;
            }
        } else {
            value--;
            if (value < 0) {
                value = 0x117;
            }
        }
        if (first[value] != 0 && func_00135710(id, value, port) == 1 && (page == -1 || second[value] == page)) {
            return value;
        }
    }
    return -1;
}
