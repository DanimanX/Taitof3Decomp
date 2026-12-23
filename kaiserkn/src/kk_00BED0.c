/* ROM 0x00BED0: step sprite position/velocity in slot A1 and enqueue sprite via 0x003E3C. */
#include "kk_auto.h"

/* ROM 0x003E3C: insert a sprite entry into the priority-sorted linked list at A5-0x168. */
static int sKk_003E3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = (uint16_t)r->d[0];
    uint16_t d4_w = (uint16_t)r->d[4];
    uint32_t a0, a1, d1;

    if (d0_w >= 0x1527u) {                                         /* 0x003E3C..0x003E40 */
        return -1;                                                 /* 0x003E1E (not counted: too many sprites, an endless loop of the game) */
    }
    if (rd8(m, a5 - 0x1E92u) != 0u) {                              /* 0x003E42..0x003E46 */
        /* 0x003E32 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }

    a1 = a5 - 0x0168u;                                             /* 0x003E48 lea.l -$168(a5),a1 */
    r->a[1] = a1;
    if (a1 >= 0x00410C9Cu) {                                       /* 0x003E4C..0x003E52 */
        return -1;                                                 /* 0x003E28 (not counted: too many sprites, an endless loop of the game) */
    }

    push_long(m, r, 0x00003F5Au);                                  /* 0x003E54 pea.l $3f5a(pc) */
    for (;;) {
        a0 = a1;                                                   /* 0x003E58 movea.l a1,a0 */
        d1 = rd32(m, a0);                                          /* 0x003E5A move.l (a0),d1 */
        if (d1 == 0u) {                                            /* 0x003E5C beq.b $3e66 */
            break;
        }
        a1 = d1;                                                   /* 0x003E5E movea.l d1,a1 */
        if ((int16_t)d4_w > (int16_t)rd16(m, a1 + 0x0Eu)) {        /* 0x003E60..0x003E64 */
            break;
        }
    }

    a1 = rd32(m, a5 - 0x0164u);                                    /* 0x003E66 movea.l -$164(a5),a1 */
    wr32(m, a0, a1);                                               /* 0x003E6A move.l a1,(a0) */
    wr32(m, a1, d1);                                               /* 0x003E6C move.l d1,(a1)+ */
    a1 += 4u;
    wr16(m, a1, (uint16_t)r->d[2]);                                /* 0x003E6E move.w d2,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                                /* 0x003E70 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                                /* 0x003E72 move.w d5,(a1)+ */
    a1 += 2u;
    wr16(m, a1, d0_w);                                             /* 0x003E74 move.w d0,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->d[4]);                                          /* 0x003E76 move.l d4,(a1)+ */
    a1 += 4u;
    wr32(m, a1, rd32(m, r->a[7]));                                 /* 0x003E78 move.l (a7)+,(a1)+ */
    r->a[7] += 4u;
    a1 += 4u;
    wr32(m, a5 - 0x0164u, a1);                                     /* 0x003E7A move.l a1,-$164(a5) */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = d1;
    r->a[7] += 4u;                                                 /* 0x003E7E rts */
    return 0;
}

