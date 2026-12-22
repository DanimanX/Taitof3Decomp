/* ROM 0x047CA0: clip scroll band against [A2+0x16..0x1C] when camera A2+0x10 changes and enqueue two tilemap DMA tasks via 0x002C68. */
#include "kk_auto.h"

/* ROM 0x002C68: allocate free task slot in A5-0x28C (16 x 0x12 bytes) with handler 0x002DAA, param D0, and A0/A1 pointers. */
static int sKk_002C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_a0 = r->a[0];
    uint32_t saved_a1 = r->a[1];
    uint32_t a0 = a5 - 0x028Cu;                                    /* 0x002C9A lea.l -$28c(a5),a0 */
    uint16_t d1w = 0x000Fu;                                        /* 0x002C9E moveq #$f,d1 */
    int found = 0;

    push_long(m, r, saved_a1);                                     /* 0x002C94 movem.l a0-a1,-(a7) */
    push_long(m, r, saved_a0);
    push_long(m, r, 0x00002C6Au);                                  /* 0x002C68 bsr.b $2c92 / 0x002C98 */
    r->a[7] += 4u;                                                 /* 0x002CAC rts */

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            found = 1;
            break;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    if (!found) {                                                  /* 0x002C6A bne.b $2c8c */
        /* 0x002C8C (no capture reaches it yet, not counted) */
        r->d[1] = d1w;
        r->a[0] = rd32(m, r->a[7]);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;                                             /* 0x002C8C movem.l (a7)+,a0-a1 */
        r->a[7] += 4u;                                             /* 0x002C90 rts */
        return 0;
    }

    wr32(m, a0 + 6u, r->d[0]);                                     /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, a0 + 0x0Au, rd32(m, r->a[7]));                         /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, a0 + 0x0Eu, rd32(m, r->a[7] + 4u));                    /* 0x002C78 move.l $4(a7),$e(a0) */

    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    a0 += 4u;                                                      /* 0x002CAE addq.l #$4,a0 */
    d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);                  /* 0x002CB0..0x002CB4 move.w -$16c(a5),d1 ; addq.w #1,d1 */
    if (d1w == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        /* 0x002CB8 (no capture reaches it yet, not counted) */
        d1w = 1u;
    }
    wr16(m, a5 - 0x016Cu, d1w);                                    /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, a0, d1w);                                              /* 0x002CBE move.w d1,(a0) */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */

    wr32(m, a0 - 4u, 0x00002DAAu);                                 /* 0x002C6C..0x002C80 lea.l $2daa(pc),a1 ; move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #0,d1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 0;
}

int Kk_047CA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d1w = rd16(m, a2 + 0x14u);                            /* 0x047CA0 move.w $14(a2),d1 */
    uint16_t d0w = rd16(m, rd32(m, a2 + 0x10u));                   /* 0x047CA4 move.w ([$10,a2]),d0 */
    uint16_t d2w, d3w, d4w, d5w, d6w, d7w;
    uint32_t d0;

    wr16(m, a2 + 0x14u, d0w);                                      /* 0x047CAA move.w d0,$14(a2) */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == d1w) {                                              /* 0x047CAE..0x047CB0 cmp.w d1,d0 ; beq.b $47d2a */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x047D2A rts */
        return 0;
    }

    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x16u);     /* 0x047CB2 movem.w $16(a2),d2-d5 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x18u);
    r->d[4] = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x1Au);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x1Cu);
    d2w = (uint16_t)r->d[2];
    d3w = (uint16_t)r->d[3];
    d4w = (uint16_t)r->d[4];
    d5w = (uint16_t)r->d[5];

    d6w = (uint16_t)(d2w - d0w);                                   /* 0x047CB8..0x047CBC move.w d2,d6 ; sub.w d0,d6 */
    d7w = (uint16_t)(d3w - d0w);                                   /* 0x047CBA..0x047CBE move.w d3,d7 ; sub.w d0,d7 */

    /* the signed branches below test N^V (compare the operands), not the sign of the result */
    d4w = (uint16_t)(d4w - d6w);                                   /* 0x047CC0 sub.w d6,d4 */
    if ((int16_t)(d4w + d6w) < (int16_t)d6w) {                                        /* 0x047CC2 bge.b $47cc8 */
        d2w = (uint16_t)(d2w + d4w);                               /* 0x047CC4 add.w d4,d2 */
        d6w = (uint16_t)(d6w + d4w);                               /* 0x047CC6 add.w d4,d6 */
    }
    d5w = (uint16_t)(d5w - d7w);                                   /* 0x047CC8 sub.w d7,d5 */
    if ((int16_t)(d5w + d7w) > (int16_t)d7w) {                                        /* 0x047CCA ble.b $47cd0 */
        d3w = (uint16_t)(d3w + d5w);                               /* 0x047CCC add.w d5,d3 */
        d7w = (uint16_t)(d7w + d5w);                               /* 0x047CCE add.w d5,d7 */
    }

    d4w = (uint16_t)(d6w - 0x0010u);                               /* 0x047CD0..0x047CD2 move.w d6,d4 ; subi.w #$10,d4 */
    if ((int16_t)d6w < 0x0010) {                                        /* 0x047CD6 bge.b $47cdc */
        d2w = (uint16_t)(d2w - d4w);                               /* 0x047CD8 sub.w d4,d2 */
        d6w = (uint16_t)(d6w - d4w);                               /* 0x047CDA sub.w d4,d6 */
    }
    d5w = (uint16_t)(d7w - 0x00F0u);                               /* 0x047CDC..0x047CDE move.w d7,d5 ; subi.w #$f0,d5 */
    if ((int16_t)d7w > 0x00F0) {                                        /* 0x047CE2 ble.b $47ce8 */
        d3w = (uint16_t)(d3w - d5w);                               /* 0x047CE4 sub.w d5,d3 */
        d7w = (uint16_t)(d7w - d5w);                               /* 0x047CE6 sub.w d5,d7 */
    }

    d3w = (uint16_t)(d3w - d2w);                                   /* 0x047CE8 sub.w d2,d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)(d3w + d2w) <= (int16_t)d2w) {                                       /* 0x047CEA ble.b $47d2a */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x047D2A rts */
        return 0;
    }

    wr16(m, a2 + 0x1Au, d6w);                                      /* 0x047CEC move.w d6,$1a(a2) */
    wr16(m, a2 + 0x1Cu, d7w);                                      /* 0x047CF0 move.w d7,$1c(a2) */
    d3w = (uint16_t)(d3w - 1u);                                    /* 0x047CF4 subq.w #$1,d3 */
    r->d[3] = set_word(r->d[3], d3w);

    d0 = 0x00010000u | d3w;                                        /* 0x047CF6..0x047CFA moveq #$1,d0 ; swap d0 ; move.w d3,d0 */
    r->d[0] = d0;
    r->a[0] = rd32(m, a2) + (uint32_t)((int32_t)(int16_t)d2w * 2); /* 0x047CFC..0x047D02 movea.l (a2),a0 ; lea (a0,d2.w*2),a0 */
    r->a[1] = rd32(m, a2 + 8u) - 0x20u + (uint32_t)((int32_t)(int16_t)d6w * 2); /* 0x047CFE..0x047D06 */
    push_long(m, r, 0x00047D0Eu);                                  /* 0x047D0A jsr $2c68.w */
    sKk_002C68(m, r);

    r->d[0] = 0x00010000u | d3w;                                   /* 0x047D0E..0x047D12 moveq #$1,d0 ; swap d0 ; move.w d3,d0 */
    r->a[0] = rd32(m, a2 + 4u) + (uint32_t)((int32_t)(int16_t)d2w * 2); /* 0x047D14..0x047D1C */
    r->a[1] = rd32(m, a2 + 0x0Cu) - 0x20u + (uint32_t)((int32_t)(int16_t)d6w * 2); /* 0x047D18..0x047D20 */
    push_long(m, r, 0x00047D28u);                                  /* 0x047D24 jsr $2c68.w */
    sKk_002C68(m, r);

    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x047D28 rts */
    return 0;
}
