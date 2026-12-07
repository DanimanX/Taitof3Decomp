/* ROM 0x006138: copy 5 records of 12 bytes from 0x400210+base to 0x400270+base */
#include "ea_auto.h"

int Ea_006138(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[2]);                          /* 0x006138 */
    /* 0x00613A-0x006162: each record is copied by three postincrement moves. */
    for (uint32_t i = 0; i < 5u; ++i) {
        r->d[1] = i * 12u;                             /* 0x00613C-0x006142 */
        r->a[0] = 0x400270u + r->d[1];                 /* 0x006144-0x006146 */
        r->a[1] = 0x400210u + r->d[1];                 /* 0x00614C-0x006154 */
        for (unsigned word = 0; word < 3u; ++word) {   /* 0x006156-0x00615A */
            wr32(m, r->a[0], rd32(m, r->a[1]));
            r->a[0] += 4u;
            r->a[1] += 4u;
        }
    }
    r->d[0] = 0;                                       /* 0x006162: final record count minus five. */
    r->d[2] = rd32(m, r->a[7]);                        /* 0x006164 */
    r->a[7] += 8u;                                     /* 0x006164: restore D2, then RTS. */
    return 0;
}
