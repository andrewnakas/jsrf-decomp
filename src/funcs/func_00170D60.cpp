/* const: 0x10000 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);

struct Guid;
struct Unknown;
struct SoundBuffer;
struct Sound;
struct Stream;

// The wave format (WAVEFORMATEX): the tag, the channels, the rate, the bytes per second and the block size.
struct Format {
    unsigned short tag;
    unsigned short channels;
    unsigned long rate;
    unsigned long bytesPerSecond;
    unsigned short blockAlign;
    unsigned short bits;
};

// The settings block the file objects take and give (0x30 bytes): the size, the flags, then the values (+0x14 the
// length; +0x28 is cleared again by the open loop).
struct Settings {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08[3];
    unsigned long length;
    unsigned long unknown_18[4];
    unsigned long unknown_28;
    unsigned long unknown_2c;
};

// The file object an entry opens (MRIFFFile, the interface 0x1E3CF0).
struct Interface_001E3CF0 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(unsigned long position, unsigned long origin);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall slot10(const Settings *settings);
    virtual long __stdcall slot11(Settings *settings);
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual long __stdcall slot21(Format **format, unsigned long *length, unsigned long reserved);
};

// Opens a file object (0x172FA0).
long __stdcall func_00172FA0(void *argument1, void *argument2, void *argument3, void *argument4, void *argument5,
                             Interface_001E3CF0 **object, Unknown *outer);

// The library's calls: 0x1A0BE2 (create a buffer), 0x19F214 (set its position), 0x19E50D (release it).
long __stdcall func_001A0BE2(Sound *sound, const void *description, SoundBuffer **buffer, Unknown *outer);
long __stdcall func_0019F214(SoundBuffer *buffer, unsigned long position);
unsigned long __stdcall func_0019E50D(Stream *stream);

// The DirectSound buffer, called through inline wrappers of the library's functions.
struct SoundBuffer {
    long rewind(unsigned long position)
    {
        return func_0019F214(this, position);
    }
};

// The DirectSound object; creating a buffer goes through the library's call.
struct Sound {
    long createBuffer(const void *description, SoundBuffer **buffer)
    {
        return func_001A0BE2(this, description, buffer, 0);
    }
};

// The mix bins of the speaker setting the buffer can use.
extern unsigned long data_0022EBD4[];

// An entry of the list of sources (0x254 bytes): the kind flags, the name or the memory block, and its file object.
struct Entry {
    unsigned long unknown_00;
    unsigned long flags;
    unsigned long unknown_08[2];
    void *source;
    unsigned long size;
    unsigned long offset;
    unsigned short channels;
    char unknown_1e[0xf6];
    char path[0x128];
    Interface_001E3CF0 *file;
    char unknown_240[0x14];
};

// The buffer description (DSBUFFERDESC, 0x18 bytes at +0x18).
struct BufferDescription {
    unsigned long size;
    unsigned long flags;
    unsigned long bytes;
    Format *format;
    void *mixBins;
    unsigned long reserved;
};

// The mix bins (+0x83c): the count and the array.
struct MixBins {
    unsigned long count;
    unsigned long *bins;
};

// The streaming sound class whose table is at 0x1E3C08.
struct Object_001E3C08 {
    virtual long __stdcall slot0(const Guid &id, void **object);

    char unknown_04[8];
    Sound *sound;
    SoundBuffer *buffer;
    char unknown_14[4];
    BufferDescription description;
    char unknown_30[0xc4];
    Format *format;
    char unknown_f8[0x28];
    unsigned long blockSize;
    char unknown_124[8];
    Interface_001E3CF0 *stream;
    char unknown_130[0x10];
    unsigned long bufferFlags;
    char unknown_144[0x208];
    unsigned long latency;
    char unknown_350[0x6c];
    char allocator;
    Entry *first;
    Entry *last;
    Entry *end;
    unsigned long current;
    char unknown_3d0[0x46c];
    MixBins mixBins;
    unsigned long caps;
};

// Prepares the buffer: opens every entry's file (by name, from memory or from a block of the file) and readies it,
// takes the first one as the stream, sizes the halves from its format and the latency (ADPCM: whole blocks, else
// multiples of 0x800 bytes), creates the buffer and rewinds it. On failure lets go of what it made.
long __stdcall func_00170D60(Object_001E3C08 *self)
{
    long result = 0x80004005;
    for (Entry *entry = self->first; entry != self->last; entry++) {
        if (entry->flags & 0xc)
            result = func_00172FA0(0, &entry->source, entry->path, 0, (void *)0xc, &entry->file, 0);
        else if (entry->flags & 0x1e0)
            result = func_00172FA0(entry->source, (void *)entry->size, (void *)entry->offset,
                                   (void *)entry->channels, (void *)1, &entry->file, 0);
        else
            result = func_00172FA0(0, 0, entry->source, (void *)entry->size, (void *)2, &entry->file, 0);
        if (result < 0)
            break;
        Settings settings;
        memset(&settings, 0, sizeof(settings));
        unsigned long length;
        settings.unknown_28 = 0;
        settings.size = sizeof(settings);
        settings.flags = 0x100;
        entry->file->slot10(&settings);
        entry->file->slot21(0, &length, 0);
        entry->file->slot5(length, 0);
    }
    if (result >= 0) {
        self->current = 0;
        self->stream = self->first->file;
        self->stream->slot1();
        unsigned long length;
        self->stream->slot21(&self->format, &length, 0);
        self->blockSize = (unsigned long)(self->format->bytesPerSecond * (unsigned __int64)self->latency / 1000);
        if (self->format->tag == 0x69) {
            self->blockSize = self->blockSize / self->format->blockAlign * self->format->blockAlign;
            Settings settings;
            memset(&settings, 0, sizeof(settings));
            settings.size = sizeof(settings);
            settings.flags = 8;
            self->stream->slot11(&settings);
            if (!settings.length) {
                settings.length = length;
                settings.flags = 8;
                self->stream->slot10(&settings);
            }
            self->stream->slot5(length, 0);
        } else
            self->blockSize = self->blockSize / 0x800 * 0x800;
        memset(&self->description, 0, sizeof(self->description));
        self->description.size = sizeof(self->description);
        self->description.flags = self->bufferFlags;
        self->description.bytes = self->blockSize * 2;
        self->description.format = self->format;
        if ((self->caps & 0x10000) && !(self->bufferFlags & 0x10)) {
            self->mixBins.count = 2;
            self->mixBins.bins = data_0022EBD4;
            self->description.mixBins = &self->mixBins;
        }
        result = self->sound->createBuffer(&self->description, &self->buffer);
        if (result >= 0) {
            result = self->buffer->rewind(0);
            if (result < 0 && self->buffer) {
                func_0019E50D((Stream *)self->buffer);
                self->buffer = 0;
            }
        }
        if (result < 0 && self->stream) {
            self->stream->slot2();
            self->stream = 0;
        }
    }
    if (result < 0) {
        for (Entry *entry = self->first; entry != self->last; entry++) {
            if (entry->file) {
                entry->file->slot2();
                entry->file = 0;
            }
        }
    }
    return result;
}
