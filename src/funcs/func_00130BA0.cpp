// The engine's random number.
unsigned int func_0014C2B0();

// A stroke timer (0x1c bytes), stepped by func_001325B0 and painted by func_00130DD0: its colour, its size in pixels
// (1 to 3), the drop it falls by, its point, the frames until it starts and the steps it paints.
struct Timer_001325B0 {
    bool active;
    unsigned char color[4];
    unsigned char size;
    char unknown_06[2];
    float drop;
    float x;
    float y;
    float fall;
    unsigned short delay;
    unsigned short count;
};

// Per brush: the spray delay, how fast a drop falls, the offset mask and the x offsets for even and odd picks.
extern int data_0022C50C[];
extern float data_0022C520[];
extern unsigned int data_0022C5B8[];
extern float data_0022C538[];
extern float data_0022C578[];

struct Object_00120420 {
    char unknown_0000[0x48];
    unsigned int frame;
    char unknown_004c[0xb1c];
    unsigned int red;
    unsigned int green;
    unsigned int blue;
    int zoom;
    unsigned int alpha;
    unsigned int delay;
    int fine;
    float x;
    float y;
    char unknown_0b8c[0x34];
    int brush;
    char unknown_0bc4[0x1c];
    Timer_001325B0 timers[16];

    void func_00130BA0();
};

// Once the delay at +0xb7c reaches 120, starts the first free timer of the 16 at +0xbe0 at the cursor (+0xb84, scaled
// by the zoom at +0xb74 and moved by 12), offset by the brush's tables with a random pick, with the colour (+0xb68..)
// and alpha (+0xb78), the brush's fall and 60 steps plus a random amount (wider with +0xb80 set); then sets the delay
// again from the brush (plus 0..7, and the brush's delay again without +0xb80).
void Object_00120420::func_00130BA0()
{
    if (delay < 120)
    {
        return;
    }
    for (int i = 0; i < 16; i++)
    {
        if (!timers[i].active)
        {
            timers[i].active = true;
            timers[i].x = x;
            timers[i].y = y;
            if (zoom == 1)
            {
                timers[i].x *= 0.5f;
                timers[i].y *= 0.5f;
            }
            else if (zoom == 2)
            {
                timers[i].x *= 0.25f;
                timers[i].y *= 0.25f;
            }
            timers[i].x += 12.0f;
            timers[i].y += 12.0f;
            unsigned int pick = func_0014C2B0();
            pick += frame;
            pick &= data_0022C5B8[brush];
            timers[i].x += (pick & 1) ? data_0022C578[pick] : data_0022C538[pick];
            timers[i].y += pick & 3;
            timers[i].count = 60;
            unsigned int spread = func_0014C2B0();
            if (!fine)
            {
                spread &= 0x7f;
                timers[i].count += spread;
            }
            else
            {
                spread &= 0x1ff;
                unsigned int back = func_0014C2B0();
                if (spread >= 0x100)
                {
                    spread -= back & 0xff;
                }
                timers[i].count += spread;
            }
            timers[i].fall = data_0022C520[brush];
            // The first brush has settings of its own, with the values of the others: retail still loads `brush` for the
            // test (0x130D0E) and never uses it, as both ways became one.
            if (brush == 0)
            {
                timers[i].delay = 1;
                timers[i].size = 1;
            }
            else
            {
                timers[i].delay = 1;
                timers[i].size = 1;
            }
            timers[i].drop = 0.0f;
            timers[i].color[0] = red;
            timers[i].color[1] = green;
            timers[i].color[2] = blue;
            unsigned int level = (alpha + 1) * 255 / 255;
            if (level > 254)
            {
                level = 254;
            }
            timers[i].color[3] = level;
            delay = data_0022C50C[brush];
            delay += func_0014C2B0() & 7;
            if (!fine)
            {
                delay += data_0022C50C[brush];
            }
            return;
        }
    }
}
