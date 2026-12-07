/* ROM 0x0016AA: allocate the last free task slot (scanning down from 0x412E00) for task ID arg1 and parameter arg2 */
#include "gl_auto.h"

int Gl_0016AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t slot;
    uint16_t d0w;
    uint32_t a0, a6;

    /* 0x0016AA ori.w #$700,sr ; 0x0016AE move.l a6,-(a7) */
    push_long(m, r, r->a[6]);

    for (slot = 0x412E00u; slot >= 0x410000u; slot -= 0x200u) { /* 0x0016B0..0x0016C4 */
        if (rd16(m, slot) == 0u) {              /* 0x0016B6 tst.w (a6) ; 0x0016B8 beq 0x00165E */
            push_word(m, r, (uint16_t)r->d[0]); /* 0x00165E move.w d0,-(a7) */
            d0w = rd16(m, r->a[7] + 0x0Au);     /* 0x001660 move.w $a(a7),d0 */
            push_long(m, r, r->a[0]);           /* 0x001664 move.l a0,-(a7) */

            wr16(m, slot, 0xFF01u);             /* 0x001666 move.w #$ff01,(a6)+ */
            a6 = slot + 2u;
            a0 = a6 + 0x1BAu;                   /* 0x00166A lea $1ba(a6),a0 */
            wr32(m, a6, a0);                    /* 0x00166E move.l a0,(a6)+ */
            a6 += 4u;
            wr16(m, a6, d0w);                   /* 0x001670 move.w d0,(a6) */
            wr32(m, a6 + 0x0Cu, 0xABCDABCDu);   /* 0x001672 move.l #$abcdabcd,$c(a6) */
            a0 += 0x3Cu;                        /* 0x00167A lea $3c(a0),a0 */
            wr32(m, a0 - 8u, 0x408000u);        /* 0x00167E move.l #$408000,-$8(a0) */

            d0w = (uint16_t)(d0w << 2);         /* 0x001686 lsl.w #2,d0 */
            wr32(m, a0, rd32(m, 0x001746u + (int32_t)(int16_t)d0w)); /* 0x001688..0x00168C */
            a0 += 4u;
            wr32(m, a0, rd32(m, r->a[7] + 0x10u)); /* 0x001690 move.l $10(a7),(a0) */

            /* 0x001694..0x00169A pop a0, d0.w, a6 ; andi.w #$f0ff,sr */
            r->a[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);
            r->a[7] += 2u;
            r->a[6] = rd32(m, r->a[7]);
            r->a[7] = sp + 4u;                  /* 0x00169E rts */
            return 0;
        }
    }

    r->a[6] = rd32(m, r->a[7]);                 /* 0x0016C6 movea.l (a7)+,a6 */
    r->a[7] += 4u;
    push_long(m, r, 0x0016CEu);                 /* 0x0019E8 (no capture reaches it yet, not counted) */
    return -1;
}
