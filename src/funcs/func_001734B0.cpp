/* sym: ??0Object_001E3D30@@QAE@PAUUnknown@@@Z = 0x00173440 */
extern "C" void *__cdecl memset(void *destination, int value, unsigned int size);
void *operator new(unsigned int size);
void operator delete(void *memory);

void *__stdcall func_0014A838();
void *__stdcall func_001497DC(void *heap, unsigned long flags, unsigned long size);
int __stdcall func_0014A821(void *heap, unsigned long flags, void *memory);

struct Unknown;

struct Format_001734B0 {
    unsigned short tag;
    unsigned short channels;
    unsigned long rate;
    unsigned long bytesPerSecond;
    unsigned short blockAlign;
    unsigned short bits;
};

struct ChunkInfo_001734B0 {
    unsigned long id;
    unsigned long size;
    unsigned long formType;
    unsigned long dataOffset;
    unsigned long unknown_10;
};

struct SmplChunk_001734B0 {
    unsigned long unknown_00[11];
    unsigned long loopStart;
    unsigned long loopEnd;
    unsigned long unknown_34[2];
};

struct Settings_001734B0 {
    unsigned long size;
    unsigned long flags;
    unsigned long unknown_08[3];
    unsigned long loopStart;
    unsigned long loopEnd;
    unsigned long unknown_1c;
    unsigned char fillByte;
    unsigned char pad_21[3];
    unsigned long chunkSize;
    unsigned long unknown_28[2];
};

struct Region_001734B0 {
    unsigned long startLow;
    unsigned long startHigh;
    unsigned long endLow;
    unsigned long endHigh;
    unsigned char fillByte;
    unsigned char pad_11[3];
};

// The loop settings and the regions share one place in the frame (0x38 at 0x173759 and at 0x1737BD).
union Request_001734B0 {
    Settings_001734B0 settings;
    Region_001734B0 region;
};


struct Chunk_001734B0 {
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(unsigned long id, unsigned long flags, Chunk_001734B0 **out);
    virtual long __stdcall slot6(ChunkInfo_001734B0 *info);
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall slot10(void *buffer, unsigned long size, unsigned long flags, unsigned long *read);
};

struct Object_001E3D30 {
    Object_001E3D30(Unknown *outer);
    virtual void slot0();
    virtual void slot1();
    virtual unsigned long __stdcall slot2();
    virtual long __stdcall slot3(void *a1, void *a2, void *a3, void *a4, void *a5);
    virtual void slot4();
    virtual long __stdcall slot5(unsigned long pos, unsigned long origin);
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual long __stdcall slot10(Settings_001734B0 *settings);
    virtual void slot11();
    virtual long __stdcall slot12(Region_001734B0 *region);
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual long __stdcall slot19(unsigned long id, unsigned long flags, Chunk_001734B0 **out);

    char unknown_04[0x114];
};

struct Object_001E3D88 {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual long __stdcall func_001734B0(void *a1, void *a2, void *a3, void *a4, void *a5);

    char unknown_04[8];
    Object_001E3D30 *inner;
    Format_001734B0 *format;
    unsigned long dataSize;
    unsigned long dataOffset;
    unsigned char fillByte;
};

