/* ROM 0x009DF8: continuation of service mode configuration menu (0x00951A) after confirmation prompt; saves edited DIP/coinage settings and exits. */
#include "pb_auto.h"

int Pb_009DF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0;
    int rc;

    switch (r->pc) {
    case 0x00009E14u:
        break;
    default:
        return -1;
    }

    if (r->d[0] == 0u) {                                /* 0x009E14..0x009E16 tst.l d0 ; bne.w $9ecc */
        if (rd32(m, a6 - 0x1Cu) != 0u) {                /* 0x009E1A..0x009E1E tst.l -$1c(a6) ; beq.b $9e26 */
            d0 = 0xFFFFFFFFu;                           /* 0x009E20 moveq #$ff, d0 */
            r->d[0] = d0;
            wr32(m, a6 - 0x1Cu, d0);                    /* 0x009E22 move.l d0, -$1c(a6) */
        }
        if (rd32(m, a6 - 0x24u) != 0u) {                /* 0x009E26..0x009E2A tst.l -$24(a6) ; beq.b $9e32 */
            d0 = 0xFFFFFFFFu;                           /* 0x009E2C moveq #$ff, d0 */
            r->d[0] = d0;
            wr32(m, a6 - 0x24u, d0);                    /* 0x009E2E move.l d0, -$24(a6) */
        }

        d0 = rd32(m, a6 - 0x28u);                       /* 0x009E32 move.l -$28(a6), d0 */
        wr16(m, a4 + 0x0Au, (uint16_t)((rd16(m, a4 + 0x0Au) & ~0x001Cu) | (((uint16_t)d0 & 7u) << 2))); /* 0x009E36 bfins d0, $a(a4){11:3} */
        d0 = rd32(m, a6 - 0x24u);                       /* 0x009E3C move.l -$24(a6), d0 */
        wr8(m, a4 + 0x0Au, (uint8_t)((rd8(m, a4 + 0x0Au) & ~0x80u) | (((uint8_t)d0 & 1u) << 7))); /* 0x009E40 bfins d0, $a(a4){0:1} */
        d0 = rd32(m, a6 - 0x1Cu);                       /* 0x009E46 move.l -$1c(a6), d0 */
        wr8(m, a4 + 0x0Au, (uint8_t)((rd8(m, a4 + 0x0Au) & ~0x40u) | (((uint8_t)d0 & 1u) << 6))); /* 0x009E4A bfins d0, $a(a4){1:1} */
        d0 = rd32(m, a6 - 0x18u);                       /* 0x009E50 move.l -$18(a6), d0 */
        wr16(m, a4 + 0x0Au, (uint16_t)((rd16(m, a4 + 0x0Au) & ~0x0003u) | ((uint16_t)d0 & 3u))); /* 0x009E54 bfins d0, $a(a4){14:2} */
        d0 = rd32(m, a6 - 0x14u);                       /* 0x009E5A move.l -$14(a6), d0 */
        wr8(m, a4 + 0x0Au, (uint8_t)((rd8(m, a4 + 0x0Au) & ~0x20u) | (((uint8_t)d0 & 1u) << 5))); /* 0x009E5E bfins d0, $a(a4){2:1} */

        d0 = rd32(m, a6 - 0x10u);                       /* 0x009E64 move.l -$10(a6), d0 */
        wr8(m, a4 + 0x16u, (uint8_t)d0);                /* 0x009E68 move.b d0, $16(a4) */
        d0 = rd32(m, a6 - 0x08u);                       /* 0x009E6C move.l -$8(a6), d0 */
        wr8(m, a4 + 0x15u, (uint8_t)d0);                /* 0x009E70 move.b d0, $15(a4) */
        d0 = rd32(m, a6 - 0x0Cu);                       /* 0x009E74 move.l -$c(a6), d0 */
        wr8(m, a4 + 0x14u, (uint8_t)d0);                /* 0x009E78 move.b d0, $14(a4) */
        d0 = rd32(m, a6 - 0x04u);                       /* 0x009E7C move.l -$4(a6), d0 */
        wr8(m, a4 + 0x17u, (uint8_t)d0);                /* 0x009E80 move.b d0, $17(a4) */

        d0 = (uint32_t)(int32_t)(int16_t)rd16(m, 0x001FFF9Eu + (uint32_t)((int32_t)r->d[7] * 4)); /* 0x009E84..0x009E8C move.w $1fff9e(d7.l*4), d0 ; ext.l d0 */
        wr8(m, a4 + 0x0Cu, (uint8_t)((rd8(m, a4 + 0x0Cu) & 0x0Fu) | (((uint8_t)d0 & 0x0Fu) << 4))); /* 0x009E8E bfins d0, $c(a4){0:4} */
        d0 = (uint32_t)(int32_t)(int16_t)rd16(m, 0x001FFFA0u + (uint32_t)((int32_t)r->d[7] * 4)); /* 0x009E94..0x009E9C move.w $1fffa0(d7.l*4), d0 ; ext.l d0 */
        wr8(m, a4 + 0x0Cu, (uint8_t)((rd8(m, a4 + 0x0Cu) & 0xF0u) | ((uint8_t)d0 & 0x0Fu))); /* 0x009E9E bfins d0, $c(a4){4:4} */

        d0 = (uint32_t)(int32_t)(int16_t)rd16(m, 0x001FFF9Eu + (uint32_t)((int32_t)r->d[5] * 4)); /* 0x009EA4..0x009EAC move.w $1fff9e(d5.l*4), d0 ; ext.l d0 */
        wr8(m, a4 + 0x0Du, (uint8_t)((rd8(m, a4 + 0x0Du) & 0x0Fu) | (((uint8_t)d0 & 0x0Fu) << 4))); /* 0x009EAE bfins d0, $c(a4){8:4} */
        d0 = (uint32_t)(int32_t)(int16_t)rd16(m, 0x001FFFA0u + (uint32_t)((int32_t)r->d[5] * 4)); /* 0x009EB4..0x009EBC move.w $1fffa0(d5.l*4), d0 ; ext.l d0 */
        wr8(m, a4 + 0x0Du, (uint8_t)((rd8(m, a4 + 0x0Du) & 0xF0u) | ((uint8_t)d0 & 0x0Fu))); /* 0x009EBE bfins d0, $c(a4){12:4} */
        r->d[0] = d0;

        wr16(m, 0x00407B58u, 1u);                       /* 0x009EC4 move.w #$1, $407b58.l */
    }

    push_long(m, r, 0x00009ED2u);                       /* 0x009ECC jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0)
        return rc;

    r->d[2] = rd32(m, r->a[7] + 0u);                    /* 0x009ED2 movem.l (a7)+, d2-d7/a2-a4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[4] = rd32(m, r->a[7] + 32u);
    r->a[7] += 36u;

    r->a[7] = a6;                                       /* 0x009ED6 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->pc = rd32(m, r->a[7]);                           /* 0x009ED8 rts */
    r->a[7] += 4u;
    return 0;
}
