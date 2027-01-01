/* ROM 0x099F16: countdown portrait delay A4+0x2C until <0 to advance to 0x099F2C, or abort via 0x09A018 when A5+0x30E2 != 0. */
#include "pb_auto.h"

int Pb_099F16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0;
    uint16_t d0w, d1w, cnt;
    uint32_t a0;
    int rc;

    if (rd8(m, a5 + 0x30E2u) == 0u) {               /* 0x099F16..0x099F1A tst.b $30e2(a5) ; bne.w $9a018 */
        cnt = (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u); /* 0x099F1E subq.w #$1, $2c(a4) */
        wr16(m, a4 + 0x2Cu, cnt);
        if ((cnt & 0x8000u) == 0u) {                /* 0x099F22 bpl.b $99f0e */
            wr32(m, a6, 0x00099F16u);               /* 0x099F0E move.l #$99f16, (a6) */
            r->a[7] += 4u;                          /* 0x099F14 rts */
            return 0;
        }
        wr32(m, a6, 0x00099F2Cu);                   /* 0x099F24 move.l #$99f2c, (a6) */
        r->a[7] += 4u;                              /* 0x099F2A rts */
        return 0;
    }

    /* 0x09A018 */
    if (rd16(m, a4 + 0x28u) != 0u) {                /* 0x09A018..0x09A01C tst.w $28(a4) ; beq.b $9a026 */
        wr16(m, a4 + 0x08u, 0x00A0u);               /* 0x09A01E move.w #$a0, $8(a4) */
    } else {
        wr16(m, a4 + 0x08u, 0u);                    /* 0x09A026 clr.w $8(a4) */
    }

    push_long(m, r, 0x0009A030u);                   /* 0x09A02A jsr $2ee4.l */
    if ((rc = Pb_002EE4(m, r)) < 0) return rc;

    a0 = 0x0009A462u;                               /* 0x09A030 lea.l $9a462(pc), a0 */
    d0w = rd16(m, a4 + 0x28u);                      /* 0x09A034 move.w $28(a4), d0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x09A038 */
    d0w = rd16(m, a4 + 0x2Au);                      /* 0x09A03C move.w $2a(a4), d0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x09A040 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x0009A048u);                   /* 0x09A044 bsr.w $99e66 */
    if ((rc = Pb_099E66(m, r)) < 0) return rc;

    wr16(m, a4 + 0x24u, 0u);                        /* 0x09A048 clr.w $24(a4) */
    wr16(m, a4 + 0x26u, 1u);                        /* 0x09A04C move.w #$1, $26(a4) */

    d0w = rd16(m, a4 + 0x28u);                      /* 0x09A052 move.w $28(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == rd16(m, a5 + 0x30DEu)) {             /* 0x09A056..0x09A05A cmp.w $30de(a5), d0 ; beq.w $9a0c0 */
        d1w = (uint16_t)(7u + rd16(m, a4 + 0x28u)); /* 0x09A0C0..0x09A0C4 */
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, r->d[0]);                   /* 0x09A0C8 movem.l d0, -(a7) */
        d0 = rd32(m, a5 - 0x03EEu) | (1u << (d1w & 31u)); /* 0x09A0CC..0x09A0D0 */
        wr32(m, a5 - 0x03EEu, d0);                  /* 0x09A0D2 move.l d0, -$3ee(a5) */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x09A0D6 movem.l (a7)+, d0 */
        r->a[7] += 4u;
        wr32(m, a6, 0x0009A0E2u);                   /* 0x09A0DA move.l #$9a0e2, (a6) */
        r->a[7] += 4u;                              /* 0x09A0E0 rts */
        return 0;
    }

    a0 = 0x0009A53Au;                               /* 0x09A05E lea.l $9a53a(pc), a0 */
    d0w = (uint16_t)(((rd16(m, a4 + 0x2Au) << 1) + rd16(m, a4 + 0x28u)) << 1); /* 0x09A062..0x09A06C */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w)); /* 0x09A06E */
    push_long(m, r, 0x0009A078u);                   /* 0x09A072 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x09A078 lea.l $2(a7), a7 */

    a0 = 0x0009A55Au;                               /* 0x09A07C lea.l $9a55a(pc), a0 */
    d0w = rd16(m, a4 + 0x2Au);                      /* 0x09A080 move.w $2a(a4), d0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 + 0x30E0u, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2)); /* 0x09A084 */
    wr16(m, a4 + 0x2Cu, rd16(m, a5 + 0x30E0u));     /* 0x09A08A */
    wr32(m, a6, 0x0009A098u);                       /* 0x09A090 move.l #$9a098, (a6) */
    r->a[7] += 4u;                                  /* 0x09A096 rts */
    return 0;
}
