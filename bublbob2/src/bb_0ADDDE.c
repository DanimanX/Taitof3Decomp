/* ROM 0x0ADDDE: step the fade word A5+0x6D68 down by 0x808; while it does not
 * borrow keep stepping the palette (0x0ADE28); on the borrow stop the flash
 * (clear 8 KiB of text RAM via 0x01B416), clear the fade counter and the two
 * long words at A5-0x7D78/A5-0x7D64, and go to state 0x41.
 * Fixed (stack check): added Line-A $A037 (Bb_0EDF96) frame in s0ADE28 and
 * movem.l d0/a0 save/pop in s01B416. */
#include "bb_auto.h"

/* ROM 0x0ADE28: step A5+0x6B9C by 0x10, run Line-A 0xA037 (Bb_0EDF96) on
 * 0x441B84, and run 0x0431AE on A4. */
static int s0ADE28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)(rd16(m, a5 + 0x6B9Cu) + 0x10u); /* 0x0ADE28 */
    uint32_t sv_a6 = r->a[6], frame;

    if ((int16_t)v > 0x5FF)                      /* 0x0ADE2E / 0x0ADE34 / 0x0ADE36 */
        v = (uint16_t)(v - 0x5FFu);
    wr16(m, a5 + 0x6B9Cu, v);
    push_long(m, r, a5 + 0x6B9Cu);               /* 0x0ADE3C pea.l $6b9c(a5) */
    push_long(m, r, 0x00441B84u);                /* 0x0ADE40 move.l #$441b84,-(a7) */
    push_word(m, r, 1u);                         /* 0x0ADE46 move.w #$1,-(a7) */

    r->a[7] -= 8u;                               /* 0x0ADE4A dc.w $a037 (0x0EA2BC) */
    wr16(m, r->a[7] + 0u, (uint16_t)((r->sr & ~0x000Fu) | 0x0700u)); /* IPL 7, CCR=0 from move.w #1 */
    wr32(m, r->a[7] + 2u, 0x000ADE4Eu);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                      /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                               /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = 0x000ADE4Eu;                       /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x37u;   /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x000EA2DAu);                /* 0x0EA2D4 jsr 0x0EDF96 */
    if (Bb_0EDF96(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);               /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                    /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    r->a[7] += 10u;                              /* 0x0ADE4E adda.w #$a,a7 */

    push_long(m, r, a4);                         /* 0x0ADE52 pea.l (a4) */
    push_long(m, r, 0x000ADE5Au);                /* 0x0ADE54 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADE5A */
    r->a[7] += 4u;                               /* 0x0ADE5E rts */
    return 0;
}

/* ROM 0x01B416: clear 0x800 long words (8 KiB) of text RAM from 0x616000. */
static void s01B416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00616000u;                   /* 0x01B41A lea $616000,a0 */
    uint16_t d0 = 0x07FFu;                       /* 0x01B420 move.w #$7ff,d0 */

    push_movem(m, r, 0x0101u);                   /* 0x01B416 movem.l d0/a0,-(a7) */
    for (;;) {
        wr32(m, a0, 0u);                         /* 0x01B424 move.l #0,(a0)+ */
        a0 += 4u;
        d0--;                                    /* 0x01B42A dbra d0,$1b424 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 8u;                               /* 0x01B42E movem.l (a7)+,d0/a0 */
}

int Bb_0ADDDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t old = rd16(m, a5 + 0x6D68u);

    wr16(m, a5 + 0x6D68u, (uint16_t)(old - 0x808u)); /* 0x0ADDDE subi.w #$808,$6d68(a5) */
    if (old < 0x808u) {                          /* 0x0ADDE4 bcs.b $addec */
        wr8(m, a4, (uint8_t)(rd8(m, a4) & ~4u)); /* 0x0ADDEC bclr.b #$2,(a4) */
        push_long(m, r, 0x000ADDF6u);            /* 0x0ADDF0 jsr $1b416 */
        s01B416(m, r);
        r->a[7] += 4u;                           /* 0x01B432 rts */
        wr16(m, a5 + 0x6D68u, 0u);               /* 0x0ADDF6 clr.w $6d68(a5) */
        wr32(m, a5 - 0x7D78u, 0u);               /* 0x0ADDFA clr.l -$7d78(a5) */
        wr32(m, a5 - 0x7D64u, 0u);               /* 0x0ADDFE clr.l -$7d64(a5) */
        wr16(m, a4 + 0x26u, 0x00EFu);            /* 0x0ADE02 move.w #$ef,$26(a4) */
        wr8(m, a4 + 0x24u, 0x41u);               /* 0x0ADE08 move.b #$41,$24(a4) */
        r->a[7] += 4u;                           /* 0x0ADE0E rts */
        return 0;
    }
    push_long(m, r, 0x000ADDEAu);                /* 0x0ADDE6 bsr.w $ade28 */
    if (s0ADE28(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADDEA rts */
    return 0;
}
