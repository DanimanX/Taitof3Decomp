/* ROM 0x099F2C: slide portrait object A4 horizontally to 0xA0 (side!=0) or 0 (side==0), draw sprites via 0x099E0E, and advance to 0x099FBE or abort to 0x09A018. */
#include "pb_auto.h"

/* ROM 0x099E0E: draw all sprite entries in active frame list A4+4->+4 via Pb_002A70. */
static int sub_099E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 4u);                 /* 0x099E0E movea.l $4(a4), a0 */
    uint16_t d0w = rd16(m, a4 + 0x20u);             /* 0x099E16 move.w $20(a4), d0 */

    a0 = rd32(m, a0 + 4u);                          /* 0x099E12 movea.l $4(a0), a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);

    for (;;) {
        uint32_t d1 = rd32(m, r->a[0]);             /* 0x099E1A move.l (a0)+, d1 */
        uint16_t d2w, d3w, d4w, d5w;

        r->a[0] += 4u;
        r->d[1] = d1;
        if (d1 == 0u) {                             /* 0x099E1C beq.b $99e64 */
            break;
        }

        d2w = rd16(m, r->a[0]);                     /* 0x099E1E move.w (a0)+, d2 */
        d3w = rd16(m, r->a[0] + 2u);                /* 0x099E20 move.w (a0)+, d3 */
        d4w = rd16(m, r->a[0] + 4u);                /* 0x099E22 move.w (a0)+, d4 */
        d5w = rd16(m, r->a[0] + 6u);                /* 0x099E24 move.w (a0)+, d5 */
        r->a[0] += 8u;

        d5w ^= (uint16_t)r->d[0];                   /* 0x099E26 eor.w d0, d5 */
        if (d5w != 0u) {                            /* 0x099E28..0x099E2A tst.w d5 ; beq.b $99e3e */
            uint8_t d6b = (uint8_t)(1u + rd8(m, d1 + 1u)); /* 0x099E2C..0x099E30 */
            uint16_t d6w = (uint16_t)((uint16_t)d6b << 4); /* 0x099E34 lsl.w #$4, d6 */
            r->a[1] = d1;
            r->d[6] = set_word((r->d[6] & 0xFFFFFF00u) | d6b, d6w);
            d2w = (uint16_t)(d2w + d6w);            /* 0x099E36 add.w d6, d2 */
            d2w = (uint16_t)(-(int16_t)d2w);        /* 0x099E38 neg.w d2 */
            d2w = (uint16_t)(d2w + 0x00A0u);        /* 0x099E3A addi.w #$a0, d2 */
        }

        d2w = (uint16_t)(d2w + rd16(m, a4 + 0x08u)); /* 0x099E3E add.w $8(a4), d2 */
        d3w = (uint16_t)(d3w + rd16(m, a4 + 0x0Cu)); /* 0x099E42 add.w $c(a4), d3 */
        d4w = (uint16_t)(d4w + rd16(m, a4 + 0x22u)); /* 0x099E46 add.w $22(a4), d4 */

        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);

        push_word(m, r, d5w);                       /* 0x099E4A move.w d5, -(a7) */
        push_word(m, r, d4w);                       /* 0x099E4C move.w d4, -(a7) */
        push_word(m, r, d3w);                       /* 0x099E4E move.w d3, -(a7) */
        push_word(m, r, d2w);                       /* 0x099E50 move.w d2, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x099E52 move.w #$0, -(a7) */
        push_long(m, r, d1);                        /* 0x099E56 move.l d1, -(a7) */
        push_long(m, r, 0x00099E5Eu);               /* 0x099E58 jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) {
            return -1;
        }
        r->a[7] += 0x0Eu;                           /* 0x099E5E lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x099E64 rts */
    return 0;
}

