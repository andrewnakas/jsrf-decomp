/* sym: ??0Object_00015D50@@QAE@PAX@Z = 0x00015420 */
/* sym: ??0Object_000416C0@@QAE@XZ = 0x000416C0 */
/* sym: ??0Object_00047470@@QAE@XZ = 0x00048100 */
/* sym: ??0Object_00069F00@@QAE@XZ = 0x00069A30 */
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" char *strcpy(char *destination, const char *source);
extern "C" char *strcat(char *destination, const char *source);
extern "C" unsigned int strlen(const char *text);
extern "C" char *__cdecl func_0017C880(const char *text, const char *pattern);
void __cdecl operator delete(void *memory) throw();

struct Frame_000479D0;
struct Surface_000476F0;
struct Device_00251D6C;
struct Interface_00251D74;
struct Header_0006E970;
struct Entry_0006E970;
struct Header_0006EA40;
struct Motion_0006EB20;
struct Event_0002A640;
struct Lists_0002ACE0;
struct Pack_0002ACE0;

extern Device_00251D6C *data_00251D6C;
extern Interface_00251D74 *data_00251D74;
extern int data_001EDE14[];
extern int data_001EDE28[];

// The base of the tables at 0x1CA490, 0x1CA5A8, 0x1CA5CC and 0x1CAA8C.
struct Object_00047470 {
    Object_00047470();
    virtual ~Object_00047470()
    {
        func_00047550();
    }
    virtual void func_00048190(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047470(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00048390(void *first, void *second, Frame_000479D0 *frame);
    virtual void func_00047540();
    virtual void func_00047690(int value, int argument);
    virtual void func_00047820(int value);
    virtual int func_00047550();
    virtual void func_00047600(Frame_000479D0 *frame);

    void func_000476F0(int argument);
    void func_00047710(int first, int second, int third);

    Surface_000476F0 *surface;
    Frame_000479D0 *frames;
    void *unknown_0c;
    int mode;
    int unknown_14;
    int unknown_18;
    int unknown_1c;
    int unknown_20;
    unsigned int flags;
    float unknown_28;
    int unknown_2c;
    int unknown_30;
    float unknown_34;
    float unknown_38;
    int unknown_3c;
    int unknown_40;
    int unknown_44;
    float colour[4];
    float unknown_58;
    int unknown_5c;
    int unknown_60;
    void (Object_00047470::*draw)(int argument);
    void (Object_00047470::*drawAt)(int first, int second, int third);
    void **unknown_6c;
    unsigned int unknown_70;
};

// The class whose table is at 0x1CA5CC.
struct Object_000416C0 : Object_00047470 {
    Object_000416C0();

    int unknown_74;
    int unknown_78;
    int unknown_7c;
    int unknown_80;
    int unknown_84;
    int unknown_88;
};

struct Object_00069F00 : Object_00047470 {
    Object_00069F00();

    char unknown_74[0x10];
};

// A 16-byte record kept by Object_00015D50.
struct Record_00015D10 {
    int unknown_00;
    int unknown_04;
    int unknown_08;
    int unknown_0c;
};

// The class whose table at 0x1C454C holds only its scalar deleting destructor 0x15D50 (constructor 0x15420; 0x118
// bytes, made by 0x1FD50 and others).
struct Object_00015D50 {
    Object_00015D50(void *owner);
    void func_00015480();
    void func_00015D90();
    virtual ~Object_00015D50()
    {
        if (buffer) {
            operator delete(buffer);
        }
    }

    int unknown_04;
    float unknown_08;
    float unknown_0c;
    float unknown_10;
    int unknown_14;
    int unknown_18[4];
    int unknown_28[4];
    void *owner;
    char unknown_3c[4];
    int random;
    char unknown_44[0x40];
    void *buffer;
    unsigned int count;
    Record_00015D10 records[8];
    char unknown_10c[0xc];
};

// An entry of a model pack (0x20 bytes): the offset of the next one from the pack at +0x4, the file chunk at +0x10;
// the model file itself follows the entry.
struct Entry_0002A640 {
    int unknown_00;
    int next;
    char unknown_08[8];
    char chunk[0x10];
};

// A model pack after its 0x10-byte header: how many entries, then the first entry at +0x10.
struct Pack_0002A640 {
    int unknown_00;
    unsigned int count;
    char unknown_08[8];
    Entry_0002A640 first;
};

// A model of an event: its data at +0x60.
struct Part_0002AD60 {
    char unknown_00[0x60];
    char *data;
};

// One slot of an event (0x78 bytes, cleared when made): its model first.
struct Slot_0002A2B0 {
    Object_00047470 *model;
    char unknown_04[0x74];
};

// The settings of one part (0x250 bytes): what func_0002AAA0 hands to the part, used when +0x38 is set.
struct Setting_0002AAA0 {
    int part_04;
    float part_08;
    float part_0c;
    int part_14;
    int part_18[4];
    int part_28[4];
    int model_3c;
    int unknown_34;
    int used;
    float part_10;
    char unknown_40[0x210];
};

// The event file's header (+0xe4): the part settings at +0x1648.
struct Header_0002AAA0 {
    char unknown_0000[0x1648];
    Setting_0002AAA0 settings[1];
};

struct Vector3 {
    float x;
    float y;
    float z;
};

// A record of an event (0x12c bytes): a header of five words, then groups of a count and tables of that many
// entries (Vector3 tables at +0x74 / +0x78 / +0x90 / +0xdc / +0x110 / +0x114).
struct Record_00028C60 {
    int header[5];
    unsigned int n14;
    int *p18, *p1c, *p20;
    unsigned int n24;
    int *p28, *p2c, *p30;
    unsigned int n34;
    int *p38, *p3c, *p40, *p44, *p48, *p4c, *p50, *p54;
    unsigned int n58;
    int *p5c, *p60, *p64, *p68, *p6c, *p70;
    Vector3 *v74, *v78;
    int *p7c;
    unsigned int n80;
    int *p84, *p88, *p8c;
    Vector3 *v90;
    unsigned int n94;
    int *p98, *p9c, *pa0;
    unsigned int na4;
    int *pa8, *pac, *pb0;
    unsigned int nb4;
    int *pb8, *pbc, *pc0;
    unsigned int nc4;
    int *pc8, *pcc, *pd0, *pd4, *pd8;
    Vector3 *vdc;
    int *pe0, *pe4;
    unsigned int ne8;
    int *pec, *pf0, *pf4;
    unsigned int nf8;
    int *pfc, *p100, *p104, *p108, *p10c;
    Vector3 *v110, *v114;
    int *p118;
    unsigned int n11c;
    int *p120, *p124, *p128;
};

// A 0x4b0-byte block copied whole from the data (one per +0x20 entry whose +0x28 word is set).
struct Block_00028C60 {
    int words[0x12c];
};

// A 0x18-byte box copied whole from the data (one per +0x44 entry).
struct Box_00028C60 {
    int words[6];
};

// An event (+0xc0c of object 7, one per index).
struct Event_0002AD60 {
    char *base;
    int unknown_04;
    int value08;
    int unknown_0c;
    int unknown_10;
    int unknown_14;
    unsigned int recordCount;
    Record_00028C60 *records;
    unsigned int count20;
    unsigned int *sizes24;
    int *flags28;
    int *p2c;
    Vector3 **points30;
    int **p34;
    Block_00028C60 **blocks38;
    unsigned int count3c;
    int *p40;
    unsigned int count44;
    unsigned int count48;
    char **names4c;
    int *skip50;
    int *p54;
    int *p58;
    Box_00028C60 **boxes5c;
    char **table60;
    int count64;
    int *p68;
    int *p6c;
    int *p70;
    int *p74;
    int *p78;
    int *p7c;
    int *flags80;
    int *p84;
    int *kinds88;
    int *p8c;
    int *p90;
    char **names94;
    int *uses98;
    Slot_0002A2B0 **slots9c;
    Object_00047470 **modelsA0;
    unsigned int modelCount;
    Object_00047470 **models;
    Object_00015D50 **parts;
    unsigned int partCounts[3];
    Part_0002AD60 **partLists[3];
    unsigned int motionCount;
    char **motionNames;
    char **motions;
    unsigned int idCount;
    int *ids;
    char unknown_dc[4];
    char **table64;
    char *header;
    unsigned int counts[5];
    int *tableFc[5];
    int *table110[5];
    int *table124[5];
    int *table138[5];
    int **table14c[5];
    unsigned int *sizes160[5];
    int mode174;
    int unknown_178;
    int unknown_17c;
    int unknown_180;
    char **names184;
    unsigned int count188;
    int *p18c, *p190, *p194, *p198;
    unsigned int count19c;
    int *p1a0, *p1a4;
};

struct Object_0006E130 {
    int func_0006E1C0(void *data);
};

extern Object_0006E130 data_00252790;

int func_0004EAA0(int value);
void __stdcall func_0006E970(Header_0006E970 *header, Entry_0006E970 *entries);
void __stdcall func_0006EA40(Header_0006EA40 *header);
void __stdcall func_0006EB20(Motion_0006EB20 *motion);
int __stdcall func_00145A5D(void *address, unsigned long size, unsigned long type);
int func_00119670(int first, int second);
int func_0002ABC0(int id);
void func_0002A640(Event_0002A640 *event, Pack_0002A640 *pack, int kind);
void func_0002ABF0(Lists_0002ACE0 *lists, Pack_0002ACE0 *pack);
void func_0002ACE0(Lists_0002ACE0 *lists, Pack_0002ACE0 *pack);

// The table at 0x1EC690: an id and the event's file name under D:\Media\Event\Event\ (20 bytes each).
struct Entry_2ABC0 {
    int id;
    const char *name;
    char unknown_08[0xc];
};

extern Entry_2ABC0 data_001EC690[];

// Object 7.
struct Object_000265A0 {
    char unknown_0000[0x748];
    int step;
    int unknown_74c;
    char *file;
    char *files[0x12c];
    int index;
    int unknown_c08;
    Event_0002AD60 *events[0x12c];
    int loaded[0x12c];

    int func_00025400();
    int func_00025DD0(const char *path, void **data);
    int func_0002AD60();
};

// Reads an event's records and tables from `data` + 0x30 (func_00029F50 reads the part after them): four header
// words, the 0x12c-byte records, the +0x188 / +0x19c groups, the +0x20 entries with their point and word lists and
// blocks, +0x40, the +0x44 entries (three words, a box and a name), the +0x64 entries (ten words and a name), the
// +0xc8 motion names. Names drop a "jet2\" (also "Jet2\" for the +0x64 names) directory part; the +0x44 / +0x64
// names are padded to 4 bytes in the data. Retail passes `data` in eax (custom convention, see the conv column);
// here it is an ordinary parameter. `value` is not read.
static void func_00028C60(char *data, Event_0002AD60 *event, int value)
{
    char buffer[260];
    int *w = (int *)(data + 0x30);
    unsigned int i;
    unsigned int size;
    unsigned int j;

    event->unknown_04 = *w++;
    event->unknown_0c = *w++;
    event->unknown_10 = *w++;
    event->unknown_14 = *w++;
    event->recordCount = *w++;
    event->records = new Record_00028C60[event->recordCount];
    memset(event->records, 0, event->recordCount * sizeof(Record_00028C60));
    for (i = 0; i < event->recordCount; i++) {
        Record_00028C60 *record = &event->records[i];
        record->header[0] = *w++;
        record->header[1] = *w++;
        record->header[2] = *w++;
        record->header[3] = *w++;
        record->header[4] = *w++;
        record->n14 = *w++;
        if (record->n14 != 0) {
            record->p18 = new int[record->n14];
            record->p1c = new int[record->n14];
            record->p20 = new int[record->n14];
        }
        for (j = 0; j < record->n14; j++) {
            record->p18[j] = *w++;
            record->p1c[j] = *w++;
            record->p20[j] = *w++;
        }
        record->n24 = *w++;
        if (record->n24 != 0) {
            record->p28 = new int[record->n24];
            record->p2c = new int[record->n24];
            record->p30 = new int[record->n24];
        }
        for (j = 0; j < record->n24; j++) {
            record->p28[j] = *w++;
            record->p2c[j] = *w++;
            record->p30[j] = *w++;
        }
        record->n34 = *w++;
        if (record->n34 != 0) {
            record->p38 = new int[record->n34];
            record->p3c = new int[record->n34];
            record->p40 = new int[record->n34];
            record->p44 = new int[record->n34];
            record->p48 = new int[record->n34];
            record->p4c = new int[record->n34];
            record->p50 = new int[record->n34];
            record->p54 = new int[record->n34];
        }
        for (j = 0; j < record->n34; j++) {
            record->p38[j] = *w++;
            record->p3c[j] = *w++;
            record->p40[j] = *w++;
            record->p44[j] = *w++;
            record->p48[j] = *w++;
            record->p4c[j] = *w++;
            record->p50[j] = *w++;
            record->p54[j] = *w++;
        }
        record->n58 = *w++;
        if (record->n58 != 0) {
            record->p5c = new int[record->n58];
            record->p60 = new int[record->n58];
            record->p64 = new int[record->n58];
            record->p68 = new int[record->n58];
            record->p6c = new int[record->n58];
            record->p70 = new int[record->n58];
            record->v74 = new Vector3[record->n58];
            record->v78 = new Vector3[record->n58];
            record->p7c = new int[record->n58];
        }
        for (j = 0; j < record->n58; j++) {
            record->p5c[j] = *w++;
            record->p60[j] = *w++;
            record->p64[j] = *w++;
            record->p7c[j] = *w++;
            record->p68[j] = *w++;
            record->p6c[j] = *w++;
            record->p70[j] = *w++;
            record->v74[j] = *(Vector3 *)w;
            w += 3;
            record->v78[j] = *(Vector3 *)w;
            w += 3;
        }
        record->n80 = *w++;
        if (record->n80 != 0) {
            record->p84 = new int[record->n80];
            record->p88 = new int[record->n80];
            record->p8c = new int[record->n80];
            record->v90 = new Vector3[record->n80];
        }
        for (j = 0; j < record->n80; j++) {
            record->p84[j] = *w++;
            record->p88[j] = *w++;
            record->p8c[j] = *w++;
            record->v90[j] = *(Vector3 *)w;
            w += 3;
        }
        record->n94 = *w++;
        if (record->n94 != 0) {
            record->p98 = new int[record->n94];
            record->p9c = new int[record->n94];
            record->pa0 = new int[record->n94];
        }
        for (j = 0; j < record->n94; j++) {
            record->p98[j] = *w++;
            record->p9c[j] = *w++;
            record->pa0[j] = *w++;
        }
        record->na4 = *w++;
        if (record->na4 != 0) {
            record->pa8 = new int[record->na4];
            record->pac = new int[record->na4];
            record->pb0 = new int[record->na4];
        }
        for (j = 0; j < record->na4; j++) {
            record->pa8[j] = *w++;
            record->pac[j] = *w++;
            record->pb0[j] = *w++;
        }
        record->nb4 = *w++;
        if (record->nb4 != 0) {
            record->pb8 = new int[record->nb4];
            record->pbc = new int[record->nb4];
            record->pc0 = new int[record->nb4];
        }
        for (j = 0; j < record->nb4; j++) {
            record->pb8[j] = *w++;
            record->pbc[j] = *w++;
            record->pc0[j] = *w++;
        }
        record->nc4 = *w++;
        if (record->nc4 != 0) {
            record->pc8 = new int[record->nc4];
            record->pcc = new int[record->nc4];
            record->pd0 = new int[record->nc4];
            record->pd4 = new int[record->nc4];
            record->pd8 = new int[record->nc4];
            record->vdc = new Vector3[record->nc4];
            record->pe0 = new int[record->nc4];
            record->pe4 = new int[record->nc4];
        }
        for (j = 0; j < record->nc4; j++) {
            record->pc8[j] = *w++;
            record->pcc[j] = *w++;
            record->pd0[j] = *w++;
            record->pd4[j] = *w++;
            record->pd8[j] = *w++;
            record->vdc[j] = *(Vector3 *)w;
            w += 3;
            record->pe0[j] = *w++;
            record->pe4[j] = *w++;
        }
        record->ne8 = *w++;
        if (record->ne8 != 0) {
            record->pec = new int[record->ne8];
            record->pf0 = new int[record->ne8];
            record->pf4 = new int[record->ne8];
        }
        for (j = 0; j < record->ne8; j++) {
            record->pec[j] = *w++;
            record->pf0[j] = *w++;
            record->pf4[j] = *w++;
        }
        record->nf8 = *w++;
        if (record->nf8 != 0) {
            record->pfc = new int[record->nf8];
            record->p100 = new int[record->nf8];
            record->p104 = new int[record->nf8];
            record->p108 = new int[record->nf8];
            record->p10c = new int[record->nf8];
            record->v110 = new Vector3[record->nf8];
            record->v114 = new Vector3[record->nf8];
            record->p118 = new int[record->nf8];
        }
        for (j = 0; j < record->nf8; j++) {
            record->pfc[j] = *w++;
            record->p100[j] = *w++;
            record->p104[j] = *w++;
            record->p108[j] = *w++;
            record->p10c[j] = *w++;
            record->v110[j] = *(Vector3 *)w;
            w += 3;
            record->v114[j] = *(Vector3 *)w;
            w += 3;
        }
        record->n11c = *w++;
        if (record->n11c != 0) {
            record->p120 = new int[record->n11c];
            record->p124 = new int[record->n11c];
            record->p128 = new int[record->n11c];
        }
        for (j = 0; j < record->n11c; j++) {
            record->p120[j] = *w++;
            record->p124[j] = *w++;
            record->p128[j] = *w++;
            w += 2;
        }
    }

    event->count188 = *w++;
    if (event->count188 != 0) {
        event->p18c = new int[event->count188];
        event->p190 = new int[event->count188];
        event->p194 = new int[event->count188];
        event->p198 = new int[event->count188];
    }
    for (i = 0; i < event->count188; i++) {
        event->p18c[i] = *w++;
        event->p190[i] = *w++;
        event->p194[i] = *w++;
        event->p198[i] = *w++;
    }
    event->count19c = *w++;
    if (event->count19c != 0) {
        event->p1a0 = new int[event->count19c];
        event->p1a4 = new int[event->count19c];
    }
    for (i = 0; i < event->count19c; i++) {
        event->p1a0[i] = *w++;
        event->p1a4[i] = *w++;
    }

    event->count20 = *w++;
    if (event->count20 != 0) {
        event->sizes24 = new unsigned int[event->count20];
        event->flags28 = new int[event->count20];
        event->p2c = new int[event->count20];
        event->points30 = new Vector3 *[event->count20];
        event->p34 = new int *[event->count20];
    }
    for (i = 0; i < event->count20; i++) {
        event->flags28[i] = *w++;
        event->p2c[i] = *w++;
        event->sizes24[i] = *w++;
        event->points30[i] = new Vector3[event->sizes24[i]];
        memcpy(event->points30[i], w, event->sizes24[i] * sizeof(Vector3));
        w += event->sizes24[i] * 3;
        event->p34[i] = new int[event->sizes24[i]];
        memcpy(event->p34[i], w, event->sizes24[i] * sizeof(int));
        w += event->sizes24[i];
    }
    if (event->count20 != 0) {
        event->blocks38 = new Block_00028C60 *[event->count20];
        memset(event->blocks38, 0, event->count20 * sizeof(Block_00028C60 *));
    }
    for (i = 0; i < event->count20; i++) {
        if (event->flags28[i] != 0) {
            event->blocks38[i] = new Block_00028C60;
            *event->blocks38[i] = *(Block_00028C60 *)w;
            w += 0x12c;
        }
    }

    event->count3c = *w++;
    if (event->count3c != 0) {
        event->p40 = new int[event->count3c];
        memcpy(event->p40, w, event->count3c * sizeof(int));
        w += event->count3c;
    }

    event->count44 = *w++;
    event->count48 = *w++;
    if (event->count44 != 0) {
        event->names4c = new char *[event->count44];
        event->skip50 = new int[event->count44];
        event->p54 = new int[event->count44];
        event->p58 = new int[event->count44];
        event->boxes5c = new Box_00028C60 *[event->count44];
    }
    for (i = 0; i < event->count44; i++) {
        event->skip50[i] = *w++;
        event->p54[i] = *w++;
        event->p58[i] = *w++;
        event->boxes5c[i] = new Box_00028C60;
        *event->boxes5c[i] = *(Box_00028C60 *)w;
        w += 6;
        strcpy(buffer, (char *)w);
        size = strlen(buffer) + 1;
        char *found = func_0017C880(buffer, "jet2\\");
        if (found) {
            *found = 0;
            strcat(buffer, found + 5);
        }
        event->names4c[i] = new char[size];
        strcpy(event->names4c[i], buffer);
        w = (int *)((char *)w + size);
        w = (int *)((char *)w + (((unsigned int)w & 3) ? 4 - ((unsigned int)w & 3) : 0));
    }

    event->count64 = *w++;
    if (event->count64 != 0) {
        event->names94 = new char *[event->count64];
        event->p6c = new int[event->count64];
        event->p70 = new int[event->count64];
        event->p74 = new int[event->count64];
        event->p78 = new int[event->count64];
        event->p7c = new int[event->count64];
        event->flags80 = new int[event->count64];
        event->p84 = new int[event->count64];
        event->kinds88 = new int[event->count64];
        event->p8c = new int[event->count64];
        event->p90 = new int[event->count64];
        event->p68 = new int[event->count64];
    }
    for (i = 0; i < event->count64; i++) {
        event->p6c[i] = *w++;
        event->p70[i] = *w++;
        event->p74[i] = *w++;
        event->p78[i] = *w++;
        event->p7c[i] = *w++;
        event->flags80[i] = *w++;
        event->p84[i] = *w++;
        event->kinds88[i] = *w++;
        event->p8c[i] = *w++;
        event->p90[i] = *w++;
        strcpy(buffer, (char *)w);
        size = strlen(buffer) + 1;
        char *found = func_0017C880(buffer, "jet2\\");
        if (found) {
            *found = 0;
            strcat(buffer, found + 5);
        } else {
            found = func_0017C880(buffer, "Jet2\\");
            if (found) {
                *found = 0;
                strcat(buffer, found + 5);
            }
        }
        event->names94[i] = new char[size];
        strcpy(event->names94[i], buffer);
        w = (int *)((char *)w + size);
        w = (int *)((char *)w + (((unsigned int)w & 3) ? 4 - ((unsigned int)w & 3) : 0));
    }

    event->motionCount = *w++;
    if (event->motionCount != 0) {
        event->motionNames = new char *[event->motionCount];
    }
    for (i = 0; i < event->motionCount; i++) {
        strcpy(buffer, (char *)w);
        size = strlen(buffer) + 1;
        char *found = func_0017C880(buffer, "jet2\\");
        if (found) {
            *found = 0;
            strcat(buffer, found + 5);
        }
        event->motionNames[i] = new char[size];
        strcpy(event->motionNames[i], buffer);
        w = (int *)((char *)w + size);
    }
}

// Reads an event's tables from `data`: four header words, five counts, five tables of counts[k] words each
// (+0x160 first), per-entry word lists sized by +0x160, then strings ending in "$r"; the strings of group
// `value` are copied to +0x184. Retail passes `data` in eax (custom convention, see the conv column); here it is
// an ordinary parameter.
static void func_00029F50(Event_0002AD60 *event, char *data, int value)
{
    int *words = (int *)data;
    unsigned int k;
    unsigned int j;
    unsigned int i;

    event->value08 = value;
    event->unknown_17c = *words++;
    event->unknown_180 = *words++;
    event->mode174 = *words++;
    if (value == 0) {
        event->mode174 = 3;
    } else {
        event->mode174 = 1;
    }
    event->unknown_178 = *words++;
    for (k = 0; k < 5; k++) {
        event->counts[k] = *words++;
    }

    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->sizes160[k] = new unsigned int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->sizes160[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->tableFc[k] = new int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->tableFc[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->table110[k] = new int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->table110[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->table124[k] = new int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->table124[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->table138[k] = new int[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->table138[k][j] = *words++;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (event->counts[k] > 0) {
            event->table14c[k] = new int *[event->counts[k]];
            for (j = 0; j < event->counts[k]; j++) {
                event->table14c[k][j] = new int[event->sizes160[k][j]];
                for (i = 0; i < event->sizes160[k][j]; i++) {
                    event->table14c[k][j][i] = *words++;
                }
            }
        }
    }

    char *text = (char *)words;
    for (k = 0; k < (unsigned int)value; k++) {
        for (j = 0; j < event->counts[k]; j++) {
            for (i = 0; i < event->sizes160[k][j]; i++) {
                while (text[0] != '$' || text[1] != 'r') {
                    text++;
                }
                text += 2;
            }
        }
    }

    char *end = text;
    event->names184 = new char *[event->counts[value]];
    for (j = 0; j < event->counts[value]; j++) {
        i = 0;
        for (;;) {
            if (end[0] == '$' && end[1] == 'r') {
                end += 2;
                if (++i >= event->sizes160[value][j]) {
                    break;
                }
            }
            end++;
        }
        unsigned int length = end - text + 1;
        event->names184[j] = new char[length];
        memcpy(event->names184[j], text, length);
        event->names184[j][length - 1] = 0;
        text = end;
    }
}

// The slots of the event file `data` (the func_0002A640 pattern for the pack at +0x10), when +0x64 is not 0: a use
// count table (+0x98) and +0x64 cleared 0x78-byte slots (+0x9c); then per slot +0x68 is set and, for those whose
// +0x88 entry is 1, the next pack entry's offsets are resolved by func_0006E970, the use count rises and the slot gets
// a new Object_00047470 (+0x78 entry 0) or Object_000416C0 with +0x84 = 0x102, flag 2 of bits 1-3, set up by its
// third virtual (+0x6c entry set) or second, with the device, the interface and the entry's model file; +0x44 from
// func_0004EAA0 (1 when the +0x74 entry is set), the mode from data_001EDE14 (+0xc set) or data_001EDE28 by the +0x70
// entry, and +0x18 = 1. Retail passes `event` in esi (custom convention, see the conv column); here it is an ordinary
// parameter.
static void func_0002A2B0(Event_0002AD60 *event, char *data)
{
    if (event->count64) {
        event->uses98 = (int *)operator new(event->count64 * 4);
        memset(event->uses98, 0, event->count64 * 4);
        event->slots9c = (Slot_0002A2B0 **)operator new(event->count64 * 4);
        memset(event->slots9c, 0, event->count64 * 4);
        int i;
        for (i = 0; i < event->count64; i++) {
            event->slots9c[i] = (Slot_0002A2B0 *)operator new(sizeof(Slot_0002A2B0));
            memset(event->slots9c[i], 0, sizeof(Slot_0002A2B0));
        }
        data += 0x10;
        Entry_0002A640 *entry = &((Pack_0002A640 *)data)->first;
        for (i = 0; i < event->count64; i++) {
            event->p68[i] = 1;
            if (event->kinds88[i] == 1) {
                Entry_0002A640 *current = entry++;
                func_0006E970((Header_0006E970 *)entry[-1].chunk, (Entry_0006E970 *)entry);
                event->uses98[i]++;
                if (event->p78[i] == 0) {
                    event->slots9c[i]->model = new Object_00047470;
                } else {
                    event->slots9c[i]->model = new Object_000416C0;
                    ((Object_000416C0 *)event->slots9c[i]->model)->unknown_84 = 0x102;
                }
                Object_00047470 *model = event->slots9c[i]->model;
                model->flags &= ~2;
                model->flags |= 2;
                model->flags &= ~8;
                model->flags &= ~4;
                if (event->p6c[i])
                    model->func_00047470(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
                else
                    model->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
                if (!event->p74[i])
                    model->unknown_44 = func_0004EAA0(0);
                else
                    model->unknown_44 = func_0004EAA0(1);
                if (model->unknown_0c)
                    model->mode = data_001EDE14[event->p70[i]];
                else
                    model->mode = data_001EDE28[event->p70[i]];
                model->unknown_18 = 1;
                entry = (Entry_0002A640 *)(data + current->next);
            }
        }
    }
}

// The event's models (+0xa0, +0x64 of them, cleared): for each entry with +0x80 set and kind 1 (+0x88), the next
// entry of the part `data` is set up by func_0006E970 and builds an Object_00069F00 with flag 2.
// Retail passes `event` in esi (custom convention, see the conv column); here it is an ordinary parameter.
static void func_0002A500(Event_0002AD60 *event, char *data)
{
    if (!event->count64)
        return;
    event->modelsA0 = (Object_00047470 **)operator new(event->count64 * 4);
    memset(event->modelsA0, 0, event->count64 * 4);
    data += 0x10;
    char *entry = data + 0x10;
    for (int i = 0; i < event->count64; i++) {
        if (event->flags80[i] != 0 && event->kinds88[i] == 1) {
            char *current = entry;
            entry += 0x20;
            func_0006E970((Header_0006E970 *)(entry - 0x10), (Entry_0006E970 *)entry);
            event->modelsA0[i] = new Object_00069F00;
            event->modelsA0[i]->flags &= ~2;
            event->modelsA0[i]->flags |= 2;
            event->modelsA0[i]->func_00048190(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
            entry = data + *(int *)(current + 4);
        }
    }
}

// The models of the event file `data` (the func_0002A640 pattern for the pack at +0x10): the count (+0xa4), the model
// table (+0xa8) and the part table func_0002AAA0 fills (+0xac), and per entry the file's offsets resolved by
// func_0006E970, a new Object_00047470 (flag 2 of bits 1-3) set up by its third virtual with the device, the interface
// and the entry's model file, +0x44 from func_0004EAA0(0) and mode 5 with +0xc set, else 2. Retail clears the +0xa8
// table twice (0x2A828 / 0x2A85C; the second `rep stosd` reloads +0xa8) and never clears +0xac.
// Retail passes `event` in ebx (custom convention, see the conv column); here it is an ordinary parameter.
static void func_0002A7D0(Event_0002AD60 *event, char *data)
{
    data += 0x10;
    event->modelCount = ((Pack_0002A640 *)data)->count;
    if (event->modelCount > 0) {
        event->models = new Object_00047470 *[event->modelCount];
        memset(event->models, 0, event->modelCount * 4);
        event->parts = new Object_00015D50 *[event->modelCount];
        memset(event->models, 0, event->modelCount * 4);
        Entry_0002A640 *entry = &((Pack_0002A640 *)data)->first;
        for (unsigned int i = 0; i < event->modelCount; i++) {
            Entry_0002A640 *current = entry++;
            func_0006E970((Header_0006E970 *)entry[-1].chunk, (Entry_0006E970 *)entry);
            event->models[i] = new Object_00047470;
            Object_00047470 *model = event->models[i];
            model->flags &= ~2;
            model->flags |= 2;
            model->flags &= ~8;
            model->flags &= ~4;
            model->func_00047470(data_00251D6C, data_00251D74, (Frame_000479D0 *)entry);
            model->unknown_44 = func_0004EAA0(0);
            model->mode = model->unknown_0c ? 5 : 2;
            entry = (Entry_0002A640 *)(data + current->next);
        }
    }
}

// The ids of the part `data`: its count (+0xd4) and one id per entry from func_0006E1C0 of 0x252790 (+0xd8).
// Retail passes `event` in ebx (custom convention, see the conv column); here it is an ordinary parameter.
static void func_0002A940(Event_0002AD60 *event, char *data)
{
    data += 0x10;
    char *entry = data + 0x10;
    event->idCount = *(unsigned int *)(data + 4);
    if (event->idCount > 0) {
        event->ids = (int *)operator new(event->idCount * 4);
        for (unsigned int i = 0; i < event->idCount; i++) {
            event->ids[i] = data_00252790.func_0006E1C0(entry + 0x10);
            entry = data + *(int *)(entry + 4);
        }
    }
}

// For each of the +0x64 entries of kind 1 (+0x88): the next entry of the part `data` becomes its table entry
// (+0xe0) and the data of its first model (+0x9c).
// Retail passes `data` in eax (custom convention, see the conv column); here it is an ordinary parameter.
static void func_0002A9B0(Event_0002AD60 *event, char *data)
{
    char *list = data + 0x10;
    char *entry = list + 0x10;
    for (unsigned int i = 0; i < event->count64; i++) {
        if (event->kinds88[i] == 1) {
            event->table64[i] = entry + 0x10;
            ((Part_0002AD60 *)event->slots9c[i]->model)->data = event->table64[i];
            entry = list + *(int *)(entry + 4);
        }
    }
}

// The data of the models at +0xa8 of the event: the entries of the part `data` (+0x10 on), one per model.
// Retail passes `data` in eax and `event` in esi (custom convention; the conv column lists only eax, but the
// function reads esi at 0x2aa21 too); here both are ordinary parameters.
static void func_0002AA10(Event_0002AD60 *event, char *data)
{
    char *list = data + 0x10;
    char *entry = list + 0x10;
    for (unsigned int i = 0; i < *(unsigned int *)(list + 4); i++) {
        ((Part_0002AD60 *)event->models[i])->data = entry + 0x10;
        entry = list + *(int *)(entry + 4);
    }
}

// For each of the +0x44 + +0x48 entries not skipped (+0x50): the next entry of the part `data` becomes its table
// entry (+0x60), handed to func_0006EA40.
// Retail passes `event` in esi (custom convention, see the conv column); here it is an ordinary parameter.
static void func_0002AA40(Event_0002AD60 *event, char *data)
{
    char *list = data + 0x10;
    char *entry = list + 0x10;
    for (unsigned int i = 0; i < event->count44 + event->count48; i++) {
        if (event->skip50[i] == 0) {
            event->table60[i] = entry + 0x10;
            func_0006EA40((Header_0006EA40 *)event->table60[i]);
            entry = list + *(int *)(entry + 4);
        }
    }
}

// One Object_00015D50 per model of the event (+0xac, owner the model), set up by func_00015D90; when the model's
// settings in the header (+0xe4, 0x250 bytes each from +0x1648) are in use (+0x38), they go to the part (+0x4 ..
// +0x14, and the first three of the two four-int vectors +0x18 / +0x28 a component at a time, the fourth
// cleared), +0x30 of them to +0x3c of the model, and func_00015480 applies them.
// Retail passes `event` in edi (custom convention, see the conv column); here it is an ordinary parameter.
static void func_0002AAA0(Event_0002AD60 *event)
{
    if (event->modelCount > 0) {
        for (unsigned int i = 0; i < event->modelCount; i++) {
            Object_00015D50 *part = new Object_00015D50(event->models[i]);
            event->parts[i] = part;
            part->func_00015D90();
            Setting_0002AAA0 *setting = &((Header_0002AAA0 *)event->header)->settings[i];
            if (setting->used) {
                part->unknown_04 = setting->part_04;
                part->unknown_08 = setting->part_08;
                part->unknown_0c = setting->part_0c;
                part->unknown_14 = setting->part_14;
                for (int k = 0; k < 3; k++) {
                    part->unknown_18[k] = setting->part_18[k];
                    part->unknown_28[k] = setting->part_28[k];
                }
                part->unknown_18[3] = 0;
                part->unknown_28[3] = 0;
                part->unknown_10 = setting->part_10;
                event->models[i]->unknown_3c = setting->model_3c;
                part->func_00015480();
            }
        }
    }
}

// Moves to the chunk after `data` in the event's .bin file and gives the parts of list `kind` the entries of it, one
// each: an entry's data starts 0x10 bytes in, and its +4 word is the offset of the next entry from the chunk's body.
// Returns the chunk.
static __forceinline char *setData(Event_0002AD60 *event, char *file, char *data, int kind)
{
    char *chunk = file + *(int *)(data + 4);
    char *list = chunk + 0x10;
    char *entry = list + 0x10;
    for (unsigned int i = 0; i < event->partCounts[kind]; ++i) {
        char *header = entry;
        entry += 0x10;
        event->partLists[kind][i]->data = entry;
        // FAKEMATCH: the one-pass loop keeps the step to the next entry in a block of its own, so the compiler does
        // not fold `chunk + 0x10` into it. Retail keeps chunk and list in two registers through each of the three
        // loops (edx/edi at 0x2B14F, edi/edx at 0x2B19F, edx/edi at 0x2B1EF; the steps add list at 0x2B180,
        // 0x2B1D0 and 0x2B220) and saves the entry around `entry += 0x10` (0x2B169 to 0x2B173).
        for (int pass = 0; pass < 1; pass++)
            entry = list + *(int *)(header + 4);
    }
    return chunk;
}

// Loads the current event (+0xc04) a step at a time (+0x748): <name>.dat (D:\Media\Event\Event\, name from the
// table at 0x1EC690), whose parts the conv helpers read into the event before it is freed; then the event's tables
// (+0xe0, +0x60, +0xd0, cleared) and <name>.bin (kept at +0x754 per index), whose parts give the event's header
// (+0xe4), the data of its three part lists (+0xbc..+0xc4) and its motions (+0xd0, each to func_0006EB20). Step 4
// clears +0xc08, marks the event loaded (+0x10bc) and returns 1; an event already loaded goes straight to step 4.
int Object_000265A0::func_0002AD60()
{
    char path[260] = "";
    Event_0002AD60 *event = events[index];
    char *data;
    char *list;
    char *entry;
    char *chunk;
    switch (step) {
    case 0:
        if (loaded[index]) {
            step = 4;
            return 0;
        }
        strcpy(path, "D:\\Media\\Event\\Event\\");
        strcat(path, data_001EC690[func_0002ABC0(index)].name);
        strcat(path, ".dat");
        if (func_00025DD0(path, (void **)&file))
            step = 1;
        break;
    case 1:
        if (!func_00025400())
            break;
        data = file + 0x10;
        if (unknown_74c)
            func_00028C60(data, event, unknown_74c);
        data = file + *(int *)(data + 4);
        if (!unknown_74c)
            func_00028C60(data, event, 0);
        data = file + *(int *)(data + 4);
        chunk = data;
        data += 0x10;
        data += 0x10;
        if (*(int *)(data + 8))
            func_00029F50(event, data + 0x10, unknown_74c);
        data = file + *(int *)(chunk + 4);
        func_0002A2B0(event, data);
        data = file + *(int *)(data + 4);
        func_0002A640((Event_0002A640 *)event, (Pack_0002A640 *)data, 0);
        data = file + *(int *)(data + 4);
        func_0002A640((Event_0002A640 *)event, (Pack_0002A640 *)data, 1);
        data = file + *(int *)(data + 4);
        func_0002A640((Event_0002A640 *)event, (Pack_0002A640 *)data, 2);
        data = file + *(int *)(data + 4);
        func_0002A7D0(event, data);
        data = file + *(int *)(data + 4);
        func_0002A500(event, data);
        data = file + *(int *)(data + 4);
        func_0002A940(event, data);
        data = file + *(int *)(data + 4);
        func_0002ABF0((Lists_0002ACE0 *)event, (Pack_0002ACE0 *)data);
        data = file + *(int *)(data + 4) + 0x10;
        if (*(unsigned int *)(data + 4) > 0)
            func_00119670((int)(event->base + 0x64), (int)data);
        func_00145A5D(file, 0, 0x8000);
        file = 0;
        step = 2;
        break;
    case 2: {
        if (event->count64)
            event->table64 = (char **)operator new(event->count64 * 4);
        if (event->count44)
            event->table60 = (char **)operator new((event->count48 + event->count44) * 4);
        if (event->motionCount)
            event->motions = (char **)operator new(event->motionCount * 4);
        memset(event->table64, 0, event->count64 * 4);
        memset(event->table60, 0, event->count44 * 4);
        memset(event->motions, 0, event->motionCount * 4);
        int current = index;
        strcpy(path, "D:\\Media\\Event\\Event\\");
        strcat(path, data_001EC690[func_0002ABC0(current)].name);
        strcat(path, ".bin");
        step = func_00025DD0(path, (void **)&files[current]) ? 3 : 4;
        break;
    }
    case 3: {
        if (!func_00025400())
            break;
        data = files[index] + 0x10;
        event->header = data + 0x30;
        data = files[index] + *(int *)(data + 4);
        func_0002A9B0(event, data);
        data = setData(event, files[index], data, 0);
        data = setData(event, files[index], data, 1);
        data = setData(event, files[index], data, 2);
        data = files[index] + *(int *)(data + 4);
        func_0002AA10(event, data);
        data = files[index] + *(int *)(data + 4);
        func_0002AA40(event, data);
        data = files[index] + *(int *)(data + 4);
        chunk = data;
        data += 0x10;
        entry = data + 0x10;
        for (int j = 0; j < (int)event->motionCount; j++) {
            event->motions[j] = entry + 0x10;
            event->motions[j] += 8;
            func_0006EB20((Motion_0006EB20 *)event->motions[j]);
            entry = data + *(int *)(entry + 4);
        }
        func_0002ACE0((Lists_0002ACE0 *)event, (Pack_0002ACE0 *)(files[index] + *(int *)(chunk + 4)));
        func_0002AAA0(event);
        step = 4;
        break;
    }
    case 4:
        unknown_c08 = 0;
        loaded[index] = 1;
        return 1;
    }
    return 0;
}
