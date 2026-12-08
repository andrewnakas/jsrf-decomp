extern "C" void *__cdecl memset(void *, int, unsigned int);
struct Stream {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *, unsigned long, unsigned long *, unsigned long);
    virtual void slot5();
    virtual long __stdcall slot6(unsigned __int64 *);
    virtual long __stdcall slot7(unsigned __int64 *);
};
// A RIFF chunk header as read here: the four-character id, the size, the form type ('RIFF' and 'LIST' only), the
// stream position of the data, and flags.
struct Chunk {
    unsigned long id, size, type, position, flags;
};
struct Object_001E3DE4 {
    long __stdcall func_00173BB0(Stream *, void *);
};
// Reads a RIFF chunk header at the stream's current position (the form type too for 'RIFF' and 'LIST' chunks) and
// checks it: 0x8007000B (bad format) when the chunk runs past the end of the stream, has no size or an identifier
// with a zero character, or when the read hits the end of the stream (S_FALSE).
long __stdcall Object_001E3DE4::func_00173BB0(Stream *stream, void *header)
{
    long result;
    Chunk *chunk = (Chunk *)header;
    unsigned __int64 position, total;
    memset(chunk, 0, sizeof(*chunk));
    result = stream->slot4(chunk, 8, 0, 0);
    if (result == 0) {
        result = stream->slot6(&position);
        if (result >= 0) {
            result = stream->slot7(&total);
            if (result >= 0) {
                chunk->position = (unsigned long)position;
                if (chunk->id == 0x46464952 || chunk->id == 0x5453494c)
                    result = stream->slot4(&chunk->type, 4, 0, 0);
                if (result >= 0) {
                    const char *id = chunk->id ? (const char *)&chunk->id : 0;
                    const char *type = chunk->type ? (const char *)&chunk->type : 0;
                    if (position + chunk->size > total || !id ||
                        ((chunk->id == 0x46464952 || chunk->id == 0x5453494c) && !type) ||
                        !chunk->size || !id[0] || !id[1] || !id[2] || !id[3] ||
                        (type && (!type[0] || !type[1] || !type[2] || !type[3])))
                        result = 0x8007000b;
                }
            }
        }
    } else if (result == 1)
        result = 0x8007000b;
    return result;
}