/* ROM 0x143382: step the two 0x24-byte / 0x42-byte elevator "cursor" records
 * of the object at A4 (A4+0x24 and A4+0x42) through the state table at
 * 0x1433B4 indexed by each record's +8 word, with D0 = the record id (0/1).
 *
 *   143382  A0 = A5-0x842 ; A1 = A4+0x24 ; D0 = 0 ; bsr 0x1433A4
 *   143392  A0 = A5+0x9A  ; A1 = A4+0x42 ; D0 = 1 ; bsr 0x1433A4
 *   1433A2  rts
 *
 *   1433A4  D1.W = w[A1+8] ; A2 = l[0x1433B4 + D1.W*4] ; jsr (A2) ; rts
 *    table: 0x1433C4 (state 0), 0x1433D6 (state 1), 0x14345A (state 2),
 *           0x1433B2 (state 3 = bare rts, no-op) */
#include "ea_auto.h"

/* ---- 0x1433C4: state 0 - when the +0 word of the record's owner is
 * negative, arm the "rise" state and set the A4+0x23 bit ---- */
static void s_1433C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4];
    uint8_t bit = (uint8_t)((uint8_t)r->d[0] & 7u);

    if ((int16_t)rd16(m, a0) >= 0)                  /* 0x1433C4 tst.w (a0) ; bpl */
        goto rts;                                   /* 0x1433D4 */
    wr16(m, a1 + 0x08u, 1u);                        /* 0x1433CA move.w #1,$8(a1) */
    wr8(m, a4 + 0x23u,                              /* 0x1433D0 bset.b D0,$23(a4) */
        (uint8_t)(rd8(m, a4 + 0x23u) | (uint8_t)(1u << bit)));
rts:
    r->a[7] += 4u;                                  /* 0x1433D4 rts */
}

/* ---- 0x143580: claim the first free slot of the 16-entry * 0x0A table at
 * A4+0x60 (word 0 = in use, +2 timer, +4 arg0, +6 A5+0x1C9E-0x20, +8 arg1).
 * Stack args (word): arg0 at SP+4, arg1 at SP+6. ---- */
static void s_143580(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t arg0 = rd16(m, sp + 4u);               /* 0x1435A0 $8(a6) */
    uint16_t arg1 = rd16(m, sp + 6u);               /* 0x1435B2 $a(a6) */
    uint32_t a5 = r->a[5], a0 = r->a[4] + 0x60u;
    uint16_t d0 = 15u;

    push_long(m, r, r->a[6]);                       /* 0x143580 link a6,#0 */
    r->a[6] = r->a[7];
    push_long(m, r, r->a[0]);                       /* 0x143584 movem.l d0/a0,-(a7) */
    push_long(m, r, r->d[0]);
    for (;;) {
        if (rd16(m, a0) == 0u) {                    /* 0x143590 tst.w (a0) ; bne */
            wr16(m, a0, 1u);                        /* 0x143596 move.w #1,(a0) */
            wr16(m, a0 + 0x02u, 4u);                /* 0x14359A move.w #4,$2(a0) */
            wr16(m, a0 + 0x04u, arg0);              /* 0x1435A0 */
            wr16(m, a0 + 0x06u,                     /* 0x1435A6/0x1435AA/0x1435AE */
                 (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x20u));
            wr16(m, a0 + 0x08u, arg1);              /* 0x1435B2 */
            break;
        }
        a0 += 0x0Au;                                /* 0x1435BC lea $a(a0),a0 */
        d0 = (uint16_t)(d0 - 1u);                   /* 0x1435C0 dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x1435C4 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[6] = rd32(m, r->a[7]);                     /* 0x1435C8 unlk a6 */
    r->a[7] += 8u;                                  /* + 0x1435CA rts */
}

/* ---- 0x1433D6: state 1 - integrate the record's velocity, clamp the Y
 * speed at 0x60000 and stop the record at the 0x3F0 floor, spawning the two
 * 0x143580 effect slots there ---- */
static void s_1433D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a4 = r->a[4];
    uint32_t d1, d2;
    uint16_t d0;
    uint8_t bit = (uint8_t)((uint8_t)r->d[0] & 7u);

    d1 = rd32(m, a1 + 0x16u);                       /* 0x1433D6 move.l $16(a1),d1 */
    d2 = rd32(m, a1 + 0x1Au);                       /* 0x1433DA move.l $1a(a1),d2 */
    r->d[1] = d1;
    r->d[2] = d2;
    wr32(m, a1 + 0x0Eu, rd32(m, a1 + 0x0Eu) + d1);  /* 0x1433DE add.l d1,$e(a1) */
    wr32(m, a1 + 0x12u, rd32(m, a1 + 0x12u) + d2);  /* 0x1433E2 add.l d2,$12(a1) */
    wr32(m, a1 + 0x1Au, rd32(m, a1 + 0x1Au) + 0x2000u);  /* 0x1433E6 addi.l #$2000 */
    if ((int32_t)rd32(m, a1 + 0x1Au) > 0x60000)     /* 0x1433EE cmpi.l #$60000 ; ble */
        wr32(m, a1 + 0x1Au, 0x60000u);              /* 0x1433FA move.l #$60000 */
    if ((int16_t)rd16(m, a1 + 0x12u) < (int16_t)0x03F0) /* 0x143402 cmpi.w #$3f0 ; blt */
        goto rts;                                   /* 0x143408/0x143458 */

    wr8(m, a4 + 0x23u,                              /* 0x14340C bclr.b D0,$23(a4) */
        (uint8_t)(rd8(m, a4 + 0x23u) & (uint8_t)~(1u << bit)));
    wr16(m, a1 + 0x08u, 2u);                        /* 0x143410 move.w #2,$8(a1) */
    wr16(m, a1 + 0x0Au, 1u);                        /* 0x143416 move.w #1,$a(a1) */
    wr16(m, a1 + 0x0Cu, 4u);                        /* 0x14341C move.w #4,$c(a1) */
    wr16(m, a1 + 0x12u, 0x03F0u);                   /* 0x143422 move.w #$3f0,$12(a1) */
    wr32(m, a4 + 0x1Eu, rd32(m, a4 + 0x1Eu) + 0x8000u); /* 0x143428 addi.l #$8000,$1e(a4) */

    d0 = (uint16_t)(rd16(m, a4 + 0x0Au) - 0x18u);   /* 0x143430/0x143434 addi.w #$ffe8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, 1u);                            /* 0x143438 move.w #1,-(a7) */
    push_word(m, r, d0);                            /* 0x14343C move.w d0,-(a7) */
    push_long(m, r, 0x00143442u);                   /* 0x14343E bsr.w 0x143580 */
    s_143580(m, r);
    r->a[7] += 4u;                                  /* 0x143442 addq.w #4,a7 */

    d0 = (uint16_t)(rd16(m, a4 + 0x0Au) + 0x40u);   /* 0x143444/0x143448 addi.w #$40 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, 0u);                            /* 0x14344C move.w #0,-(a7) */
    push_word(m, r, d0);                            /* 0x143450 move.w d0,-(a7) */
    push_long(m, r, 0x00143456u);                   /* 0x143452 bsr.w 0x143580 */
    s_143580(m, r);
    r->a[7] += 4u;                                  /* 0x143456 addq.w #4,a7 */

rts:
    r->a[7] += 4u;                                  /* 0x143458 rts */
}