int Pb_099F2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0;
    uint16_t d0w, d1w;
    uint32_t a0;
    int rc;

    r->d[1] = 0u;                                   /* 0x099F2C moveq #$0, d1 */
    if (rd16(m, a4 + 0x28u) != 0u) {                /* 0x099F2E..0x099F32 tst.w $28(a4) ; beq.b $99f56 */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + 0x00020000u); /* 0x099F34 addi.l #$20000, $10(a4) */
        d0 = rd32(m, a4 + 0x10u);                   /* 0x099F3C move.l $10(a4), d0 */
        r->d[0] = d0;
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x099F40 add.l d0, $8(a4) */
        if ((int16_t)rd16(m, a4 + 0x08u) >= 0x00A0) { /* 0x099F44..0x099F4A cmpi.w #$a0, $8(a4) ; blt.b $99f72 */
            wr16(m, a4 + 0x08u, 0x00A0u);           /* 0x099F4C move.w #$a0, $8(a4) */
            r->d[1] = 1u;                           /* 0x099F52 moveq #$1, d1 */
        }
    } else {
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + 0xFFFE0000u); /* 0x099F56 addi.l #$fffe0000, $10(a4) */
        d0 = rd32(m, a4 + 0x10u);                   /* 0x099F5E move.l $10(a4), d0 */
        r->d[0] = d0;
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x099F62 add.l d0, $8(a4) */
        if ((int16_t)rd16(m, a4 + 0x08u) <= 0) {    /* 0x099F66..0x099F6A tst.w $8(a4) ; bgt.b $99f72 */
            wr16(m, a4 + 0x08u, 0u);                /* 0x099F6C clr.w $8(a4) */
            r->d[1] = 1u;                           /* 0x099F70 moveq #$1, d1 */
        }
    }

    push_long(m, r, r->d[1]);                       /* 0x099F72 movem.l d1, -(a7) */
    push_long(m, r, 0x00099F7Au);                   /* 0x099F76 bsr.w $99e0e */
    if (sub_099E0E(m, r) < 0) {
        return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                     /* 0x099F7A movem.l (a7)+, d1 */
    r->a[7] += 4u;

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x099F7E..0x099F82 tst.b $30e2(a5) ; bne.w $9a018 */
        if (rd16(m, a4 + 0x28u) != 0u) {            /* 0x09A018..0x09A01C tst.w $28(a4) ; beq.b $9a026 */
            wr16(m, a4 + 0x08u, 0x00A0u);           /* 0x09A01E move.w #$a0, $8(a4) */
        } else {
            wr16(m, a4 + 0x08u, 0u);                /* 0x09A026 clr.w $8(a4) */
        }

        push_long(m, r, 0x0009A030u);               /* 0x09A02A jsr $2ee4.l */
        if ((rc = Pb_002EE4(m, r)) < 0) return rc;

        a0 = 0x0009A462u;                           /* 0x09A030 lea.l $9a462(pc), a0 */
        d0w = rd16(m, a4 + 0x28u);                  /* 0x09A034 move.w $28(a4), d0 */
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x09A038 */
        d0w = rd16(m, a4 + 0x2Au);                  /* 0x09A03C move.w $2a(a4), d0 */
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x09A040 */
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0w);

        push_long(m, r, 0x0009A048u);               /* 0x09A044 bsr.w $99e66 */
        if ((rc = Pb_099E66(m, r)) < 0) return rc;

        wr16(m, a4 + 0x24u, 0u);                    /* 0x09A048 clr.w $24(a4) */
        wr16(m, a4 + 0x26u, 1u);                    /* 0x09A04C move.w #$1, $26(a4) */

        d0w = rd16(m, a4 + 0x28u);                  /* 0x09A052 move.w $28(a4), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a5 + 0x30DEu)) {         /* 0x09A056..0x09A05A cmp.w $30de(a5), d0 ; beq.w $9a0c0 */
            d1w = (uint16_t)(7u + rd16(m, a4 + 0x28u)); /* 0x09A0C0..0x09A0C4 */
            r->d[1] = set_word(r->d[1], d1w);
            push_long(m, r, r->d[0]);               /* 0x09A0C8 movem.l d0, -(a7) */
            d0 = rd32(m, a5 - 0x03EEu) | (1u << (d1w & 31u)); /* 0x09A0CC..0x09A0D0 */
            wr32(m, a5 - 0x03EEu, d0);              /* 0x09A0D2 move.l d0, -$3ee(a5) */
            r->d[0] = rd32(m, r->a[7]);             /* 0x09A0D6 movem.l (a7)+, d0 */
            r->a[7] += 4u;
            wr32(m, a6, 0x0009A0E2u);               /* 0x09A0DA move.l #$9a0e2, (a6) */
            r->a[7] += 4u;                          /* 0x09A0E0 rts */
            return 0;
        }

        a0 = 0x0009A53Au;                           /* 0x09A05E lea.l $9a53a(pc), a0 */
        d0w = (uint16_t)(((rd16(m, a4 + 0x2Au) << 1) + rd16(m, a4 + 0x28u)) << 1); /* 0x09A062..0x09A06C */
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w)); /* 0x09A06E */
        push_long(m, r, 0x0009A078u);               /* 0x09A072 jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x09A078 lea.l $2(a7), a7 */

        a0 = 0x0009A55Au;                           /* 0x09A07C lea.l $9a55a(pc), a0 */
        d0w = rd16(m, a4 + 0x2Au);                  /* 0x09A080 move.w $2a(a4), d0 */
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a5 + 0x30E0u, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2)); /* 0x09A084 */
        wr16(m, a4 + 0x2Cu, rd16(m, a5 + 0x30E0u)); /* 0x09A08A */
        wr32(m, a6, 0x0009A098u);                   /* 0x09A090 move.l #$9a098, (a6) */
        r->a[7] += 4u;                              /* 0x09A096 rts */
        return 0;
    }

    if ((uint16_t)r->d[1] == 0u) {                  /* 0x099F86..0x099F88 tst.w d1 ; beq.b $99f24 */
        wr32(m, a6, 0x00099F2Cu);                   /* 0x099F24 move.l #$99f2c, (a6) */
        r->a[7] += 4u;                              /* 0x099F2A rts */
        return 0;
    }

    d1w = (uint16_t)(1u + rd16(m, a4 + 0x28u));     /* 0x099F8A..0x099F8E move.w #$1, d1 ; add.w $28(a4), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, r->d[0]);                       /* 0x099F92 movem.l d0, -(a7) */
    d0 = rd32(m, a5 - 0x03EEu) | (1u << (d1w & 31u)); /* 0x099F96..0x099F9A */
    wr32(m, a5 - 0x03EEu, d0);                      /* 0x099F9C move.l d0, -$3ee(a5) */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099FA0 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a4 + 0x10u, 0u);                        /* 0x099FA4 clr.l $10(a4) */
    push_word(m, r, 0x001Cu);                       /* 0x099FA8 move.w #$1c, -(a7) */
    push_long(m, r, 0x00099FB2u);                   /* 0x099FAC jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x099FB2 lea.l $2(a7), a7 */
    wr32(m, a6, 0x00099FBEu);                       /* 0x099FB6 move.l #$99fbe, (a6) */
    r->a[7] += 4u;                                  /* 0x099FBC rts */
    return 0;
}
