/* ROM 0x006E06: draw a zero-terminated string as two rows of tile pairs.
 * Args (in the caller's frame at A6): 8(A6) = source string, 0xC(A6) =
 * destination tile pointer, word 0x10(A6) = attribute. Each character indexes
 * the long table at ROM 0x6E58 (index = char*4); the glyph record's bytes
 * +1/+3 go to the base row and +5/+7 to the row 0x80 bytes above, ORed with
 * the attribute shifted left 9.
 *
 *   006E06  link.w a6,#0 ; movem.l d0-d1/a0-a3,-(SP)
 *   006E0E  A0 = 0xC(A6) ; A1 = 8(A6) ; A2 = 0x6E58
 *   006E1C  D0 = word 0x10(A6) << 8 << 1
 *   006E24  D1.b = (A1)+ ; beq done
 *   006E2C  D1.w <<= 2 ; A3 = long[A2 + D1.w]
 *   006E32  byte $5(A3) -> D0.b -> word $80(A0)
 *   006E3A  byte $1(A3) -> D0.b -> word (A0)+
 *   006E40  byte $7(A3) -> D0.b -> word $80(A0)
 *   006E48  byte $3(A3) -> D0.b -> word (A0)+
 *   006E4E  bra 0x6E24
 *   006E50  movem.l (SP)+ ; unlk a6 ; rts
 *
 * D0's upper 24 bits are the attribute word and the glyph byte is ORed into
 * the low byte, so each stored word is (attr<<9 & 0xFF00) | glyph byte. */
#include "ea_auto.h"

int Ea_006E06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];
    uint32_t a6 = sp - 4u, src, dst, glyph;
    uint16_t attr, ch;

    /* 0x006E06 link.w a6,#0 */
    wr32(m, a6, r->a[6]);
    /* 0x006E0A movem.l d0-d1/a0-a3,-(a7) */
    r->a[7] = sp - 28u;
    wr32(m, sp - 28u, d0);
    wr32(m, sp - 24u, d1);
    wr32(m, sp - 20u, a0);
    wr32(m, sp - 16u, a1);
    wr32(m, sp - 12u, a2);
    wr32(m, sp - 8u, a3);

    /* 0x006E0E..0x006E22 */
    dst = rd32(m, a6 + 0x0Cu);
    src = rd32(m, a6 + 0x08u);
    a2 = 0x006E58u;
    attr = rd16(m, a6 + 0x10u);
    d0 = (uint32_t)(uint16_t)((uint16_t)(attr << 8) << 1); /* lsl.w #8 ; add.w */
    d1 &= 0xFFFF0000u;                             /* 0x006E24 clr.w d1 */

    /* 0x006E24..0x006E4E loop */
    for (;;) {
        ch = rd8(m, src);                          /* 0x006E26 move.b (a1)+ */
        src += 1u;
        d1 = (d1 & 0xFFFF0000u) | ch;
        if (ch == 0u)                              /* 0x006E28 beq done */
            break;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d1 & 0xFFFFu) << 2);
        glyph = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu));
        a3 = glyph;

        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a3 + 5u); /* 0x006E32 */
        wr16(m, dst + 0x80u, (uint16_t)d0);        /* 0x006E36 */
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a3 + 1u); /* 0x006E3A */
        wr16(m, dst, (uint16_t)d0);                /* 0x006E3E */
        dst += 2u;                                 /* (a0)+ */
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a3 + 7u); /* 0x006E40 */
        wr16(m, dst + 0x80u, (uint16_t)d0);        /* 0x006E44 */
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a3 + 3u); /* 0x006E48 */
        wr16(m, dst, (uint16_t)d0);                /* 0x006E4C */
        dst += 2u;
    }

    /* 0x006E50 movem.l (a7)+,d0-d1/a0-a3 */
    r->d[0] = rd32(m, sp - 28u);
    r->d[1] = rd32(m, sp - 24u);
    r->a[0] = rd32(m, sp - 20u);
    r->a[1] = rd32(m, sp - 16u);
    r->a[2] = rd32(m, sp - 12u);
    r->a[3] = rd32(m, sp - 8u);
    /* 0x006E54 unlk a6 ; 0x006E56 rts */
    r->a[6] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
    return 0;
}
