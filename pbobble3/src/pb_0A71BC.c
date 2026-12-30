/* ROM 0x0A71BC: select and play/queue stage BGM track in 0x41F7F0/0x41F7F2 and advance round counters. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance 32-bit LCG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped value in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;              /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

int Pb_0A71BC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    int rc;

    if (rd8(m, 0x0041F85Eu) == 3u &&                /* 0x0A71BC..0x0A71D4 */
        (rd8(m, 0x0041F850u) != 0u || rd8(m, 0x0041F851u) != 0u)) {
        d0w = rd16(m, 0x0041F7F0u);                 /* 0x0A7242 move.w $41f7f0.l, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, 0x0041F7F4u, d0w);                  /* 0x0A7248 move.w d0, $41f7f4.l */
        wr16(m, 0x0041F7F2u, d0w);                  /* 0x0A724E move.w d0, $41f7f2.l */
        push_word(m, r, d0w);                       /* 0x0A7254 move.w d0, -(a7) */
        push_long(m, r, 0x000A725Cu);               /* 0x0A7256 jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 2u;                              /* 0x0A725C lea.l $2(a7), a7 */
        r->a[7] += 4u;                              /* 0x0A7260 rts */
        return 0;
    }

    if (rd16(m, 0x0041F76Cu) == 3u &&               /* 0x0A71D6..0x0A71E8 */
        rd16(m, 0x0041F776u) >= 8u) {
        d0w = 0x00C0u;                              /* 0x0A71EA move.w #$c0, d0 */
    } else if (rd16(m, 0x0041F76Cu) == 2u) {        /* 0x0A71F0..0x0A71F8 */
        d0w = 0x00BFu;                              /* 0x0A71FA move.w #$bf, d0 */
    } else {
        uint16_t idx;

        push_long(m, r, 0x000A7206u);               /* 0x0A7200 jsr $f1e.l */
        sub_000F1E(m, r);
        idx = (uint16_t)(r->d[0] & 3u);             /* 0x0A7206 andi.w #$3, d0 */
        d0w = rd16(m, 0x000A7262u + (uint32_t)idx * 2u); /* 0x0A720A move.w $a7262(pc, d0.w*2), d0 */
    }

    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, 0x0041F7F0u, d0w);                      /* 0x0A7212 move.w d0, $41f7f0.l */
    wr16(m, 0x0041F7F2u, d0w);                      /* 0x0A7218 move.w d0, $41f7f2.l */
    wr16(m, 0x0041F806u, (uint16_t)(rd16(m, 0x0041F806u) + 1u)); /* 0x0A721E addi.w #$1, $41f806.l */
    {
        uint16_t c = (uint16_t)(rd16(m, 0x0041F77Cu) + 1u); /* 0x0A7226 addi.w #$1, $41f77c.l */
        if (c >= 6u) {                              /* 0x0A722E..0x0A7236 cmpi.w #$6, $41f77c.l ; bcs.b $a723e */
            c = 0u;                                 /* 0x0A7238 clr.w $41f77c.l */
        }
        wr16(m, 0x0041F77Cu, c);
    }

    r->a[7] += 4u;                                  /* 0x0A723E..0x0A7260 bra.w $a7260 ; rts */
    return 0;
}
