/* ROM 0x00374E: one-time build of the five-entry string directory used by the
 * "TAITO"-checked text tables.  It saves every register, stamps "TAITO" /
 * "O   " at 0x400808, and copies each of the D7+1 table entries (source
 * pointers at 0x7BBC, destinations laid out from 0x400E90) after writing the
 * destination pointer into the directory at 0x400810.  The record length
 * comes from the first byte of each table entry via the 0x37B8 handler
 * table.  Byte-identical to dariusg 0x004088, relocated. */
#include "ea_auto.h"

int Ea_00374E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x00374E movem.l d0-d7/a0-a6,-(a7) */
    for (unsigned i = 7; i > 0;)
        push_long(m, r, r->a[--i]);
    for (unsigned i = 8; i > 0;)
        push_long(m, r, r->d[--i]);

    wr32(m, r->a[5] - 0x7EB4u, 0x00400810u);           /* 0x003752 */
    if (rd32(m, 0x400808u) != 0x54414954u ||           /* 0x00375A "TAIT" */
        rd32(m, 0x40080Cu) != 0x4F202020u) {           /* 0x003766 "O   " */
        wr32(m, 0x400808u, 0x54414954u);               /* 0x003774 */
        wr32(m, 0x40080Cu, 0x4F202020u);               /* 0x00377E */

        /* 0x003788: A0 = table, A1 = directory, A2 = string pool */
        {
            int count = (int16_t)rd16(m, 0x8334u) + 1; /* 0x00379A/0x0037A0 */
            uint32_t directory = 0x400810u;
            uint32_t destination = 0x400E90u;

            for (int i = 0; i < count; ++i) {
                uint32_t source;

                wr32(m, directory, destination);       /* 0x0037A4 */
                directory += 4u;
                source = rd32(m, 0x7BBCu + 4u * (unsigned)i);
                /* 0x0037AC: (D0 = type byte) via 0x37B8 -> handlers at
                 * 0x37C2/0x37CE/0x37DA/0x37E6/0x37FA */
                unsigned length;
                switch (rd8(m, source)) {
                case 0: length = 3; break;             /* moveq #2 + dbra */
                case 1: length = 4; break;             /* moveq #3 + dbra */
                case 2: length = 8; break;             /* moveq #7 + dbra */
                case 3: length = 2u + rd8(m, source + 1u); break;
                case 4: length = 2; break;             /* moveq #1 + dbra */
                default: return -1;                    /* outside the table */
                }
                while (length-- != 0u) {               /* 0x0037C4 dbra loop */
                    wr8(m, destination, rd8(m, source));
                    destination++;
                    source++;
                }
            }
        }
    }

    /* 0x003806 movem.l (a7)+,d0-d7/a0-a6 ; 0x00380A rts */
    for (unsigned i = 0; i < 8; ++i, r->a[7] += 4u)
        r->d[i] = rd32(m, r->a[7]);
    for (unsigned i = 0; i < 7; ++i, r->a[7] += 4u)
        r->a[i] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}
