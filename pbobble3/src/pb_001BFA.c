/* ROM 0x001BFA: exception crash screen dumper — prints SR, PC, and D0-D7/A0-A7 to text VRAM 0x61C000 via Pb_005688 and Pb_0056B2. */
#include "pb_auto.h"

/* ROM 0x001D04: advance text VRAM cursor D0 by one blank cell (2 bytes). */
static int sub_001D04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->d[0];                          /* 0x001D04 movea.l d0, a2 */
    wr16(m, a2, 0u);                                /* 0x001D06 clr.w (a2)+ */
    a2 += 2u;
    r->a[2] = a2;
    r->d[0] = a2;                                   /* 0x001D08 move.l a2, d0 */
    r->a[7] += 4u;                                  /* 0x001D0A rts */
    return 0;
}

int Pb_001BFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d3w;
    int rc;

    push_word(m, r, 0x0005u);                       /* 0x001BFA move.w #$5, -(a7) */
    push_long(m, r, 0x0061C816u);                   /* 0x001BFE pea.l $61c816.l */
    push_long(m, r, 0x00001D84u);                   /* 0x001C04 move.l #$1d84, -(a7) */
    push_long(m, r, 0x00001C10u);                   /* 0x001C0A jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 0x0Au;                               /* 0x001C10 lea.l $a(a7), a7 */

    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x24C0u)); /* 0x001C14 move.w -$24c0(a5), d1 */
    push_word(m, r, 0x0008u);                       /* 0x001C18 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x001C1C move.l d0, -(a7) */
    push_word(m, r, 0x0004u);                       /* 0x001C1E move.w #$4, -(a7) */
    push_long(m, r, r->d[1]);                       /* 0x001C22 move.l d1, -(a7) */
    push_long(m, r, 0x00001C2Au);                   /* 0x001C24 jsr $56b2.l */
    rc = Pb_0056B2(m, r);
    if (rc < 0) return rc;
    r->a[7] += 0x0Cu;                               /* 0x001C2A lea.l $c(a7), a7 */

    push_word(m, r, 0x0005u);                       /* 0x001C2E move.w #$5, -(a7) */
    push_long(m, r, 0x0061C828u);                   /* 0x001C32 pea.l $61c828.l */
    push_long(m, r, 0x00001D88u);                   /* 0x001C38 move.l #$1d88, -(a7) */
    push_long(m, r, 0x00001C44u);                   /* 0x001C3E jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 0x0Au;                               /* 0x001C44 lea.l $a(a7), a7 */

    r->d[1] = rd32(m, a5 - 0x24BEu);                /* 0x001C48 move.l -$24be(a5), d1 */
    push_word(m, r, 0x0008u);                       /* 0x001C4C move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x001C50 move.l d0, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x001C52 move.w #$8, -(a7) */
    push_long(m, r, r->d[1]);                       /* 0x001C56 move.l d1, -(a7) */
    push_long(m, r, 0x00001C5Eu);                   /* 0x001C58 jsr $56b2.l */
    rc = Pb_0056B2(m, r);
    if (rc < 0) return rc;
    r->a[7] += 0x0Cu;                               /* 0x001C5E lea.l $c(a7), a7 */

    a0 = 0x00001D0Cu;                               /* 0x001C62 lea.l $1d0c(pc), a0 */
    a1 = a5 - 0x2500u;                              /* 0x001C66 lea.l -$2500(a5), a1 */
    d3w = 3u;                                       /* 0x001C6A move.w #$3, d3 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[3] = set_word(r->d[3], d3w);

    for (;;) {
        uint16_t d1w = rd16(m, a0);                 /* 0x001C6E move.w (a0)+, d1 */
        uint16_t d2w = rd16(m, a0 + 2u);            /* 0x001C70 move.w (a0)+, d2 */
        uint32_t save_sp;
        uint32_t str_ptr = rd32(m, a0 + 4u);
        uint32_t vram;
        static const uint32_t ret_addrs[4] = {
            0x00001CACu, 0x00001CC6u, 0x00001CE0u, 0x00001CFAu
        };
        static const uint32_t bsr_rets[3] = {
            0x00001CB4u, 0x00001CCEu, 0x00001CE8u
        };
        int j;

        a0 += 4u;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        save_sp = r->a[7] - 8u;                     /* 0x001C72 movem.l d1-d2, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[1]);
        wr32(m, save_sp + 4u, r->d[2]);

        push_word(m, r, 0x0005u);                   /* 0x001C76 move.w #$5, -(a7) */
        d2w = (uint16_t)(d2w << 7);                 /* 0x001C7A lsl.w #$7, d2 */
        d1w = (uint16_t)(d1w + d1w);                /* 0x001C7C add.w d1, d1 */
        d1w = (uint16_t)(d1w + d2w);                /* 0x001C7E add.w d2, d1 */
        vram = (uint32_t)(int32_t)(int16_t)d1w + 0x0061C000u; /* 0x001C80..0x001C82 ext.l d1 ; addi.l #$61c000, d1 */
        r->d[1] = vram;
        r->d[2] = set_word(r->d[2], d2w);
        push_long(m, r, vram);                      /* 0x001C88 move.l d1, -(a7) */
        a0 += 4u;                                   /* 0x001C8A move.l (a0)+, -(a7) */
        r->a[0] = a0;
        push_long(m, r, str_ptr);
        push_long(m, r, 0x00001C92u);               /* 0x001C8C jsr $5688.l */
        rc = Pb_005688(m, r);
        if (rc < 0) return rc;
        r->a[7] += 0x0Au;                           /* 0x001C92 lea.l $a(a7), a7 */

        r->d[1] = rd32(m, save_sp + 0u);            /* 0x001C96 movem.l (a7)+, d1-d2 */
        r->d[2] = rd32(m, save_sp + 4u);
        r->a[7] = save_sp + 8u;

        for (j = 0; j < 4; j++) {                   /* 0x001C9A..0x001CFA */
            if (j > 0) {
                push_long(m, r, bsr_rets[j - 1]);   /* 0x001CB0 / 0x001CCA / 0x001CE4 bsr.w $1d04 */
                sub_001D04(m, r);
            }
            push_word(m, r, 0x0008u);               /* move.w #$8, -(a7) */
            push_long(m, r, r->d[0]);               /* move.l d0, -(a7) */
            push_word(m, r, 0x0008u);               /* move.w #$8, -(a7) */
            push_long(m, r, rd32(m, a1));           /* move.l (a1)+, -(a7) */
            a1 += 4u;
            r->a[1] = a1;
            push_long(m, r, ret_addrs[j]);          /* jsr $56b2.l */
            rc = Pb_0056B2(m, r);
            if (rc < 0) return rc;
            r->a[7] += 0x0Cu;                       /* lea.l $c(a7), a7 */
        }

        d3w = (uint16_t)(d3w - 1u);                 /* 0x001CFE dbra d3, $1c6e */
        r->d[3] = set_word(r->d[3], d3w);
        if (d3w == 0xFFFFu) {
            break;
        }
        a0 = r->a[0];
        a1 = r->a[1];
    }

    r->a[7] = sp + 4u;                              /* 0x001D02 rts */
    return 0;
}