/* ---- 0x14345A: state 2 - count the stop timer down, then go to state 3 ---- */
static void s_14345A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t w = (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u);

    wr16(m, a1 + 0x0Cu, w);                         /* 0x14345A subq.w #1,$c(a1) */
    if ((int16_t)w > 0)                             /* 0x14345E bgt.w */
        goto rts;                                   /* 0x14346E */
    wr16(m, a1 + 0x08u, 3u);                        /* 0x143462 move.w #3,$8(a1) */
    wr16(m, a1 + 0x0Au, 2u);                        /* 0x143468 move.w #2,$a(a1) */
rts:
    r->a[7] += 4u;                                  /* 0x14346E rts */
}

/* ---- 0x1433A4: pick the handler for the record at A1 from its +8 word and
 * call it.  Returns -1 when the table entry is not a decompiled handler. ---- */
static int s_1433A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a2;
    int32_t idx;

    idx = (int32_t)(int16_t)rd16(m, a1 + 0x08u);    /* 0x1433A4 move.w $8(a1),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)idx;
    /* 0x1433A8 movea.l 0x1433B4(PC,D1.w*4),A2 (ext word 0x140A, scale 4) */
    a2 = rd32(m, 0x001433B4u + (uint32_t)(idx * 4));
    r->a[2] = a2;

    switch (a2) {                                   /* 0x1433B0 jsr (A2) */
    case 0x001433C4u:
        push_long(m, r, 0x001433B2u);               /* jsr pushes 0x1433B2 */
        s_1433C4(m, r);
        break;
    case 0x001433D6u:
        push_long(m, r, 0x001433B2u);
        s_1433D6(m, r);
        break;
    case 0x0014345Au:
        push_long(m, r, 0x001433B2u);
        s_14345A(m, r);
        break;
    case 0x001433B2u:                               /* entry 3: bare rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x1433B2 rts */
    return 0;
}

int Ea_143382(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    int rc;

    r->a[0] = a5 - 0x0842u;                         /* 0x143382 lea -$842(a5),a0 */
    r->a[1] = a4 + 0x0024u;                         /* 0x143386 lea $24(a4),a1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0u;         /* 0x14338A move.w #0,d0 */
    push_long(m, r, 0x00143392u);                   /* 0x14338E bsr.w 0x1433A4 */
    rc = s_1433A4(m, r);
    if (rc < 0)
        return rc;

    r->a[0] = a5 + 0x009Au;                         /* 0x143392 lea $9a(a5),a0 */
    r->a[1] = a4 + 0x0042u;                         /* 0x143396 lea $42(a4),a1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 1u;         /* 0x14339A move.w #1,d0 */
    push_long(m, r, 0x001433A2u);                   /* 0x14339E bsr.w 0x1433A4 */
    rc = s_1433A4(m, r);
    if (rc < 0)
        return rc;

    r->a[7] += 4u;                                  /* 0x1433A2 rts */
    return 0;
}