int Kk_00BED0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a6 = r->a[6];
    uint16_t d0_w, d1_w, d2_w, d3_w, d4_w, d5_w;
    int rc;

    r->d[4] = 0u;                                                  /* 0x00BED0 moveq #$0,d4 */
    d4_w = 0u;
    d2_w = (uint16_t)r->d[2];
    d3_w = (uint16_t)r->d[3];
    d1_w = d2_w;                                                   /* 0x00BED2 move.w d2,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;
    if ((int16_t)d1_w < 0) {                                       /* 0x00BED4 bpl.b $beda */
        d4_w = (uint16_t)(~d4_w);                                  /* 0x00BED6 not.w d4 */
        d1_w = (uint16_t)(-d1_w);                                  /* 0x00BED8 neg.w d1 */
    }
    d1_w = (uint16_t)((int16_t)d1_w >> 2);                         /* 0x00BEDA asr.w #$2,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;
    if ((int16_t)d1_w < 0x10) {                                    /* 0x00BEDC..0x00BEE0 */
        r->d[1] = 0x10u;                                           /* 0x00BEE2 moveq #$10,d1 */
        d1_w = 0x10u;
    }
    if ((int16_t)d1_w > 0x100) {                                   /* 0x00BEE4..0x00BEE8 */
        d1_w = 0x100u;                                             /* 0x00BEEA move.w #$100,d1 */
    }
    d1_w = (uint16_t)((d1_w ^ d4_w) - d4_w);                       /* 0x00BEEE..0x00BEF0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;

    d4_w = d2_w;                                                   /* 0x00BEF2 move.w d2,d4 */
    d2_w = (uint16_t)(d2_w - d1_w);                                /* 0x00BEF4 sub.w d1,d2 */
    d4_w ^= d2_w;                                                  /* 0x00BEF6 eor.w d2,d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2_w;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4_w;

    if ((d4_w & 0x8000u) == 0u) {                                  /* 0x00BEF8 bmi.b $bf02 */
        wr16(m, a1 + 4u, d2_w);                                    /* 0x00BEFA move.w d2,$4(a1) */
        goto emit_sprite;                                          /* 0x00BEFE bra.w $bf4e */
    }

    wr8(m, a1 + 2u, (uint8_t)(rd8(m, a1 + 2u) + 1u));              /* 0x00BF02 addq.b #$1,$2(a1) */
    d2_w = 0u;                                                     /* 0x00BF06 clr.w d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2_w;
    wr16(m, a1 + 4u, d2_w);                                        /* 0x00BF08 move.w d2,$4(a1) */

    if (rd8(m, r->a[4]) != 0u || rd16(m, a6 + 0x60u) != 0u) {      /* 0x00BF0C..0x00BF14 */
        goto emit_sprite;
    }

    /* 0x00BF16..0x00BF4C (not run in this copy, not counted here: validated in another file) */
    wr8(m, a1 + 2u, (uint8_t)(rd8(m, a1 + 2u) + 1u));
    {
        uint8_t b1 = (uint8_t)(rd8(m, a1 + 1u) - 1u);
        wr8(m, a1 + 1u, b1);
        if ((b1 & 0x80u) == 0u) {
            goto emit_sprite;
        }
    }

    wr8(m, a1 + 2u, (uint8_t)(rd8(m, a1 + 2u) + 1u));
    r->d[2] = 0x10u;
    d2_w = 0x10u;
    if (((uint16_t)(d3_w - 0x0A80u) & 0x8000u) != 0u) {
        d2_w = (uint16_t)(-d2_w);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2_w;
    }

    d1_w = (uint16_t)(d2_w + 0x0B00u);
    if (d1_w >= 0x1600u) {
        d1_w = (uint16_t)(d1_w - 0x1600u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;
        wr8(m, a1 + 2u, (uint8_t)(rd8(m, a1 + 2u) + 1u));
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] - 1u);
        r->a[7] += 4u;
        return 0;
    }
    d1_w = (uint16_t)((int16_t)d2_w >> 2);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;
    d2_w = (uint16_t)(d2_w + d1_w);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2_w;
    wr16(m, a1 + 4u, d2_w);

emit_sprite:
    d0_w = (uint16_t)(int16_t)(int8_t)r->d[0];                     /* 0x00BF4E ext.w d0 */
    d0_w = (uint16_t)(d0_w + 0x133Bu);                             /* 0x00BF50 addi.w #$133b,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;

    d2_w = (uint16_t)(d2_w + d3_w);                                /* 0x00BF54 add.w d3,d2 */
    d2_w = (uint16_t)((int16_t)d2_w >> 4);                         /* 0x00BF56 asr.w #$4,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2_w;

    d3_w = rd16(m, a6 + 0x62u);                                    /* 0x00BF58 move.w $62(a6),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3_w;

    r->d[4] = 0x1000u;                                             /* 0x00BF5C..0x00BF5E */
    d5_w = 0x0300u;                                                /* 0x00BF62 move.w #$300,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5_w;

    r->a[7] -= 8u;                                                 /* 0x00BF66 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    push_long(m, r, 0x0000BF6Eu);                                  /* 0x00BF6A jsr $3e3c.w */
    rc = sKk_003E3C(m, r);
    if (rc != 0) {
        return rc;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x00BF6E movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                                                /* pop a0-a1 and 0x00BF72 rts */
    return 0;
}
