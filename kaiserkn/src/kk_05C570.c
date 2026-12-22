/* ROM 0x05C570: tint palette A5+0x6732 through the colors of the table 0x05C626 (one step every 2 frames), then restore it; a task body */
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
        r->d[1] = set_word(r->d[1], d1w);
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

int Kk_05C570(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0005C570u: goto L_05C570;
    case 0x0005C5B4u: goto L_05C5B4;
    case 0x0005C5DCu: goto L_05C5DC;
    case 0x0005C610u: goto L_05C610;
    default: return -1;
    }

L_05C570:
    push_long(m, r, r->a[4]);                                          /* 0x05C570 movem.l d0-d7/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->a[0] = 0x0005C626u;                                             /* 0x05C574 lea.l $5c626(pc), a0 */
L_05C578:
    push_long(m, r, r->a[0]);                                          /* 0x05C578 movem.l a0, -(a7) */
    r->d[0] = rd32(m, r->a[0]);                                        /* 0x05C57C move.l (a0), d0 */
    push_long(m, r, 0x0005C584u);                                      /* 0x05C57E jsr $72b96.l */
    if (Kk_072B96(m, r) < 0) return -1;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05C584 movem.l (a7)+, a0 */
    push_long(m, r, r->a[0]);                                          /* 0x05C588 movem.l a0, -(a7) */
    r->a[1] = a5 + 0x6366u;                                            /* 0x05C58C lea.l $6366(a5), a1 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x6732u));                /* 0x05C590 move.w $6732(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 5));   /* 0x05C594 lsl.w #$5, d1 */
    r->a[0] = 0x000A2000u;                                             /* 0x05C596 lea.l $a2000.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[1];                    /* 0x05C59C adda.w d1, a0 */
    r->d[1] = set_word(r->d[1], 0x001Fu);                              /* 0x05C59E move.w #$1f, d1 */
    push_long(m, r, 0x0005C5A8u);                                      /* 0x05C5A2 jsr $72bbc.l */
    if (Kk_072BBC(m, r) < 0) return -1;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05C5A8 movem.l (a7)+, a0 */
    push_word(m, r, 0x0001u);                                          /* 0x05C5AC move.w #$1, -(a7) */
    push_long(m, r, 0x0005C5B4u);                                      /* 0x05C5B0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05C5B4:
    r->a[7] += 2u;                                                     /* 0x05C5B4 addq.l #$2, a7 */
    push_long(m, r, r->a[0]);                                          /* 0x05C5B6 movem.l a0, -(a7) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x4u));              /* 0x05C5BA move.w $4(a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 6));   /* 0x05C5BE lsl.w #$6, d1 */
    r->a[1] = 0x00440000u;                                             /* 0x05C5C0 lea.l $440000.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)r->d[1];                    /* 0x05C5C6 adda.w d1, a1 */
    r->a[0] = a5 + 0x6366u;                                            /* 0x05C5C8 lea.l $6366(a5), a0 */
    r->d[0] = 0x1Fu;                                                   /* 0x05C5CC moveq #$1f, d0 */
    push_long(m, r, 0x0005C5D4u);                                      /* 0x05C5CE jsr $2cc2.l */
    if (sKk_002CC2(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x05C5D4 move.w #$1, -(a7) */
    push_long(m, r, 0x0005C5DCu);                                      /* 0x05C5D8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05C5DC:
    r->a[7] += 2u;                                                     /* 0x05C5DC addq.l #$2, a7 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05C5DE movem.l (a7)+, a0 */
    r->a[0] += 6u;                                                     /* 0x05C5E2 addq.w #$6, a0 */
    if (rd32(m, r->a[0]) == 0u) goto L_05C5EE;                         /* 0x05C5E4..0x05C5E6 tst.l (a0) ; beq.w $5c5ee */
    goto L_05C578;                                                     /* 0x05C5EA bra.w $5c578 */
L_05C5EE:
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x6732u));                /* 0x05C5EE move.w $6732(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 5));   /* 0x05C5F2 lsl.w #$5, d1 */
    r->a[0] = 0x000A2000u;                                             /* 0x05C5F4 lea.l $a2000.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[1];                    /* 0x05C5FA adda.w d1, a0 */
    r->d[0] = 0x0360001Fu;                                             /* 0x05C5FC move.l #$360001f, d0 */
    push_long(m, r, 0x0005C608u);                                      /* 0x05C602 jsr $27fa.l */
    if (Kk_0027FA(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x05C608 move.w #$1, -(a7) */
    push_long(m, r, 0x0005C610u);                                      /* 0x05C60C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05C610:
    r->a[7] += 2u;                                                     /* 0x05C610 addq.l #$2, a7 */
    r->a[0] = a5 + 0x6366u;                                            /* 0x05C612 lea.l $6366(a5), a0 */
    r->d[0] = set_word(r->d[0], 0x004Fu);                              /* 0x05C616 move.w #$4f, d0 */
L_05C61A:
    wr32(m, r->a[0], 0u);                                              /* 0x05C61A clr.l (a0)+ */
    r->a[0] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x05C61C dbra d0, $5c61a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_05C61A;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05C620 movem.l (a7)+, d0-d7/a0-a4 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05C624 rts  */
    return 0;
}
