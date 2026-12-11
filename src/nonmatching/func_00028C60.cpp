/* fuzzy: 99.5 */
extern "C" void *memcpy(void *destination, const void *source, unsigned int size);
extern "C" void *memset(void *destination, int value, unsigned int size);
extern "C" char *strcpy(char *destination, const char *source);
extern "C" char *strcat(char *destination, const char *source);
extern "C" unsigned int strlen(const char *text);
extern "C" char *__cdecl func_0017C880(const char *text, const char *pattern);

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

// An event (+0xc0c of object 7, one per index); see func_0002AD60. Field names follow func_0002AD60 where it
// uses them (+0x44 / +0x48 / +0x50 / +0x64 / +0x80 / +0x88 / +0xc8 / +0xcc).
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
    char unknown_60[4];
    unsigned int count64;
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
    char unknown_98[0x30];
    unsigned int motionCount;
    char **motions;
    char unknown_d0[0xb8];
    unsigned int count188;
    int *p18c, *p190, *p194, *p198;
    unsigned int count19c;
    int *p1a0, *p1a4;
};

// Reads an event's records and tables from `data` + 0x30 (func_00029F50 reads the part after them): four header
// words, the 0x12c-byte records, the +0x188 / +0x19c groups, the +0x20 entries with their point and word lists and
// blocks, +0x40, the +0x44 entries (three words, a box and a name), the +0x64 entries (ten words and a name), the
// +0xc8 motion names. Names drop a "jet2\" (also "Jet2\" for the +0x64 names) directory part; the +0x44 / +0x64
// names are padded to 4 bytes in the data. Retail passes `data` in eax (custom convention, see the conv column);
// here it is an ordinary parameter. `value` is not read.
void func_00028C60(char *data /* eax */, Event_0002AD60 *event, int value)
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
        event->motions = new char *[event->motionCount];
    }
    for (i = 0; i < event->motionCount; i++) {
        strcpy(buffer, (char *)w);
        size = strlen(buffer) + 1;
        char *found = func_0017C880(buffer, "jet2\\");
        if (found) {
            *found = 0;
            strcat(buffer, found + 5);
        }
        event->motions[i] = new char[size];
        strcpy(event->motions[i], buffer);
        w = (int *)((char *)w + size);
    }
}
