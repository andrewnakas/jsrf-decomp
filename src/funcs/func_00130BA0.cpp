// The engine's random number.
unsigned int func_0014C2B0();

// A paint drop of the spray (0x1c bytes).
struct Drop_00130BA0 {
    unsigned char active;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    unsigned char alpha;
    unsigned char fresh;
    char unknown_06[2];
    int age;
    float x;
    float y;
    float size;
    short count;
    short life;
};

// Per brush: the spray delay, the drop size, the offset mask and the x offsets for even and odd picks.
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
    Drop_00130BA0 drops[16];

    void func_00130BA0();
};

// Once the delay at +0xb7c reaches 120, starts the first free drop of the 16 at +0xbe0 at the cursor (+0xb84, scaled
// by the zoom at +0xb74 and moved by 12), offset by the brush's tables with a random pick, with the colour (+0xb68..)
// and alpha (+0xb78), the brush's size and a life of 60 plus a random amount (wider with +0xb80 set); then sets the
// delay again from the brush (plus 0..7, and the brush's delay again without +0xb80).
void Object_00120420::func_00130BA0()
{
    if (delay < 120)
    {
        return;
    }
    for (int i = 0; i < 16; i++)
    {
        if (!drops[i].active)
        {
            drops[i].active = 1;
            drops[i].x = x;
            drops[i].y = y;
            if (zoom == 1)
            {
                drops[i].x *= 0.5f;
                drops[i].y *= 0.5f;
            }
            else if (zoom == 2)
            {
                drops[i].x *= 0.25f;
                drops[i].y *= 0.25f;
            }
            drops[i].x += 12.0f;
            drops[i].y += 12.0f;
            unsigned int pick = func_0014C2B0();
            pick += frame;
            pick &= data_0022C5B8[brush];
            drops[i].x += (pick & 1) ? data_0022C578[pick] : data_0022C538[pick];
            drops[i].y += pick & 3;
            drops[i].life = 60;
            unsigned int spread = func_0014C2B0();
            if (!fine)
            {
                spread &= 0x7f;
            }
            else
            {
                spread &= 0x1ff;
                unsigned int back = func_0014C2B0();
                if (spread >= 0x100)
                {
                    spread -= back & 0xff;
                }
            }
            drops[i].life += spread;
            drops[i].size = data_0022C520[brush];
            // FAKEMATCH: every arm is the same and the tests compare nothing useful. Retail loads `brush` into eax at
            // 0x130D0E and never uses it, which is what is left of a branch whose arms were merged. The first test
            // names the address of the drop's x: it keeps that pointer (ebp, 0x130BEF) alive past `spread`, which
            // retail puts in ebx (0x130CC9), and gives `this` esi.
            if (brush == (int)&drops[i].x)
            {
                drops[i].fresh = 1;
            }
            else if (brush == 3)
            {
                drops[i].fresh = 1;
            }
            else
            {
                drops[i].fresh = 1;
            }
            drops[i].count = 1;
            drops[i].age = 0;
            drops[i].red = red;
            drops[i].green = green;
            drops[i].blue = blue;
            unsigned int level = (alpha + 1) * 255 / 255;
            if (level > 254)
            {
                level = 254;
            }
            drops[i].alpha = level;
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
