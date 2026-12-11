/* fuzzy: 85.6 */
// Maps an object id to its flag word for func_000BAA30 (0x20000800 for the ids not listed). Retail passes `id` in
// eax (custom convention, see the conv column); here it is an ordinary parameter.
unsigned int func_000BA620(int id /* eax */)
{
    switch (id) {
    case 0x30:
        return 0;
    case 0x33:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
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
        return 0x8000000;
    case 0x3a:
    case 0x3c:
    case 0x3d:
    case 0x65:
        return 0x10000800;
    case 0x0:
    case 0xc:
    case 0xd:
    case 0x31:
    case 0x4c:
    case 0x64:
    case 0x72:
        return 0xa0000800;
    case 0x68:
        return 0x86000800;
    case 0xe:
    case 0xf:
    case 0x4e:
    case 0x66:
        return 0x90000800;
    case 0x77:
    case 0x78:
        return 0x90000000;
    default:
        return 0x20000800;
    }
}

