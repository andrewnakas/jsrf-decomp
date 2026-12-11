/* fuzzy: 84.1 */
// Maps an object id to its flag word for func_000BAA30 (0x20000800 for the ids not listed). Retail passes `id` in
// eax (custom convention, see the conv column); here it is an ordinary parameter.
unsigned int func_000BA700(int id /* eax */)
{
    switch (id) {
    case 0x37:
    case 0x38:
    case 0x3b:
    case 0x3c:
    case 0x3d:
        return 0;
    case 0x5:
    case 0x43:
    case 0x44:
    case 0x6f:
        return 0xa0000800;
    case 0x0:
    case 0x2:
    case 0x4:
        return 0x90000800;
    case 0x3:
    case 0xb:
    case 0x10:
        return 0x10000000;
    case 0x1:
    case 0x8:
    case 0xa:
    case 0xc:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x1a:
    case 0x1b:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x35:
    case 0x36:
    case 0x39:
    case 0x3a:
    case 0x3e:
    case 0x3f:
    case 0x41:
    case 0x45:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7a:
    case 0x8a:
    case 0x8b:
        return 0x10000800;
    case 0x13:
    case 0x1c:
        return 0x18000800;
    case 0x5b:
        return 0x10000080;
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
        return 0x8000000;
    default:
        return 0x20000800;
    }
}

