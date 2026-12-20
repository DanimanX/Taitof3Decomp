/* ROM 0x088868: bouncing sprite task body (initial countdown, 3 gravity bounces, then idle animation loop), yielding via 0x000A86. */
#include "kk_auto.h"

/* ROM 0x087514: initialize 6-byte animation script header at A2 from A0 - 4. */
static void sKk_087514(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0] - 4u;                                    /* 0x087514 subq.l #$4, a0 */
    r->a[0] = a0;
    wr32(m, r->a[2], a0);                                          /* 0x087516 move.l a0, (a2) */
    wr16(m, r->a[2] + 4u, 0u);                                     /* 0x087518 clr.w $4(a2) */
    r->a[7] += 4u;                                                 /* 0x08751C rts */
}

int Kk_088868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    switch (r->pc) {
    case 0x088868u: goto L_088868;
    case 0x088880u: goto L_088880;
    case 0x0888CAu: goto L_0888CA;
    case 0x0888F6u: goto L_0888F6;
    default: return -1;
    }

L_088868:
    r->a[0] = 0x00088980u;                                         /* 0x088868 lea.l $88980(pc), a0 */
    r->a[2] = a6 - 6u;                                             /* 0x08886C lea.l -$6(a6), a2 */
    push_long(m, r, 0x00088874u);                                  /* 0x088870 jsr $87514(pc) */
    sKk_087514(m, r);

L_088874:
    push_long(m, r, 0x00088878u);                                  /* 0x088874 jsr $888fa(pc) */
    if (Kk_0888FA(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                           /* 0x088878 move.w #$1, -(a7) */
    push_long(m, r, 0x00088880u);                                  /* 0x08887C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_088880:
    r->a[7] += 2u;                                                 /* 0x088880 addq.l #$2, a7 */
    {
        uint16_t cnt = (uint16_t)((uint16_t)r->d[7] - 1u);         /* 0x088882 dbra d7, $88874 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | cnt;
        if (cnt != 0xFFFFu)
            goto L_088874;
    }
    r->d[6] = 0xFFFCC000u;                                         /* 0x088886 move.l #$fffcc000, d6 */
    if (rd8(m, a6 - 0x16u) != 0u)                                  /* 0x08888C..0x088890 tst.b -$16(a6) ; beq.b $88894 */
        r->d[6] = (uint32_t)(-(int32_t)r->d[6]);                   /* 0x088892 neg.l d6 */
    r->d[7] = 0x00048000u;                                         /* 0x088894 move.l #$48000, d7 */
    r->d[4] = r->d[7];                                             /* 0x08889A move.l d7, d4 */
    r->d[5] = 2u;                                                  /* 0x08889C moveq #$2, d5 */

L_08889E:
    wr32(m, a6 - 0x20u, rd32(m, a6 - 0x20u) + r->d[6]);            /* 0x08889E add.l d6, -$20(a6) */
    r->d[4] -= 0x00003000u;                                        /* 0x0888A2 subi.l #$3000, d4 */
    wr32(m, a6 - 0x1Cu, rd32(m, a6 - 0x1Cu) + r->d[4]);            /* 0x0888A8 add.l d4, -$1c(a6) */
    {
        uint16_t d0w = rd16(m, a6 - 0x1Cu);                        /* 0x0888AC move.w -$1c(a6), d0 */
        uint16_t base = rd16(m, a6 - 0x14u);                       /* 0x0888B0 cmp.w -$14(a6), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if ((int16_t)d0w < (int16_t)base) {                        /* 0x0888B4 blt.b $888ce */
            wr16(m, a6 - 0x1Cu, base);                             /* 0x0888CE move.w -$14(a6), -$1c(a6) */
            r->d[6] = (r->d[6] >> 1) | (r->d[6] & 0x80000000u);    /* 0x0888D4 asr.l #$1, d6 */
            r->d[7] = (r->d[7] >> 1) | (r->d[7] & 0x80000000u);    /* 0x0888D6 asr.l #$1, d7 */
            r->d[4] = r->d[7];                                     /* 0x0888D8 move.l d7, d4 */
            r->a[0] = 0x00088986u;                                 /* 0x0888DA lea.l $88986(pc), a0 */
            r->a[2] = a6 - 6u;                                     /* 0x0888DE lea.l -$6(a6), a2 */
            push_long(m, r, 0x000888E6u);                          /* 0x0888E2 jsr $87514(pc) */
            sKk_087514(m, r);
            {
                uint16_t cnt = (uint16_t)((uint16_t)r->d[5] - 1u); /* 0x0888E6 dbra d5, $8889e */
                r->d[5] = (r->d[5] & 0xFFFF0000u) | cnt;
                if (cnt != 0xFFFFu)
                    goto L_08889E;
            }
            goto L_0888EA;
        }
    }
    push_long(m, r, r->d[5]);                                      /* 0x0888B6 movem.l d4-d5, -(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, 0x000888BEu);                                  /* 0x0888BA jsr $888fa(pc) */
    if (Kk_0888FA(m, r) < 0)
        return -1;
    r->d[4] = rd32(m, r->a[7]);                                    /* 0x0888BE movem.l (a7)+, d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_word(m, r, 1u);                                           /* 0x0888C2 move.w #$1, -(a7) */
    push_long(m, r, 0x000888CAu);                                  /* 0x0888C6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0888CA:
    r->a[7] += 2u;                                                 /* 0x0888CA addq.l #$2, a7 */
    goto L_08889E;                                                 /* 0x0888CC bra.b $8889e */

L_0888EA:
    push_long(m, r, 0x000888EEu);                                  /* 0x0888EA jsr $888fa(pc) */
    if (Kk_0888FA(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                           /* 0x0888EE move.w #$1, -(a7) */
    push_long(m, r, 0x000888F6u);                                  /* 0x0888F2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0888F6:
    r->a[7] += 2u;                                                 /* 0x0888F6 addq.l #$2, a7 */
    goto L_0888EA;                                                 /* 0x0888F8 bra.b $888ea */
}
