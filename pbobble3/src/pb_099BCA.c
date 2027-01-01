/* ROM 0x099BCA: draw symmetric curved sprite pair along angle A4+0x26 until > 0x80, then spawn 099CB8 pair and set bit 5 of A5-0x3EE. */
#include "pb_auto.h"

/* Local helper for Pb_08A49C allocating a slot for 0x00099CB8 (not counted here). */
static int sub_08A49C_99CB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);

    if (fn != 0x00099CB8u) {
        return Pb_08A49C(m, r);
    }

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) {
        if (rd32(m, r->a[6]) == 0u) {
            uint32_t a4 = r->a[4];
            uint32_t a6 = r->a[6];

            wr32(m, a6, fn);
            push_long(m, r, 0x0008A4C4u);

            /* 0x00099CB8..0x00099CDA (not counted here) */
            wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);
            wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);
            wr16(m, a4 + 0x0Au, 0u);
            wr16(m, a4 + 0x0Eu, 0u);
            wr32(m, a4 + 0x10u, r->d[4]);
            wr32(m, a4 + 0x14u, 0xFFFC0000u);
            wr32(m, a6, 0x00099CDCu);
            r->a[7] += 4u;
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u));
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_099BCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0, d1;
    uint16_t d0w, d1w, d2w, d3w, d7w;
    int16_t ang26;
    int rc;

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x099BCA..0x099BCE tst.b $30e2(a5) ; bne.w $99cb4 */
        goto L_099CB4;
    }

    d7w = rd16(m, a4 + 0x22u);                      /* 0x099BD2 move.w $22(a4), d7 */
    push_long(m, r, r->d[0]);                       /* 0x099BD6 movem.l d0, -(a7) */
    d0 = rd32(m, a5 - 0x03EEu);                     /* 0x099BDA move.l -$3ee(a5), d0 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099BE2 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if ((d0 & 0x08u) != 0u) {                       /* 0x099BDE..0x099BE6 btst.b #$3, d0 ; beq.b $99bec */
        d7w = 0x014Fu;                              /* 0x099BE8 move.w #$14f, d7 */
    }
    r->d[7] = set_word(r->d[7], d7w);

    d0w = rd16(m, a4 + 0x26u);                      /* 0x099BEC move.w $26(a4), d0 */
    d0w = (uint16_t)(int16_t)(int8_t)(uint8_t)d0w;  /* 0x099BF0 ext.w d0 */
    d0w = (uint16_t)(d0w + d0w);                    /* 0x099BF2 add.w d0, d0 */
    d0w = (uint16_t)(d0w + d0w);                    /* 0x099BF4 add.w d0, d0 */
    d1w = d0w;                                      /* 0x099BF6 move.w d0, d1 */
    d1w = (uint16_t)(d1w - 0x0100u);                /* 0x099BF8 subi.w #$100, d1 */
    r->a[0] = 0x0000A65Cu;                          /* 0x099BFC lea.l $a65c.l, a0 */
    d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)(int16_t)d1w); /* 0x099C02 move.l (a0, d1.w), d1 */
    d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)(int16_t)d0w); /* 0x099C06 move.l (a0, d0.w), d0 */
    d0 <<= 4;                                       /* 0x099C0A lsl.l #$4, d0 */
    d1 <<= 4;                                       /* 0x099C0C lsl.l #$4, d1 */
    d0 = (d0 >> 16) | (d0 << 16);                   /* 0x099C0E swap d0 */
    d1 = (d1 >> 16) | (d1 << 16);                   /* 0x099C10 swap d1 */
    d2w = (uint16_t)d0;                             /* 0x099C12 move.w d0, d2 */
    d3w = (uint16_t)d1;                             /* 0x099C14 move.w d1, d3 */
    d0w = (uint16_t)((uint16_t)d0 + 0x0090u);       /* 0x099C16 addi.w #$90, d0 */
    d1w = (uint16_t)((uint16_t)d1 + 0x0064u);       /* 0x099C1A addi.w #$64, d1 */
    r->d[0] = set_word(d0, d0w);
    r->d[1] = set_word(d1, d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, 0x0000u);                       /* 0x099C1E move.w #$0, -(a7) */
    push_word(m, r, d7w);                           /* 0x099C22 move.w d7, -(a7) */
    push_word(m, r, d1w);                           /* 0x099C24 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x099C26 move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x099C28 move.w #$0, -(a7) */
    push_long(m, r, 0x0002319Cu);                   /* 0x099C2C move.l #$2319c, -(a7) */
    push_long(m, r, 0x00099C38u);                   /* 0x099C32 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x099C38 lea.l $e(a7), a7 */

    d2w = (uint16_t)(-(int16_t)d2w);                /* 0x099C3C neg.w d2 */
    d3w = (uint16_t)(-(int16_t)d3w);                /* 0x099C3E neg.w d3 */
    d2w = (uint16_t)(d2w + 0x0090u);                /* 0x099C40 addi.w #$90, d2 */
    d3w = (uint16_t)(d3w + 0x0064u);                /* 0x099C44 addi.w #$64, d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, 0x0000u);                       /* 0x099C48 move.w #$0, -(a7) */
    push_word(m, r, d7w);                           /* 0x099C4C move.w d7, -(a7) */
    push_word(m, r, d3w);                           /* 0x099C4E move.w d3, -(a7) */
    push_word(m, r, d2w);                           /* 0x099C50 move.w d2, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x099C52 move.w #$0, -(a7) */
    push_long(m, r, 0x0002319Cu);                   /* 0x099C56 move.l #$2319c, -(a7) */
    push_long(m, r, 0x00099C62u);                   /* 0x099C5C jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x099C62 lea.l $e(a7), a7 */

    ang26 = (int16_t)(rd16(m, a4 + 0x26u) + 8u);    /* 0x099C66 addq.w #$8, $26(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)ang26);
    if (ang26 <= 0x0080) {                          /* 0x099C6A..0x099C70 cmpi.w #$80, $26(a4) ; ble.w $99bc2 */
        wr32(m, a6, 0x00099BCAu);
        r->a[7] += 4u;
        return 0;
    }

    r->d[4] = 0xFFFE8000u;                          /* 0x099C74 move.l #$fffe8000, d4 */
    push_long(m, r, 0x00099CB8u);                   /* 0x099C7A move.l #$99cb8, -(a7) */
    push_long(m, r, 0x00099C86u);                   /* 0x099C80 jsr $8a49c.l */
    if ((rc = sub_08A49C_99CB8(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x099C86 addq.w #$4, a7 */

    r->d[0] = set_word(r->d[0], d2w);               /* 0x099C88 move.w d2, d0 */
    r->d[1] = set_word(r->d[1], d3w);               /* 0x099C8A move.w d3, d1 */
    r->d[4] = 0x00018000u;                          /* 0x099C8C move.l #$18000, d4 */
    push_long(m, r, 0x00099CB8u);                   /* 0x099C92 move.l #$99cb8, -(a7) */
    push_long(m, r, 0x00099C9Eu);                   /* 0x099C98 jsr $8a49c.l */
    if ((rc = sub_08A49C_99CB8(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x099C9E addq.w #$4, a7 */

    push_long(m, r, r->d[0]);                       /* 0x099CA0 movem.l d0, -(a7) */
    d0 = rd32(m, a5 - 0x03EEu);                     /* 0x099CA4 move.l -$3ee(a5), d0 */
    d0 |= 0x00000020u;                              /* 0x099CA8 bset.b #$5, d0 */
    wr32(m, a5 - 0x03EEu, d0);                      /* 0x099CAC move.l d0, -$3ee(a5) */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099CB0 movem.l (a7)+, d0 */
    r->a[7] += 4u;

L_099CB4:
    wr32(m, a6, 0u);                                /* 0x099CB4 clr.l (a6) */
    r->a[7] += 4u;                                  /* 0x099CB6 rts */
    return 0;
}
