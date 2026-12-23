/* ROM 0x00BF2E: scale entry offset in D2, clamp to [-0xB00, 0xB00), and enqueue sprite via 0x003E3C. */
#include "kk_auto.h"

/* ROM 0x003E3C: insert a draw-list entry (sorted by D4.w) into the linked list at A5-0x168. */
static int sKk_003E3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d4 = r->d[4];
    uint32_t a0, a1;
    uint32_t d1;

    if ((uint16_t)d0 >= 0x1527u)                                   /* 0x003E3C cmpi.w #$1527,d0 ; 0x003E40 bcc.b $3e1e */
        return -1;                                                 /* 0x003E1E error code 0xC540 and hang (not counted: too many sprites, an endless loop of the game) */

    if (rd8(m, a5 - 0x1E92u) != 0u) {                              /* 0x003E42 tst.b -$1e92(a5) ; 0x003E46 bne.b $3e32 */
        /* 0x003E32 */
        r->a[7] += 4u;                                             /* 0x003E32 rts */
        return 0;
    }

    a1 = a5 - 0x0168u;                                             /* 0x003E48 lea.l -$168(a5),a1 */
    if (a1 >= 0x00410C9Cu)                                         /* 0x003E4C cmpa.l #$410c9c,a1 ; 0x003E52 bcc.b $3e28 */
        return -1;                                                 /* 0x003E28 error code 0xC541 and hang (not counted: too many sprites, an endless loop of the game) */

    push_long(m, r, 0x00003F5Au);                                  /* 0x003E54 pea.l $3f5a(pc) */

    do {                                                           /* 0x003E58..0x003E64 */
        a0 = a1;                                                   /* 0x003E58 movea.l a1,a0 */
        d1 = rd32(m, a0);                                          /* 0x003E5A move.l (a0),d1 */
        if (d1 == 0u)                                              /* 0x003E5C beq.b $3e66 */
            break;
        a1 = d1;                                                   /* 0x003E5E movea.l d1,a1 */
    } while ((int16_t)d4 <= (int16_t)rd16(m, a1 + 0x0Eu));         /* 0x003E60 cmp.w $e(a1),d4 ; 0x003E64 ble.b $3e58 */

    a1 = rd32(m, a5 - 0x0164u);                                    /* 0x003E66 movea.l -$164(a5),a1 */
    wr32(m, a0, a1);                                               /* 0x003E6A move.l a1,(a0) */
    wr32(m, a1, d1); a1 += 4u;                                     /* 0x003E6C move.l d1,(a1)+ */
    wr16(m, a1, (uint16_t)r->d[2]); a1 += 2u;                      /* 0x003E6E move.w d2,(a1)+ */
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;                      /* 0x003E70 move.w d3,(a1)+ */
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;                      /* 0x003E72 move.w d5,(a1)+ */
    wr16(m, a1, (uint16_t)d0); a1 += 2u;                           /* 0x003E74 move.w d0,(a1)+ */
    wr32(m, a1, d4); a1 += 4u;                                     /* 0x003E76 move.l d4,(a1)+ */
    wr32(m, a1, rd32(m, r->a[7])); a1 += 4u; r->a[7] += 4u;        /* 0x003E78 move.l (a7)+,(a1)+ */
    wr32(m, a5 - 0x0164u, a1);                                     /* 0x003E7A move.l a1,-$164(a5) */

    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x003E7E rts */
    return 0;
}

int Kk_00BF2E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1_w, d2_w, d0_w, d3_w;

    d2_w = (uint16_t)r->d[2];                                      /* 0x00BF2E move.w d2,d1 */
    d1_w = (uint16_t)(d2_w + 0x0B00u);                             /* 0x00BF30 addi.w #$b00,d1 */
    if (d1_w >= 0x1600u) {                                         /* 0x00BF34 subi.w #$1600,d1 ; 0x00BF38 bcc.b $bf46 */
        /* 0x00BF46 */
        r->d[1] = set_word(r->d[1], (uint16_t)(d1_w - 0x1600u));
        wr8(m, r->a[1] + 2u, (uint8_t)(rd8(m, r->a[1] + 2u) + 1u)); /* 0x00BF46 addq.b #$1,$2(a1) */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));     /* 0x00BF4A subq.w #$1,d6 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x00BF4C rts */
        return 0;
    }

    d1_w = (uint16_t)((int16_t)d2_w >> 2);                         /* 0x00BF3A..0x00BF3C move.w d2,d1 ; asr.w #$2,d1 */
    r->d[1] = set_word(r->d[1], d1_w);
    d2_w = (uint16_t)(d2_w + d1_w);                                /* 0x00BF3E add.w d1,d2 */
    wr16(m, r->a[1] + 4u, d2_w);                                   /* 0x00BF40 move.w d2,$4(a1) ; 0x00BF44 bra.b $bf4e */

    d0_w = (uint16_t)((int16_t)(int8_t)r->d[0] + 0x133Bu);         /* 0x00BF4E..0x00BF50 ext.w d0 ; addi.w #$133b,d0 */
    r->d[0] = set_word(r->d[0], d0_w);
    d2_w = (uint16_t)((int16_t)(uint16_t)(d2_w + (uint16_t)r->d[3]) >> 4); /* 0x00BF54..0x00BF56 add.w d3,d2 ; asr.w #$4,d2 */
    r->d[2] = set_word(r->d[2], d2_w);
    d3_w = rd16(m, r->a[6] + 0x62u);                               /* 0x00BF58 move.w $62(a6),d3 */
    r->d[3] = set_word(r->d[3], d3_w);
    r->d[4] = 0x00001000u;                                         /* 0x00BF5C..0x00BF5E moveq #0,d4 ; move.w #$1000,d4 */
    r->d[5] = set_word(r->d[5], 0x0300u);                          /* 0x00BF62 move.w #$300,d5 */

    r->a[7] -= 8u;                                                 /* 0x00BF66 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    push_long(m, r, 0x0000BF6Eu);                                  /* 0x00BF6A jsr $3e3c.w */
    if (sKk_003E3C(m, r) < 0)
        return -1;

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x00BF6E movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x00BF72 rts */
    return 0;
}
