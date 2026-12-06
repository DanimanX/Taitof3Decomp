/* ROM 0x0AE27C: step bonus tally rows: every 0x14 ticks copy entries from
 * Fixed (stack pass 2): jsr 0x045B5C returns to 0x0AE32C; 0x005FE6 movem frame written/popped.
 * A5+0x6B28[idx*4] into *(A4+0x2C); after 4 rows award *A5+0x6B94 to active
 * players via 0x005FE6, play sound 0xA3 via 0x045B5C, and advance to state
 * 0x4D (for an active round winner) or 0x4E. */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    push_movem(m, r, 0x0003u);                 /* Whalefix: 0x005FE6 movem.l d0-d1,-(a7) */

    if (rd8(m, a5 - 0x326Bu) != 2u)            /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u); /* 0x005FF2 */
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u); /* 0x005FF6-0x005FFC */
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))   /* 0x006000 cmpi.l ; bmi */
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);         /* 0x00600E */
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u) /* 0x006014 cmp.l ; bmi */
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {          /* 0x00601A bne */
        d2 = rd16(m, a5 + 0x242u + p * 2u);    /* 0x00601C */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u) /* 0x006022 cmp.w ; bmi */
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);                  /* 0x006028 */
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u)); /* 0x00602C */
out:
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x006034 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                             /* 0x006038 rts */
}

int Bb_0AE27C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t t = rd8(m, a4 + 0x26u);
    uint16_t d1, d2, d0;
    uint32_t a1, d4;

    wr8(m, a4 + 0x26u, (uint8_t)(t - 1u));      /* 0x0AE27C subq.b #1,$26(a4) */
    if (t != 0u) {                              /* 0x0AE280 bcs.b $ae284 */
        r->a[7] += 4u;                          /* 0x0AE282 rts */
        return 0;
    }
    wr8(m, a4 + 0x26u, 0x14u);                  /* 0x0AE284 move.b #$14,$26(a4) */
    d1 = rd16(m, a4 + 0x28u) & 0xFFu;           /* 0x0AE28A-0x0AE28E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = rd8(m, 0x000AE2CAu + d1);              /* 0x0AE292-0x0AE296 */
    for (;;) {                                  /* 0x0AE29A..0x0AE2B8 dbra d2 */
        d0 = rd8(m, a4 + 0x27u) & 0x1Fu;        /* 0x0AE29A-0x0AE29E */
        a1 = rd32(m, a4 + 0x2Cu);               /* 0x0AE2A2 */
        wr32(m, a1, rd32(m, a5 + 0x6B28u + (uint32_t)d0 * 4u)); /* 0x0AE2A6 */
        wr32(m, a4 + 0x2Cu, a1 + 0x0Au);        /* 0x0AE2AC */
        wr8(m, a4 + 0x27u, (uint8_t)(rd8(m, a4 + 0x27u) + 1u)); /* 0x0AE2B4 */
        d2 = (uint16_t)(d2 - 1u);
        if (d2 == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
    r->a[1] = a1;
    wr16(m, a4 + 0x28u, (uint16_t)(rd16(m, a4 + 0x28u) + 1u)); /* 0x0AE2BC */
    if ((int16_t)rd16(m, a4 + 0x28u) < 4) {     /* 0x0AE2C0 cmpi.w #4,$28(a4) ; bge */
        r->a[7] += 4u;                          /* 0x0AE2C8 rts */
        return 0;
    }
    for (d0 = 1u; ; d0 = (uint16_t)(d0 - 1u)) { /* 0x0AE2EC-0x0AE30A dbra d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (rd8(m, a5 - 0x3280u + (int16_t)d0) == 2u) { /* 0x0AE2F0 */
            push_word(m, r, d0);                /* 0x0AE2FA */
            push_long(m, r, rd32(m, a5 + 0x6B94u)); /* 0x0AE2FC */
            push_long(m, r, 0x000AE306u);       /* 0x0AE300 jsr $5fe6 */
            h_005FE6(m, r);
            r->a[7] += 6u;                      /* 0x0AE306 */
        }
        if (d0 == 0u)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    wr32(m, a4 + 0x28u, 0u);                    /* 0x0AE30E clr.l $28(a4) */
    if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0AE312-0x0AE31E */
        wr16(m, a5 + 0x20C8u, 0x00A3u);         /* 0x0AE320 */
        push_long(m, r, 0x000AE32Cu);           /* Whalefix: jsr $45b5c (6 bytes) returns to 0x0AE32C */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }
    for (;;) {
        wr16(m, a4 + 0x26u, 0x1400u);           /* 0x0AE32C */
        d4 = (uint32_t)(rd8(m, a4 + 0x29u) & 1u); /* 0x0AE332-0x0AE336 */
        r->d[4] = d4;
        if (rd8(m, a5 + 0x6CB4u + d4) == 2u) {  /* 0x0AE33C cmpi.b #2,$6cb4(a5,d4.w) */
            d4 = rd16(m, 0x000AE198u + d4 * 2u); /* 0x0AE348 */
            r->d[4] = d4;
            a1 = a5 - 0x107Au + d4;             /* 0x0AE34E-0x0AE352 */
            r->a[1] = a1;
            wr32(m, a4 + 0x2Cu, a1);            /* 0x0AE354 */
            wr8(m, a4 + 0x28u, 0u);             /* 0x0AE358 */
            wr8(m, a4 + 0x24u, 0x4Du);          /* 0x0AE35C */
            break;
        }
        wr8(m, a4 + 0x29u, (uint8_t)(rd8(m, a4 + 0x29u) + 1u)); /* 0x0AE414 */
        if ((int8_t)rd8(m, a4 + 0x29u) > 1) {   /* 0x0AE418 cmpi.b #1 ; ble $ae32c */
            wr16(m, a4 + 0x26u, 0x01E0u);       /* 0x0AE422 */
            wr8(m, a4 + 0x24u, 0x4Eu);          /* 0x0AE428 */
            break;
        }
    }
    r->a[7] += 4u;                              /* 0x0AE362 / 0x0AE42E rts */
    return 0;
}