// Slot 3 of Object_001E3D88: allocates and initializes an inner Object_001E3D30 RIFF reader,
// parses the RIFF/WAVE 'fmt ', 'data', and optional 'smpl' chunks, configures loop points,
// silence-padded header/trailer regions, and stream settings.
long __stdcall Object_001E3D88::func_001734B0(void *a1, void *a2, void *a3, void *a4, void *a5)
{
    if (inner)
        return 0x800401f1;
    inner = new Object_001E3D30(0);
    if (!inner)
        return 0x8007000e;

    long result = inner->slot3(a1, a2, a3, a4, a5);
    if (result >= 0) {
        Chunk_001734B0 *riff;
        result = inner->slot19(0x46464952, 0, &riff);
        if (result >= 0) {
            ChunkInfo_001734B0 info;
            result = riff->slot6(&info);
            if (result >= 0) {
                if (info.formType == 0x45564157) {
                    Chunk_001734B0 *fmtChunk;
                    result = riff->slot5(0x20746d66, 0, &fmtChunk);
                    if (result >= 0) {
                        result = fmtChunk->slot6(&info);
                        if (result >= 0) {
                            unsigned long allocSize = info.size > 0x12 ? info.size : 0x12;
                            Format_001734B0 *fmt = (Format_001734B0 *)func_001497DC(func_0014A838(), 0, allocSize);
                            if (!fmt) {
                                result = 0x8007000e;
                            } else {
                                memset(fmt, 0, info.size > 0x12 ? info.size : 0x12);
                                result = fmtChunk->slot10(fmt, info.size, 0, 0);
                                if (result >= 0) {
                                    Chunk_001734B0 *dataChunk;
                                    result = riff->slot5(0x61746164, 0, &dataChunk);
                                    if (result >= 0) {
                                        result = dataChunk->slot6(&info);
                                        if (result >= 0) {
                                            dataOffset = info.dataOffset;
                                            format = fmt;
                                            dataSize = info.size;
                                            fillByte = fmt->tag != 1 ? 8 : (fmt->bits == 8 ? 0x80 : 0);

                                            Request_001734B0 request;
                                            Chunk_001734B0 *smplChunk;
                                            if (riff->slot5(0x6c706d73, 1, &smplChunk) >= 0) {
                                                if (smplChunk->slot6(&info) >= 0 && info.size == 0x3c) {
                                                    SmplChunk_001734B0 smpl;
                                                    if (smplChunk->slot10(&smpl, 0x3c, 0, 0) >= 0) {
                                                        unsigned long bitsPerFrame = format->bits * format->channels;
                                                        unsigned long blockAlign = format->blockAlign;
                                                        unsigned long loopStartBytes =
                                                            (((smpl.loopStart * bitsPerFrame) >> 3) / blockAlign) * blockAlign;
                                                        unsigned long loopEndBytes =
                                                            (((smpl.loopEnd * bitsPerFrame) >> 3) / blockAlign) * blockAlign;
                                                        // FAKEMATCH: an empty loop that runs once. It leaves no code, but it ends the block, so both positions
                                                        // are computed before the settings are cleared, as in retail (the divisions at 0x173735 and 0x17374B, then
                                                        // the `rep stosd` at 0x17375D); without it VC7 clears first and keeps the format in a register.
                                                        for (int pass = 0; pass < 1; pass++)
                                                            ;
                                                        memset(&request.settings, 0, sizeof(request.settings));
                                                        request.settings.size = sizeof(request.settings);
                                                        request.settings.flags = 0x18;
                                                        request.settings.loopStart = dataOffset + loopStartBytes;
                                                        request.settings.loopEnd = dataOffset + loopEndBytes;
                                                        inner->slot10(&request.settings);
                                                    }
                                                }
                                                if (smplChunk) {
                                                    smplChunk->slot2();
                                                    smplChunk = 0;
                                                }
                                            }

                                            inner->slot5(0, 0);
                                            // Two regions of fillByte for the inner reader (slot 12): the
                                            // header up to the data, and from the end of the data on (end 0).
                                            request.region.startLow = 0;
                                            request.region.startHigh = 0;
                                            request.region.endLow = dataOffset;
                                            request.region.endHigh = 0;
                                            request.region.fillByte = fillByte;
                                            inner->slot12(&request.region);
                                            request.region.startLow = dataOffset + dataSize;
                                            request.region.startHigh = 0;
                                            request.region.endLow = 0;
                                            request.region.endHigh = 0;
                                            request.region.fillByte = fillByte;
                                            inner->slot12(&request.region);

                                            Settings_001734B0 settings2;
                                            memset(&settings2, 0, sizeof(settings2));
                                            settings2.size = sizeof(settings2);
                                            settings2.flags = 0xa0;
                                            settings2.fillByte = fillByte;
                                            settings2.chunkSize = 0x800;
                                            inner->slot10(&settings2);
                                        }
                                        if (dataChunk) {
                                            dataChunk->slot2();
                                            dataChunk = 0;
                                        }
                                    }
                                }
                                if (result < 0) {
                                    func_0014A821(func_0014A838(), 0, fmt);
                                    format = 0;
                                }
                            }
                        }
                        if (fmtChunk) {
                            fmtChunk->slot2();
                            fmtChunk = 0;
                        }
                    }
                } else {
                    result = 0x80004005;
                }
            }
            if (riff) {
                riff->slot2();
                riff = 0;
            }
        }
    }
    if (result < 0 && inner) {
        inner->slot2();
        inner = 0;
    }
    return result;
}
