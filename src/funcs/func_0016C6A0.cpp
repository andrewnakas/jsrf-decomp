/* const: 0x10000 */
/* const: 0x20000 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
extern "C" void *__cdecl memcpy(void *destination, const void *source, unsigned int size);

struct Guid;
struct Unknown;
struct SoundBuffer;
struct Sound;
struct Stream;

struct Format {
    unsigned short tag;
    unsigned short channels;
    unsigned long rate;
    unsigned long bytesPerSecond;
    unsigned short blockAlign;
    unsigned short bits;
};

struct Settings_0016C6A0 {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08[3];
    unsigned long value_14;
    unsigned long value_18;
    unsigned long unknown_1c;
    unsigned __int64 unknown_20;
    unsigned __int64 unknown_28;
};

struct Block18_0016C6A0 {
    unsigned long size;
    unsigned long unknown_04[5];
};

struct Interface_001E3CF0 {
    virtual long __stdcall slot0(const Guid &id, void **object);
    virtual unsigned long __stdcall slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *buffer, unsigned long size, unsigned long *read, unsigned long flags);
    virtual long __stdcall slot5(unsigned long position, unsigned long origin);
    virtual void slot6();
    virtual long __stdcall slot7(unsigned __int64 *length);
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall slot10(const Settings_0016C6A0 *settings);
    virtual long __stdcall slot11(Settings_0016C6A0 *settings);
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual long __stdcall slot21(Format **format, unsigned long *headerSize, unsigned long *dataSize);
};

struct Child_0016C6A0 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(Block18_0016C6A0 *info);
};

void *__stdcall func_0014A838();
void *__stdcall func_001497DC(void *heap, unsigned long flags, unsigned long size);
long __stdcall func_00172FA0(void *argument1, void *argument2, void *argument3, void *argument4, void *argument5,
                             Interface_001E3CF0 **object, Unknown *outer);
unsigned long __stdcall func_0019E4F7(SoundBuffer *buffer);
long __stdcall func_0019E4F2(SoundBuffer *buffer, void *ptr1, unsigned long bytes1, void *ptr2, unsigned long bytes2);
unsigned long __stdcall func_0019E50D(Stream *stream);
long __stdcall func_0019F1B8(SoundBuffer *buffer, unsigned long start, unsigned long length);
long __stdcall func_0019F214(SoundBuffer *buffer, unsigned long position);
long __stdcall func_0019F230(SoundBuffer *buffer, unsigned long offset, unsigned long bytes, void **ptr1,
                             unsigned long *bytes1, void **ptr2, unsigned long *bytes2, unsigned long flags);
long __stdcall func_001A097E(SoundBuffer *buffer, void *data, unsigned long size);
long __stdcall func_001A0BE2(Sound *sound, const void *description, SoundBuffer **buffer, Unknown *outer);

struct SoundBuffer {
    long unlock(void *ptr1, unsigned long bytes1, void *ptr2, unsigned long bytes2)
    {
        return func_0019E4F2(this, ptr1, bytes1, ptr2, bytes2);
    }
    long setLoopRegion(unsigned long start, unsigned long length)
    {
        return func_0019F1B8(this, start, length);
    }
    long rewind(unsigned long position)
    {
        return func_0019F214(this, position);
    }
    long lock(unsigned long offset, unsigned long bytes, void **ptr1, unsigned long *bytes1, void **ptr2,
              unsigned long *bytes2, unsigned long flags)
    {
        return func_0019F230(this, offset, bytes, ptr1, bytes1, ptr2, bytes2, flags);
    }
    long setData(void *data, unsigned long size)
    {
        return func_001A097E(this, data, size);
    }
};

struct Sound {
    __forceinline long createBuffer(const void *description, SoundBuffer **buffer)
    {
        return func_001A0BE2(this, description, buffer, 0);
    }
};

extern unsigned long data_0022EBC4[];

struct Entry_0016C6A0 {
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
    unsigned long start;
    unsigned long end;
    unsigned long loopStart;
    unsigned long loopEnd;
    Format *format;
};

struct BufferDescription {
    unsigned long size;
    unsigned long flags;
    unsigned long bytes;
    Format *format;
    void *mixBins;
    unsigned long reserved;
};

struct MixBins {
    unsigned long count;
    unsigned long *bins;
};

struct Object_001E3B90 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual long __stdcall slot16(Format *format);
    virtual long __stdcall slot17(Format **format);
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual long __stdcall slot27(Block18_0016C6A0 *info);

    char unknown_04[8];
    Sound *sound;
    SoundBuffer *buffer;
    char unknown_14[8];
    BufferDescription description;
    char unknown_34[0x238];
    unsigned long loopStart;
    unsigned long loopEnd;
    unsigned long unknown_274;
    unsigned long playStart;
    unsigned long playEnd;
    char unknown_280[0x10];
    unsigned long descFlags;
    unsigned long unknown_294;
    union {
        unsigned long descBufferFlags;
        SoundBuffer *descBuffer;
    };
    Object_001E3B90 *held;
    unsigned long descStart;
    unsigned long descEnd;
    char unknown_2a8[0x210];
    Format *descFormat;
    char unknown_4bc[0x2c];
    Entry_0016C6A0 *entryFirst;
    Entry_0016C6A0 *entryLast;
    Entry_0016C6A0 *entryEnd;
    unsigned long currentEntry;
    char unknown_4f8[0xc];
    MixBins mixBins;
    char unknown_50c[0x454];
    Child_0016C6A0 *child;
    void *dataPtr;
    unsigned long dataSize;
    unsigned long caps;
};

// Creates and populates the sound buffer for Object_001E3B90: handles external buffer reuse,
// cloning/sharing from a held Object_001E3B90, loading and concatenating RIFF/memory entries,
// primary-flag configuration, or empty buffer allocation.
long __stdcall func_0016C6A0(Object_001E3B90 *self)
{
    long result;
    if (self->descFlags & 0x2000) {
        func_0019E4F7(self->descBuffer);
        self->buffer = self->descBuffer;
        result = 0;
    } else if (self->descFlags & 0x8000) {
        Format *format;
        result = self->held->slot17(&format);
        if (result >= 0) {
            if (self->descFlags & 0x40000000) {
                self->dataPtr = self->held->dataPtr;
                self->dataSize = self->held->dataSize;
                memset(&self->description, 0, sizeof(self->description));
                self->description.size = sizeof(self->description);
                self->description.bytes = 0;
                self->description.format = format;
                if (self->descFlags & 2)
                    self->description.flags = self->descBufferFlags;
                if ((self->caps & 0x10000) && !(self->description.flags & 0x10)) {
                    self->mixBins.count = 2;
                    self->mixBins.bins = data_0022EBC4;
                    self->description.mixBins = &self->mixBins;
                }
                result = self->sound->createBuffer(&self->description, &self->buffer);
                if (result >= 0) {
                    self->slot16(format);
                    result = self->buffer->setData(self->dataPtr, self->dataSize);
                    if (result >= 0) {
                        if (self->descFlags & 0x10000)
                            self->playStart = self->descStart;
                        else
                            self->playStart = 0;
                        if (self->descFlags & 0x20000)
                            self->playEnd = self->descEnd;
                        else
                            self->playEnd = self->dataSize;
                        self->loopStart = self->playStart;
                        self->loopEnd = self->playEnd;
                        Block18_0016C6A0 info;
                        memset(&info, 0, sizeof(info));
                        info.size = sizeof(info);
                        self->held->slot27(&info);
                        self->child->slot6(&info);
                        result = self->buffer->rewind(self->playStart);
                    }
                    if (result < 0 && self->buffer) {
                        func_0019E50D((Stream *)self->buffer);
                        self->buffer = 0;
                    }
                }
            } else {
                SoundBuffer *srcBuffer = self->held->buffer;
                void *srcPtr;
                unsigned long srcBytes;
                result = srcBuffer->lock(0, 0, &srcPtr, &srcBytes, 0, 0, 2);
                if (result >= 0) {
                    memset(&self->description, 0, sizeof(self->description));
                    self->description.size = sizeof(self->description);
                    self->description.bytes = srcBytes;
                    self->description.format = format;
                    if (self->descFlags & 2)
                        self->description.flags = self->descBufferFlags;
                    if ((self->caps & 0x10000) && !(self->description.flags & 0x10)) {
                        self->mixBins.count = 2;
                        self->mixBins.bins = data_0022EBC4;
                        self->description.mixBins = &self->mixBins;
                    }
                    result = self->sound->createBuffer(&self->description, &self->buffer);
                    if (result >= 0) {
                        self->slot16(format);
                        void *dstPtr;
                        unsigned long dstBytes;
                        result = self->buffer->lock(0, 0, &dstPtr, &dstBytes, 0, 0, 2);
                        if (result >= 0) {
                            unsigned long copyBytes = (srcBytes < dstBytes) ? srcBytes : dstBytes;
                            memcpy(dstPtr, srcPtr, copyBytes);
                            result = self->buffer->unlock(dstPtr, dstBytes, 0, 0);
                            if (result >= 0) {
                                if (self->descFlags & 0x10000)
                                    self->playStart = self->descStart;
                                else
                                    self->playStart = 0;
                                if (self->descFlags & 0x20000)
                                    self->playEnd = self->descEnd;
                                else
                                    self->playEnd = srcBytes;
                                self->loopStart = self->playStart;
                                self->loopEnd = self->playEnd;
                                Block18_0016C6A0 info;
                                memset(&info, 0, sizeof(info));
                                info.size = sizeof(info);
                                self->held->slot27(&info);
                                self->child->slot6(&info);
                                result = self->buffer->rewind(self->playStart);
                            }
                        }
                        if (result < 0 && self->buffer) {
                            func_0019E50D((Stream *)self->buffer);
                            self->buffer = 0;
                        }
                    }
                    result = srcBuffer->unlock(srcPtr, srcBytes, 0, 0);
                }
            }
        }
    } else if (self->descFlags & 0x7ec) {
        unsigned long totalSize = 0;
        for (Entry_0016C6A0 *entry = self->entryFirst; entry != self->entryLast; entry++) {
            if (entry->flags & 0xc)
                result = func_00172FA0(0, &entry->source, entry->path, 0, (void *)4, &entry->file, 0);
            else if (entry->flags & 0x1e0)
                result = func_00172FA0(entry->source, (void *)entry->size, (void *)entry->offset,
                                       (void *)entry->channels, (void *)1, &entry->file, 0);
            else
                result = func_00172FA0(0, 0, entry->source, (void *)entry->size, (void *)2, &entry->file, 0);
            if (result < 0)
                break;
            Format *fmt;
            unsigned long headerSize;
            unsigned long dataSize;
            result = entry->file->slot21(&fmt, &headerSize, &dataSize);
            if (result < 0)
                break;
            entry->format = fmt;
            entry->start = totalSize;
            entry->end = totalSize + dataSize;
            entry->loopStart = totalSize;
            entry->loopEnd = totalSize + dataSize;
            unsigned __int64 fileLength;
            result = entry->file->slot7(&fileLength);
            if (result < 0)
                break;
            Settings_0016C6A0 settings;
            memset(&settings, 0, sizeof(settings));
            settings.size = sizeof(settings);
            settings.flags = 0x18;
            if (entry->file->slot11(&settings) >= 0) {
                if (settings.value_14 || settings.value_18 != (unsigned long)fileLength) {
                    entry->loopStart = settings.value_14 - headerSize;
                    if (settings.value_18 != (unsigned long)fileLength)
                        entry->loopEnd = settings.value_18 - headerSize;
                }
            }
            result = entry->file->slot5(headerSize, 0);
            if (result < 0)
                break;
            unsigned long pad = (entry->format->bytesPerSecond / (entry->format->blockAlign * 30)) * entry->format->blockAlign;
            totalSize += dataSize + pad;
        }
        if (result >= 0) {
            Entry_0016C6A0 *first = self->entryFirst;
            self->currentEntry = 0;
            unsigned long pad = (first->format->bytesPerSecond / (first->format->blockAlign * 30)) * first->format->blockAlign;
            void *data = func_001497DC(func_0014A838(), 0, totalSize);
            self->dataPtr = data;
            self->dataSize = totalSize;
            char *dst = (char *)data;
            for (Entry_0016C6A0 *entry = self->entryFirst; entry != self->entryLast; entry++) {
                unsigned long bytesRead;
                entry->file->slot4(dst, (entry->end - entry->start) + pad, &bytesRead, 0x12);
                dst += bytesRead;
            }
            memset(&self->description, 0, sizeof(self->description));
            self->description.size = sizeof(self->description);
            self->description.bytes = 0;
            self->description.format = first->format;
            if (self->descFlags & 2)
                self->description.flags = self->descBufferFlags;
            if ((self->caps & 0x10000) && !(self->description.flags & 0x10)) {
                self->mixBins.count = 2;
                self->mixBins.bins = data_0022EBC4;
                self->description.mixBins = &self->mixBins;
            }
            result = self->sound->createBuffer(&self->description, &self->buffer);
            if (result >= 0) {
                result = self->slot16(self->description.format);
                if (result >= 0) {
                    result = self->buffer->setData(self->dataPtr, self->dataSize);
                    if (result >= 0) {
                        self->playStart = first->start;
                        self->playEnd = first->end;
                        self->loopStart = first->loopStart;
                        self->loopEnd = first->loopEnd;
                        self->buffer->setLoopRegion(self->loopStart, self->loopEnd - self->loopStart);
                        result = self->buffer->rewind(self->playStart);
                    }
                }
                if (result < 0 && self->buffer) {
                    func_0019E50D((Stream *)self->buffer);
                    self->buffer = 0;
                }
            }
        }
        for (Entry_0016C6A0 *entry = self->entryFirst; entry != self->entryLast; entry++) {
            if (entry->file) {
                entry->file->slot2();
                entry->file = 0;
            }
        }
    } else if ((self->descFlags & 2) && (self->descBufferFlags & 1)) {
        self->description.flags = self->descBufferFlags;
        result = 0;
        if (self->descFlags & 0x800)
            result = self->slot16(self->descFormat);
    } else if (self->descFlags & 0xc02) {
        memset(&self->description, 0, sizeof(self->description));
        self->description.size = sizeof(self->description);
        if (self->descFlags & 2)
            self->description.flags = self->descBufferFlags;
        if (self->descFlags & 0x400)
            self->description.bytes = self->descStart;
        if (self->descFlags & 0x800)
            self->description.format = self->descFormat;
        if ((self->caps & 0x10000) && !(self->description.flags & 0x10)) {
            self->mixBins.count = 2;
            self->mixBins.bins = data_0022EBC4;
            self->description.mixBins = &self->mixBins;
        }
        result = self->sound->createBuffer(&self->description, &self->buffer);
        if (result >= 0) {
            result = self->slot16(self->description.format);
            if (result >= 0) {
                self->playStart = 0;
                self->loopStart = 0;
                self->playEnd = self->description.bytes;
                self->loopEnd = self->description.bytes;
            } else if (self->buffer) {
                func_0019E50D((Stream *)self->buffer);
                self->buffer = 0;
            }
        }
    } else {
        result = 0x80070057;
    }
    return result;
}
