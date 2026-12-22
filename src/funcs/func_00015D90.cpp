struct Vector3 {
    float x;
    float y;
    float z;
};

extern "C" void *memset(void *destination, int value, unsigned int size);
void *operator new(unsigned int size);

void __fastcall func_0014C3B0(Vector3 *out, const Vector3 *a, const Vector3 *b);
void __fastcall func_0014C410(Vector3 *out, const Vector3 *in);
float __fastcall func_0014C460(Vector3 *a, const Vector3 *b);
void __fastcall func_0014C4C0(Vector3 *out, const Vector3 *a, const Vector3 *b);

// Scratch for the links down the grid, one per part. Aligned: with a global aligned to 8 or more in use the compiler
// keeps ebp free for a frame, as retail does (it never uses ebp and reloads both counters, 0x15EBB and 0x15F4D).
extern __declspec(align(16)) unsigned char data_00231D40[];

// A frame of the model (0x6c bytes): the next frame of the first row at +0x64.
struct Frame_00015D90 {
    char unknown_00[0x64];
    Frame_00015D90 *next;
    char unknown_68[4];
};

// The model +0x38 points at: its frames (+0x8) and their count (+0x1c).
struct Model_00015D90 {
    char unknown_00[8];
    Frame_00015D90 *frames;
    char unknown_0c[0x10];
    unsigned int count;
};

// A part (0x5c bytes) of the table at +0x84: its rest position at +0x24, the link to the next part across (+0x3c), the
// rest lengths across (+0x48) and down (+0x4c), and the normal (+0x50).
struct Part_00015D90 {
    Vector3 position;
    Vector3 previous;
    float velocity[3];
    Vector3 start;
    char unknown_30[0xc];
    Vector3 across;
    float length;
    float height;
    Vector3 normal;
};

struct Object_00015D50 {
    virtual ~Object_00015D50();

    char unknown_04[0x34];
    Model_00015D90 *owner;
    char unknown_3c[0x48];
    Part_00015D90 *parts;
    char unknown_88[0x84];
    unsigned int width;
    unsigned int rows;

    void func_00015480();
    void func_00015D90();
};

// Called by func_0001FD50: allocates and clears one part per frame of the model, places them (func_00015480), counts
// the width of the grid along the frames' +0x64 chain and the rows below the first part, then measures the rest
// links across and down each part and its normal (the cross product of the two, when there is more than one row).
void Object_00015D50::func_00015D90()
{
    parts = (Part_00015D90 *)operator new(owner->count * sizeof(Part_00015D90));
    memset(parts, 0, owner->count * sizeof(Part_00015D90));
    func_00015480();
    Frame_00015D90 *frame = owner->frames->next;
    width = 1;
    while (frame->next) {
        width++;
        frame = frame->next;
    }
    rows = (owner->count - 1) / width;
    Part_00015D90 *part = parts + 1;
    Vector3 *down = (Vector3 *)data_00231D40;
    for (unsigned int row = 0; row < rows; row++) {
        func_0014C4C0(&parts->across, &part->start, &parts->start);
        part->length = func_0014C460(&parts->across, &parts->across);
        for (unsigned int column = 0; column < width; column++) {
            if (column < width - 1) {
                func_0014C4C0(&part->across, &part[1].start, &part->start);
                part[1].length = func_0014C460(&part->across, &part->across);
            } else if (column > 0) {
                *(int *)&part->across.x = *(int *)&part[-1].across.x;
                *(int *)&part->across.y = *(int *)&part[-1].across.y;
                *(int *)&part->across.z = *(int *)&part[-1].across.z;
            }
            if (row < rows - 1) {
                func_0014C4C0(down, &part[width].start, &part->start);
                part->height = func_0014C460(down, down);
            } else if (row > 0) {
                down->x = down[-width].x;
                down->y = down[-width].y;
                down->z = down[-width].z;
            }
            if (rows > 1) {
                func_0014C3B0(&part->normal, &part->across, down);
                func_0014C410(&part->normal, &part->normal);
            }
            part++;
            down++;
        }
    }
}
