/* sym: ??0Object_00117E10@@QAE@IPAXH@Z = 0x00117BA0 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct BankEntry_00117BA0 {
    unsigned int value_00;
    char unknown_04[0x10];
};

extern BankEntry_00117BA0 *data_00224ED8[];
extern BankEntry_00117BA0 *data_00224FBC;

struct Object_00117E10 {
    unsigned int id;
    int count;
    int flags;
    unsigned int unknown_0c;
    unsigned int unknown_10;
    unsigned int *sizes;
    void **waves;
    unsigned int *entryValues;
    int *loopStarts;
    int *loopEnds;
    float *volumes;
    float *pitches;
    unsigned int *buffer_30;
    unsigned int *buffer_34;
    BankEntry_00117BA0 *table;

    Object_00117E10(unsigned int id, void *data, int flags);
};

// Constructs a sound bank from an in-memory sound archive: allocates per-sample metadata arrays,
// initializes default volume/pitch to 1.0f, walks each sample entry to record size/wave pointer/table value,
// and extracts 'smpl' chunk loop points (converted from 22050 Hz samples to milliseconds) for PCM waves.
Object_00117E10::Object_00117E10(unsigned int id, void *data, int flags)
{
    memset(this, 0, sizeof(*this));
    this->id = id;
    count = *(int *)((char *)data + 4);
    this->flags = flags;
    if (id >= 100)
        table = data_00224FBC;
    else
        table = data_00224ED8[id];

    sizes = (unsigned int *)operator new(count * 4);
    memset(sizes, 0, count * 4);
    waves = (void **)operator new(count * 4);
    memset(waves, 0, count * 4);
    entryValues = (unsigned int *)operator new(count * 4);
    memset(entryValues, 0, count * 4);
    loopStarts = (int *)operator new(count * 4);
    memset(loopStarts, 0, count * 4);
    loopEnds = (int *)operator new(count * 4);
    memset(loopEnds, 0, count * 4);
    pitches = (float *)operator new(count * 4);
    buffer_30 = (unsigned int *)operator new(count * 4);
    memset(buffer_30, 0, count * 4);
    buffer_34 = (unsigned int *)operator new(count * 4);
    memset(buffer_34, 0, count * 4);
    volumes = (float *)operator new(count * 4);

    for (int i = 0; i < count; i++) {
        volumes[i] = 1.0f;
        pitches[i] = 1.0f;
    }

    char *cursor = (char *)data + 0x10;
    for (int i = 0; i < count; i++) {
        char *entry = cursor;
        sizes[i] = *(unsigned int *)(cursor + 8);
        cursor += 0x10;
        waves[i] = cursor;
        cursor += 0x14;
        if (*(unsigned short *)cursor == 1) {
            cursor += 0x14;
            cursor += *(unsigned int *)cursor + 4;
            if (cursor[0] == 's' && cursor[1] == 'm' && cursor[2] == 'p' && cursor[3] == 'l') {
                if (*(unsigned int *)(cursor + 0x24) != 0) {
                    loopStarts[i] = (int)((float)*(unsigned int *)(cursor + 0x34) * 0.045351475f);
                    loopEnds[i] = (int)((float)*(unsigned int *)(cursor + 0x38) * 0.045351475f);
                }
            }
        }
        cursor = (char *)data + *(unsigned int *)(entry + 4);
        entryValues[i] = table[i].value_00;
    }
}
