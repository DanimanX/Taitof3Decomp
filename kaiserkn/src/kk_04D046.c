/* ROM 0x04D046: queue a palette upload (D0.w colors, A0 to A1), waiting a frame while the queue is full (yields; resumes at 0x04D05A) */
#include "kk_auto.h"

/* ROM 0x002CC2: allocate a free 18-byte DMA/task slot in A5-0x28C..+0x12*15 and queue callback 0x002DB2 with (D0, A0, A1). */
static int sKk_002CC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x028Cu;                                    /* 0x002C9A lea.l -$28c(a5),a0 */
    uint16_t d1w = 15u;                                            /* 0x002C9E moveq #$f,d1 */
    uint32_t saved_a0 = r->a[0];
    uint32_t saved_a1 = r->a[1];
    uint8_t found = 0u;

    /* 0x002CC2 bsr.b $2c92 ; 0x002C92..0x002C98 save a0-a1 on stack */
    push_long(m, r, saved_a1);
    push_long(m, r, saved_a0);
    /* Write transient return address 0x0002C80 below stack if slot is found, or 0x0002CC4 during 002C92. */
    wr32(m, r->a[7] - 4u, 0x0002CC4u);

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            found = 1u;
            break;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    if (found == 0u) {
        /* 0x002C8C..0x002C90 (no capture reaches it yet, not counted) */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[1] = d1w; /* moveq cleared the high word */
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a0 + 6u, r->d[0]);                                     /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, a0 + 0x0Au, rd32(m, r->a[7] + 0u));                    /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, a0 + 0x0Eu, rd32(m, r->a[7] + 4u));                    /* 0x002C78 move.l $4(a7),$e(a0) */

    /* 0x002C7E bsr.b $2cae */
    wr32(m, r->a[7] - 4u, 0x0002C80u);
    a0 += 4u;                                                      /* 0x002CAE addq.l #$4,a0 */
    d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);                  /* 0x002CB0..0x002CB4 move.w -$16c(a5),d1 ; addq.w #1,d1 */
    if (d1w == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        /* 0x002CB8 (no capture reaches it yet, not counted) */
        d1w = 1u;
    }
    wr16(m, a5 - 0x016Cu, d1w);                                    /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, a0, d1w);                                              /* 0x002CBE move.w d1,(a0) */

    wr32(m, a0 - 4u, 0x0002DB2u);                                  /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 0;
}


int Kk_04D046(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0004D05Au: goto L_04D05A;
    default: goto L_04D046;
    }

L_04D046:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04D046 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x04D048 clr.w d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04D04A swap d0 */
L_04D04C:
    push_long(m, r, 0x0004D050u);                                      /* 0x04D04C..0x04D050 jsr $2cc2.w ; beq.b $4d05e */
    if (sKk_002CC2(m, r) < 0) return -1;
    if (r->d[1] == 0u) goto L_04D05E;
    push_word(m, r, 0x0001u);                                          /* 0x04D052 move.w #$1, -(a7) */
    push_long(m, r, 0x0004D05Au);                                      /* 0x04D056 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04D05A:
    r->a[7] += 2u;                                                     /* 0x04D05A addq.l #$2, a7 */
    goto L_04D04C;                                                     /* 0x04D05C bra.b $4d04c */
L_04D05E:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04D05E rts  */
    return 0;
}
