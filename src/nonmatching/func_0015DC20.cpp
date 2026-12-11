/* fuzzy: 52.8 */
long __fastcall func_0015DC20(unsigned long format)
{
    switch (format & 0xe) {
    case 2:
    case 6:
        break;
    case 8:
        if (!(format & 0x1000))
            return 0x80004001;
        break;
    default:
        return 0x80004001;
    }
    switch (format & 0xf00) {
    case 0x400:
    case 0x300:
    case 0x200:
    case 0x100:
    case 0:
        return 0;
    }
    return 0x80004001;
}
