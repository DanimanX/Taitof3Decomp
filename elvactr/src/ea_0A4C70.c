/* ROM 0x0A4C70: blank two 0x80-byte strips of the text plane by copying eight
 * space characters from the ROM string at 0x0A4D58 through the byte-pair
 * writer Ea_0069F4 - first to 0x61C820 with the fill byte 8, then to 0x61C8A0
 * the same way. D0/D1 are saved across both calls. */
#include "ea_auto.h"

/* push the (string, destination, count) triple the way the ROM does: the word
 * count first, then the destination, then the source on top. */
static void pair_copy(const f3mem_t *m, f3regs_t *r, uint32_t dst, uint32_t ret)
{
    const uint32_t p = r->a[7] - 10u;

    r->a[7] = p;
    wr16(m, p + 8u, 0x0008u);                        /* 0x0A4C74 move.w #$8,-(a7) */
    wr32(m, p + 4u, dst);                            /* 0x0A4C78 pea.l dst */
    wr32(m, p + 0u, 0x000A4D58u);                    /* 0x0A4C7E pea.l $a4d58(pc) */
    push_long(m, r, ret);
    (void)Ea_0069F4(m, r);
    /* the callee's unlk/rts leave SP at the first argument; lea.l $a(a7),a7 */
    r->a[7] = p + 10u;
}

int Ea_0A4C70(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t d0 = r->d[0], d1 = r->d[1];

    /* 0x0A4C70 movem.l d0-d1,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, d0);
    wr32(m, sp - 4u, d1);

    pair_copy(m, r, 0x0061C820u, 0x0A4C8Au);         /* 0x0A4C74..0x0A4C84 */
    pair_copy(m, r, 0x0061C8A0u, 0x0A4C9Eu);         /* 0x0A4C8E..0x0A4C9E */

    /* 0x0A4CA8 movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, sp - 8u);
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                               /* 0x0A4CAC rts */
    return 0;
}
