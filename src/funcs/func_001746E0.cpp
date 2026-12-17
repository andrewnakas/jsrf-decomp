struct Stream {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual long __stdcall slot5(long offset, int origin);
};
struct Object_001E3DE4 {
    virtual long __stdcall func_001746E0(void *argument1, void *argument2);
    long __stdcall func_00173BB0(Stream *stream, void *header);
    long __stdcall func_00174550(Stream *stream, unsigned long count);
    char unknown_04[8];
    Stream *stream;
    void *source;
    long position;
    unsigned long header[5];
};

// Moves the stream on by `offset` from where it is.
static inline long Skip(Stream *stream, long offset)
{
    return stream->slot5(offset, 1);
}

// Opens the RIFF reader on a stream and consumes the header and its initial content.
long __stdcall Object_001E3DE4::func_001746E0(void *argument1, void *argument2)
{
    if (stream)
        return 0x800401f1;
    Stream *input = (Stream *)argument1;
    long result;
    if (input) {
        result = func_00173BB0(input, header);
        if (result >= 0) {
            if (header[2]) {
                result = func_00174550(input, header[1] - 4);
            } else {
                result = Skip(input, header[1] + (header[1] & 1));
            }
            if (result >= 0) {
                stream = input;
                source = argument2;
            }
        }
    } else
        result = 0x80070057;
    return result;
}
