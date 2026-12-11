// One graffiti record (0x30 bytes).
struct Record_0012E240 {
    int id;
    unsigned char flags;
    char unknown_05;
    short x;
    short y;
    char unknown_0a[2];
    int values[9];
};

struct Object_00120420 {
    char unknown_0000[0x1dc];
    int kind;
    char unknown_01e0[0x72e];
    unsigned char saved[0x118];
    unsigned char kinds[0x382];
    Record_0012E240 current[15];
    char unknown_1078[0x2200];
    Record_0012E240 records[5][15];

    void func_0012CB40(int kind, int value);
    int func_0012CCB0(char drive, const unsigned short *title, int kind, int unused1, int unused2);
    int func_0012DFC0(int kind);
    int func_0012E240(int first, int second);
};

void *operator new(unsigned int size);
void operator delete(void *pointer);
int __stdcall func_0014720A(const char *root, const unsigned short *title);

extern unsigned int data_002284B8[];
extern unsigned int data_002284E0[];
extern unsigned int data_002284F4[];
extern unsigned int *data_00258C70;
extern void *data_00258C74;
extern void *data_00258C78;
extern unsigned char data_002590D8[];
extern unsigned char data_0025B0D8[];
extern unsigned short data_0025B0E8[12];
// File-static in retail: only the functions 0x12CC40-0x12EEF0 (one source file) refer to data_0025B108..data_0025B114.
static void *data_0025B108;
static void *data_0025B110;
static void *data_0025B114;

// Saves the current graffiti of this kind as slot `second` of page `first`: copies the working blocks
// (data_00258C70 / 74 / 78) to the save blocks (data_0025B114, data_002590D8, data_0025B110), fills
// data_0025B108 (func_0012DFC0), stores the fifteen current records as the kind's records, builds the 0x10-byte
// header ("JSRF") and writes the save to drive U (func_0012CCB0). On success the slot remembers the kind; otherwise
// the save is deleted (func_0014720A). Returns func_0012CCB0's result.
int Object_00120420::func_0012E240(int first, int second)
{
    unsigned int i;
    for (i = 0; i < data_002284B8[kind]; i++) {
        ((unsigned int *)data_0025B114)[i] = data_00258C70[i];
    }
    for (i = 0; i < data_002284E0[kind]; i++) {
        ((unsigned short *)data_002590D8)[i] = ((unsigned short *)data_00258C74)[i];
    }
    for (i = 0; i < data_002284B8[kind]; i++) {
        ((unsigned short *)data_0025B110)[i] = ((unsigned short *)data_00258C78)[i];
    }
    data_0025B108 = operator new(data_002284F4[kind] * 4);
    func_0012DFC0(kind);
    for (i = 0; i < 15; i++) {
        records[kind][i].id = current[i].id;
        records[kind][i].values[0] = current[i].values[0];
        records[kind][i].values[1] = current[i].values[1];
        records[kind][i].values[2] = current[i].values[2];
        records[kind][i].values[3] = current[i].values[3];
        records[kind][i].values[4] = current[i].values[4];
        records[kind][i].values[5] = current[i].values[5];
        records[kind][i].values[6] = current[i].values[6];
        records[kind][i].values[7] = current[i].values[7];
        records[kind][i].values[8] = current[i].values[8];
        records[kind][i].x = current[i].x;
        records[kind][i].y = current[i].y;
        records[kind][i].flags = current[i].flags;
    }
    data_0025B0D8[0] = kind & 7;
    data_0025B0D8[1] = first * 0x1c + second;
    data_0025B0D8[2] = 0;
    data_0025B0D8[3] = 0;
    data_0025B0D8[4] = 'J';
    data_0025B0D8[5] = 'S';
    data_0025B0D8[6] = 'R';
    data_0025B0D8[7] = 'F';
    data_0025B0D8[0xb] = 0;
    data_0025B0D8[0xa] = 0;
    data_0025B0D8[9] = 0;
    data_0025B0D8[8] = 0;
    data_0025B0D8[0xf] = 0;
    data_0025B0D8[0xe] = 0;
    data_0025B0D8[0xd] = 0;
    data_0025B0D8[0xc] = 0;
    func_0012CB40(1, second);
    int result = func_0012CCB0('U', data_0025B0E8, kind, first, second + 0x1c);
    if (result == 1) {
        saved[second] = result;
        kinds[second] = data_0025B0D8[0];
    } else {
        char root[] = "X:\\";
        root[0] = 'U';
        func_0014720A(root, data_0025B0E8);
    }
    operator delete(data_0025B108);
    return result;
}
