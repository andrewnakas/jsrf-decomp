/* fuzzy: 41.8 */
// The larger of two ints.
int __fastcall func_0014C840(int first, int second);

// The angle `t` of the way from `from` to `to` (three 16-bit angles, 65536 a turn) into `out`: `from` at 0, `to` at
// 1. With `either` set the other form of `to` (x and z half a turn on, y mirrored about half a turn) is used when its
// angles are closer in total. Retail takes `to` in ecx and `from` in edx with the rest on the stack and returns
// with a plain `ret` (link-time convention); here the two are fastcall parameters.
void __fastcall func_0005D3B0(const short *to, const short *from, int *out, float t, int either)
{
    if (t == 0.0f) {
        out[0] = from[0];
        out[1] = from[1];
        out[2] = from[2];
        return;
    }
    if (t == 1.0f) {
        out[0] = to[0];
        out[1] = to[1];
        out[2] = to[2];
        return;
    }
    short x = from[0];
    short y = from[1];
    short z = from[2];
    short toX = to[0];
    short toY = to[1];
    short toZ = to[2];
    short dx;
    short dy;
    short dz;
    if (!either) {
        dx = (short)(int)((short)(toX - x) * t);
        dy = (short)(int)((short)(toY - y) * t);
        dz = (short)(int)((short)(toZ - z) * t);
    } else {
        short directX = toX - x;
        short directY = toY - y;
        short directZ = toZ - z;
        short otherX = toX - 0x8000 - x;
        short otherY = -0x8000 - toY - y;
        short otherZ = toZ - 0x8000 - z;
        unsigned int direct = func_0014C840(directX, -directX) + func_0014C840(directY, -directY)
            + func_0014C840(directZ, -directZ);
        unsigned int other = func_0014C840(otherX, -otherX) + func_0014C840(otherY, -otherY) + func_0014C840(otherZ, -otherZ);
        if (direct <= other) {
            dx = (short)(int)(directX * t);
            dy = (short)(int)(directY * t);
            dz = (short)(int)(directZ * t);
        } else {
            dx = (short)(int)(otherX * t);
            dy = (short)(int)(otherY * t);
            dz = (short)(int)(otherZ * t);
        }
    }
    out[0] = dx + x;
    out[1] = dy + y;
    out[2] = dz + z;
}
