/* ROM 0x063CBA: initialize boss/object state, advance Z/Y position, submit multi-part 3D sprites, shield (0x063FC0), and curtains (0x06403E). */
#include "gl_auto.h"

int Gl_063CBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint16_t d6, d7;

    wr32(m, a4 + 0x68u, 0x00005000u);                    /* 0x063CBA move.l #$5000, $68(a4) */
    wr32(m, a4 + 0x6Cu, 0x00003000u);                    /* 0x063CC2 move.l #$3000, $6c(a4) */

    r->a[0] = 0x00063C7Eu;                               /* 0x063CCA lea.l $63c7e(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x6C04u);                /* 0x063CCE move.w #$6c04, d0 */
    r->d[1] = 0x0000000Eu;                               /* 0x063CD2 moveq #$e, d1 */
    push_long(m, r, 0x00063CDAu);                        /* 0x063CD4 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->a[0] = 0x00063C9Cu;                               /* 0x063CDA lea.l $63c9c(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x6C44u);                /* 0x063CDE move.w #$6c44, d0 */
    r->d[1] = 0x0000000Eu;                               /* 0x063CE2 moveq #$e, d1 */
    push_long(m, r, 0x00063CEAu);                        /* 0x063CE4 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x46u, 0x00B0u);                        /* 0x063CEA move.w #$b0, $46(a4) */
    wr32(m, a4 + 0x10u, 0x00014000u);                    /* 0x063CF0 move.l #$14000, $10(a4) */
    wr32(m, a4 + 0x0Cu, 0xFFFF2000u);                    /* 0x063CF8 move.l #$ffff2000, $c(a4) */
    wr32(m, a4 + 0x08u, 0u);                             /* 0x063D00 clr.l $8(a4) */
    wr16(m, a4 + 0x26u, 0xFF40u);                        /* 0x063D04 move.w #$ff40, $26(a4) */
    r->d[0] = 0u;                                        /* 0x063D0A moveq #$0, d0 */
    wr32(m, a4 + 0x18u, 0u);                             /* 0x063D0C move.l d0, $18(a4) */
    wr32(m, a4 + 0x20u, 0u);                             /* 0x063D10 move.l d0, $20(a4) */
    wr32(m, a4 + 0x66u, 0u);                             /* 0x063D14 move.l d0, $66(a4) */
    wr16(m, a4 + 0x60u, 0u);                             /* 0x063D18 move.w d0, $60(a4) */
    wr32(m, a4 + 0x1Cu, 0x00000100u);                    /* 0x063D1C move.l #$100, $1c(a4) */
    wr32(m, a4 + 0x04u, 0x00063D2Cu);                    /* 0x063D24 move.l #$63d2c, $4(a4) */

    if ((int32_t)(rd32(m, a5 - 0x2964u) - 0x000CE000u) >= 0) { /* 0x063D2C..0x063D34 */
        /* 0x063D36..0x063D38 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    if ((int32_t)(rd32(m, a4 + 0x0Cu) - 0xFFFFD800u) >= 0 &&  /* 0x063D3A..0x063D42 */
        (int32_t)(rd32(m, a4 + 0x0Cu) - 0x00005700u) < 0) {   /* 0x063D44..0x063D4C */
        /* 0x063D4E..0x063D54 (no capture reaches it yet, not counted) */
        int32_t vy = (int32_t)rd32(m, a4 + 0x1Cu);
        if (vy > 0)
            wr32(m, a4 + 0x1Cu, (uint32_t)(vy - 1));
    }

    if ((int32_t)(rd32(m, a4 + 0x0Cu) - 0x00005700u) < 0) {   /* 0x063D44..0x063D4C */
        uint32_t y = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x1Cu); /* 0x063D58..0x063D5C */
        wr32(m, a4 + 0x0Cu, y);
        if ((int32_t)(y - 0x00005700u) >= 0)             /* 0x063D60..0x063D68 */
            wr32(m, a4 + 0x0Cu, 0x00005700u);            /* 0x063D6A */
    }

    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x063D72 addq.w #1, $60(a4) */

    /* 0x063D76..0x063DBE: left part (X - 0x1800) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    d0 = rd32(m, a4 + 0x08u) + 0xFFFFE800u;
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x0Bu);
    d1 = rd32(m, a4 + 0x0Cu) + 0x00000700u;
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a4 + 0x0Fu);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[5] = 8u;
    r->a[0] = 0x000C2D34u;
    r->d[2] = rd32(m, a4 + 0x10u) - 0x00000200u;
    push_long(m, r, 0x00063DBEu);
    if (Gl_029BD8(m, r) < 0)
        return -1;

    /* 0x063DBE..0x063E02: right part (X + 0x1800) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    d0 = rd32(m, a4 + 0x08u) + 0x00001800u;
    d1 = rd32(m, a4 + 0x0Cu) + 0x00000700u;
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x0Bu);
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a4 + 0x0Fu);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[5] = 8u;
    r->a[0] = 0x000C2D34u;
    r->d[2] = rd32(m, a4 + 0x10u) - 0x00000200u;
    push_long(m, r, 0x00063E02u);
    if (Gl_029BD8(m, r) < 0)
        return -1;

    /* 0x063E02..0x063E52: core projection and sprite */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[5] = 0u;
    r->a[0] = 0x000C2BACu;
    push_long(m, r, 0x00063E20u);
    if (Gl_029B14(m, r) < 0)
        return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] & 0x00FFu));
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));
    r->d[5] = 0u;
    r->a[0] = 0x000C2BACu;
    push_long(m, r, 0x00063E52u);
    if (Gl_02BBD0(m, r) < 0)
        return -1;

    /* 0x063E52..0x063EE2: upper layers 0xC2C62 and 0xC2C68 */
    for (unsigned i = 0; i < 2u; i++) {
        uint32_t addr = (i == 0u) ? 0x000C2C62u : 0x000C2C68u;
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        r->d[5] = 0u;
        r->a[0] = addr;
        r->d[2] = rd32(m, a4 + 0x10u) + 0x00000100u;
        push_long(m, r, (i == 0u) ? 0x00063E76u : 0x00063EBEu);
        if (Gl_029AB2(m, r) < 0)
            return -1;

        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        r->d[5] = 0u;
        r->a[0] = addr;
        r->d[2] = rd32(m, a4 + 0x10u) + 0x00000100u;
        push_long(m, r, (i == 0u) ? 0x00063E9Au : 0x00063EE2u);
        if (Gl_02BB74(m, r) < 0)
            return -1;
    }

    /* 0x063EE2..0x063F2A: base layer 0xC30A6 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) - 0x00000100u;
    r->d[3] = set_word(r->d[3], 0x00B0u);
    r->d[5] = 0u;
    r->a[0] = 0x000C30A6u;
    push_long(m, r, 0x00063F06u);
    if (Gl_029B76(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], 0x00B0u);
    r->d[5] = 0u;
    r->a[0] = 0x000C30A6u;
    push_long(m, r, 0x00063F2Au);
    if (Gl_02BC2C(m, r) < 0)
        return -1;

    push_long(m, r, 0x00063F2Eu);                        /* 0x063F2A jsr $64194(pc) */
    if (Gl_064194(m, r) < 0)
        return -1;

    d7 = 7u;                                             /* 0x063F2E moveq #$7, d7 */
    d6 = 0u;                                             /* 0x063F30 moveq #$0, d6 */
    r->d[7] = 7u;
    r->d[6] = 0u;

    for (;;) {
        d6 = (uint16_t)(d6 + 1u);                        /* 0x063F32 addq.w #1, d6 */
        r->d[6] = set_word(r->d[6], d6);

        d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x6Cu) >> 3); /* 0x063F34..0x063F38 */
        d0 = (uint32_t)(uint16_t)d0 * (uint32_t)d6;      /* 0x063F3A mulu.w d6, d0 */
        d0 += rd32(m, a4 + 0x10u) + 0x00000100u;         /* 0x063F3C..0x063F40 */
        d2 = d0;                                         /* 0x063F46 */
        wr32(m, a4 + 0xBCu, d0);                         /* 0x063F48 */

        d1 = rd32(m, a4 + 0x0Cu) - 0x00001040u;          /* 0x063F4C..0x063F50 */
        d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x68u) >> 3); /* 0x063F56..0x063F5A */
        d0 = (uint32_t)(uint16_t)d0 * (uint32_t)d6;      /* 0x063F5C mulu.w d6, d0 */
        d1 -= d0;                                        /* 0x063F5E */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a4 + 0x0Fu);    /* 0x063F60 */
        wr32(m, a4 + 0xB8u, d1);                         /* 0x063F64 */

        d0 = rd32(m, a4 + 0x08u) & 0xFFFFFF00u;          /* 0x063F68..0x063F6C */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;

        if (d7 == 0u) {                                  /* 0x063F6E..0x063F70 tst.w d7 ; bne */
            push_long(m, r, 0x00063FB8u);                /* 0x063F72 jsr $63fc0(pc) */
            if (Gl_063FC0(m, r) < 0)
                return -1;
            d6 = (uint16_t)r->d[6];
            d7 = (uint16_t)r->d[7];
        } else {
            r->d[3] = set_word(r->d[3], 0x00B0u);        /* 0x063F7A */
            r->a[0] = 0x000C30A0u;                       /* 0x063F7E */
            push_long(m, r, r->d[7]);                    /* 0x063F84 movem.l d6-d7, -(a7) */
            push_long(m, r, r->d[6]);
            push_long(m, r, 0x00063F8Eu);                /* 0x063F88 jsr $29ab2.l */
            if (Gl_029AB2(m, r) < 0)
                return -1;
            r->d[6] = rd32(m, r->a[7] + 0u);             /* 0x063F8E movem.l (a7)+, d6-d7 */
            r->d[7] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            r->d[0] = rd32(m, a4 + 0x08u);               /* 0x063F92 */
            r->d[1] = rd32(m, a4 + 0xB8u);               /* 0x063F96 */
            r->d[2] = rd32(m, a4 + 0xBCu);               /* 0x063F9A */
            r->d[3] = set_word(r->d[3], 0x00B0u);        /* 0x063F9E */
            r->a[0] = 0x000C30A0u;                       /* 0x063FA2 */
            r->d[5] = 0u;                                /* 0x063FA8 */
            push_long(m, r, r->d[7]);                    /* 0x063FAA movem.l d6-d7, -(a7) */
            push_long(m, r, r->d[6]);
            push_long(m, r, 0x00063FB4u);                /* 0x063FAE jsr $2bb74.l */
            if (Gl_02BB74(m, r) < 0)
                return -1;
            r->d[6] = rd32(m, r->a[7] + 0u);             /* 0x063FB4 movem.l (a7)+, d6-d7 */
            r->d[7] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            d6 = (uint16_t)r->d[6];
            d7 = (uint16_t)r->d[7];
        }

        d7 = (uint16_t)(d7 - 1u);                        /* 0x063FB8 dbra d7, $63f32 */
        r->d[7] = set_word(r->d[7], d7);
        if (d7 == 0xFFFFu)
            break;
    }

    return Gl_06403E(m, r);                              /* 0x063FBC jmp $6403e(pc) */
}
