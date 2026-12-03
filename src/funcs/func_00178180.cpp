struct Inner {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual long __stdcall slot4(void *, unsigned long, unsigned long *, unsigned long);
};
struct Signal {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual long __stdcall slot6(unsigned long);
    virtual long __stdcall slot7(unsigned long);
};
struct Object_001E4020 {
    virtual void slot0();
    char unknown_04[8];
    Inner *first, *second;
    unsigned long unknown_14;
    Signal *completed, *active;
    unsigned long unknown_20;
    char *buffer;
    unsigned long size;
    unsigned long *transferred;
    unsigned long flags, position, blockSize;
};
// Reads one chunk, recording the final count and signalling completion when finished.
long __stdcall func_00178180(Object_001E4020 *self)
{
    long result;
    if (self->blockSize) {
        unsigned long count = self->blockSize;
        unsigned long remaining = self->size - self->position;
        count = remaining < count ? remaining : count;
        unsigned long read = 0;
        if (self->first)
            result = self->first->slot4(self->buffer + self->position, count, &read, self->flags & ~32);
        else if (self->second)
            result = self->second->slot4(self->buffer + self->position, count, &read, self->flags & ~32);
        else result = 0x80004005;
        if (result >= 0) {
            self->position += read;
            if (read && self->position < self->size) return result;
        }
        if (self->transferred) *self->transferred = self->position;
    } else {
        if (self->first)
            result = self->first->slot4(self->buffer, self->size, self->transferred, self->flags & ~32);
        else if (self->second)
            result = self->second->slot4(self->buffer, self->size, self->transferred, self->flags & ~32);
        else result = 0x80004005;
    }
    if (self->active) self->active->slot7(0);
    if (self->completed) self->completed->slot6(0);
    return result;
}
