/* ROM 0x000A60: read 64 EEPROM words into 0x4079E8, validate header/region/config/checksums, and unpack DIP/EEPROM config via Pb_000CAC. */
#include "pb_auto.h"

int Pb_000A60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a2 = 0x004079E8u;                      /* 0x000A64 movea.l #$4079e8, a2 */
    uint32_t a3 = 0x000313A8u;                      /* 0x000A6A movea.l #$313a8, a3 */
    uint32_t a4 = 0x00000C30u;                      /* 0x000A70 movea.l #$c30, a4 */
    uint32_t d0, d1;
    uint32_t a0;
    int rc;

    r->a[7] = save_sp;                              /* 0x000A60 movem.l a2-a4, -(a7) */
    wr32(m, save_sp + 0u, r->a[2]);
    wr32(m, save_sp + 4u, r->a[3]);
    wr32(m, save_sp + 8u, r->a[4]);
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;

    push_long(m, r, a2);                            /* 0x000A76 move.l a2, -(a7) */
    push_long(m, r, 0x00000A7Eu);                   /* 0x000A78 jsr $4518.l */
    if ((rc = Pb_004518(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x000A7E addq.l #$4, a7 */

    for (uint32_t i = 0u; i < 5u; i++) {            /* 0x000A80..0x000AB4 compare 5 header bytes */
        uint8_t b = rd8(m, a2 + i);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b != rd8(m, a3 + i)) {
            /* 0x000B60 (no capture reaches it yet, not counted) */
            return Pb_000B60(m, r);
        }
    }

    d0 = (uint32_t)rd8(m, a2 + 5u);                 /* 0x000AB8..0x000ABA moveq #$0, d0 ; move.b $5(a2), d0 */
    a0 = d0;                                        /* 0x000ABE movea.l d0, a0 */
    r->d[0] = d0;
    r->a[0] = a0;
    if (a0 != (uint32_t)(int32_t)(int16_t)rd16(m, 0x001FFFFEu)) { /* 0x000AC0..0x000AC6 cmpa.w $1ffffe.l, a0 ; bne.w $b58 */
        /* 0x000B58 (no capture reaches it yet, not counted) */
        return -1;
    }

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 6u); /* 0x000ACA move.w $6(a2), d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 != rd16(m, a3 + 6u)) {         /* 0x000ACE..0x000AD2 cmp.w $6(a3), d0 ; bne.b $b50 */
        /* 0x000B50 (no capture reaches it yet, not counted) */
        return -1;
    }

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a2 + 8u); /* 0x000AD4 move.w $8(a2), d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 != rd16(m, a3 + 8u)) {         /* 0x000AD8..0x000ADC cmp.w $8(a3), d0 ; bne.b $b50 */
        /* 0x000B50 (no capture reaches it yet, not counted) */
        return -1;
    }

    d0 = (uint32_t)rd8(m, a2 + 0x12u);              /* 0x000ADE..0x000AE0 moveq #$0, d0 ; move.b $12(a2), d0 */
    d1 = (uint32_t)rd16(m, 0x00031392u);            /* 0x000AE4..0x000AE6 moveq #$0, d1 ; move.w $31392.l, d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1) {                                 /* 0x000AEC..0x000AEE cmp.l d1, d0 ; bne.b $b48 */
        /* 0x000B48 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00000B4Eu);               /* 0x000B48 jsr $ba4.l */
        if ((rc = Pb_000BA4(m, r)) < 0) return rc;
        return Pb_000B4E(m, r);
    }

    d0 = (uint32_t)rd8(m, a2 + 0x13u);              /* 0x000AF0..0x000AF2 moveq #$0, d0 ; move.b $13(a2), d0 */
    d1 = (uint32_t)rd16(m, 0x00031394u);            /* 0x000AF6..0x000AF8 moveq #$0, d1 ; move.w $31394.l, d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1) {                                 /* 0x000AFE..0x000B00 cmp.l d1, d0 ; bne.b $b48 */
        /* 0x000B48 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00000B4Eu);               /* 0x000B48 jsr $ba4.l */
        if ((rc = Pb_000BA4(m, r)) < 0) return rc;
        return Pb_000B4E(m, r);
    }

    push_long(m, r, 0x0000001Eu);                   /* 0x000B02 pea.l $1e.w */
    push_long(m, r, a2);                            /* 0x000B06 move.l a2, -(a7) */
    push_long(m, r, 0x00000B0Eu);                   /* 0x000B08 jsr $eda.l */
    if ((rc = Pb_000EDA(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x000B0E addq.l #$8, a7 */

    d1 = r->d[0];                                   /* 0x000B10 move.l d0, d1 */
    d0 = (uint32_t)rd16(m, a2 + 0x1Eu);             /* 0x000B12..0x000B14 moveq #$0, d0 ; move.w $1e(a2), d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1) {                                 /* 0x000B18..0x000B1A cmp.l d1, d0 ; bne.b $b40 */
        /* 0x000B40 (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x0000005Eu);                   /* 0x000B1C pea.l $5e.w */
    push_long(m, r, a2 + 0x20u);                    /* 0x000B20 pea.l $20(a2) */
    push_long(m, r, 0x00000B2Au);                   /* 0x000B24 jsr $eda.l */
    if ((rc = Pb_000EDA(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x000B2A addq.l #$8, a7 */

    d1 = r->d[0];                                   /* 0x000B2C move.l d0, d1 */
    d0 = (uint32_t)rd16(m, a2 + 0x7Eu);             /* 0x000B2E..0x000B30 moveq #$0, d0 ; move.w $7e(a2), d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1) {                                 /* 0x000B34..0x000B36 cmp.l d1, d0 ; beq.b $b68 */
        /* 0x000B38 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00000B3Eu);               /* 0x000B38 jsr $c28.l */
        if ((rc = Pb_000C28(m, r)) < 0) return rc;
        return Pb_000B66(m, r);                    /* 0x000B3E bra.b $b66 */
    }

    push_long(m, r, 0x00000B6Eu);                   /* 0x000B68 jsr $cac.l */
    if ((rc = Pb_000CAC(m, r)) < 0) return rc;

    r->a[2] = rd32(m, save_sp + 0u);                /* 0x000B6E movea.l (a7)+, a2 */
    r->a[3] = rd32(m, save_sp + 4u);                /* 0x000B70 movea.l (a7)+, a3 */
    r->a[4] = rd32(m, save_sp + 8u);                /* 0x000B72 movea.l (a7)+, a4 */
    r->a[7] = sp + 4u;                              /* 0x000B74 rts */
    return 0;
}
