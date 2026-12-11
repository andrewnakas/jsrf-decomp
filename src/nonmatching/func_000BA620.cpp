/* fuzzy: 86.5 */
// Maps an object id to its flag word for func_000BAA30 (0x20000800 for the ids not listed). Retail passes `id` in
// eax (custom convention, see the conv column); here it is an ordinary parameter.
unsigned int func_000BA620(int id /* eax */)
{
    switch (id) {
    case 0x36:
        return 0;
    case 0x39:
    case 0x4b:
    case 0x4c:
    case 0x4d:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5a:
    case 0x5b:
    case 0x5c:
    case 0x5d:
    case 0x5e:
    case 0x5f:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x64:
    case 0x65:
    case 0x66:
        return 0x8000000;
    case 0x40:
    case 0x42:
    case 0x43:
    case 0x6b:
        return 0x10000800;
    case 0x6:
    case 0x12:
    case 0x13:
    case 0x37:
    case 0x52:
    case 0x6a:
    case 0x78:
        return 0xa0000800;
    case 0x6e:
        return 0x86000800;
    case 0x14:
    case 0x15:
    case 0x54:
    case 0x6c:
        return 0x90000800;
    case 0x7d:
    case 0x7e:
        return 0x90000000;
    default:
        return 0x20000800;
    }
}

