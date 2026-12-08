/* ROM 0x06214E: pick a 15-entry palette record at 0x062198 from the signed
 * word at A4+0x36 and queue its upload with Gl_002C50 (0x4B84, 0x0E):
 *
 *   06214E  moveq #$14,d7               D7 = 20
 *   062150  move.w $36(a4),d6 ; bpl     negative selection -> rts
 *   062158  cmpi.w #$2cc,d6 ; bpl       below 0x2CC -> D7 = 19
 *   062164  andi.l #$7fff,d6 ; divu.w #$2cc,d6   D6 = quot | rem<<16
 *   06216E  cmpi.w #$14,d6 ; bhi rts    quotient > 20 -> rts (a0 untouched)
 *   062174  sub.w d6,d7 ; mulu.w #$f,d7 D7 = (20 - quot) * 15
 *   06217A  lea $62198(pc),a0 ; lea (a0,d7.w*2),a0
 *   062182  move.l a0,$fc(a4)           A4+0xFC = record pointer
 *   062186  move.w #$4b84,d0 ; move.w #$e,d1 ; jsr $2c50 ; rts
 */
#include "gl_auto.h"

int Gl_06214E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w;

    r->d[7] = 0x14u;                                /* 0x06214E moveq #$14,d7 */

    w = rd16(m, a4 + 0x0036u);                      /* 0x062150 move.w $36(a4),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
    if ((w & 0x8000u) != 0u) {                      /* 0x062154 bpl (N = bit 15) */
        r->a[7] = sp + 4u;                          /* 0x062156 rts */
        return 0;
    }

    if (((uint16_t)(w - 0x02CCu) & 0x8000u) != 0u) { /* 0x062158 cmpi.w #$2cc,d6 ; 0x06215C bpl */
        r->d[7] = 0x13u;                            /* 0x06215E moveq #$13,d7 */
    } else {
        uint32_t q, rem;

        r->d[6] &= 0x00007FFFu;                     /* 0x062164 andi.l #$7fff,d6 */
        q = r->d[6] / 0x02CCu;                      /* 0x06216A divu.w #$2cc,d6 */
        rem = r->d[6] % 0x02CCu;
        if (q <= 0xFFFFu) {
            r->d[6] = (rem << 16) | q;
        }
        if ((uint16_t)r->d[6] > 0x14u) {            /* 0x06216E cmpi.w #$14,d6 ; 0x062172 bhi */
            r->a[7] = sp + 4u;                      /* 0x062196 rts */
            return 0;
        }
        r->d[7] = (r->d[7] & 0xFFFF0000u)
                | (uint16_t)((r->d[7] & 0xFFFFu) - (r->d[6] & 0xFFFFu)); /* 0x062174 sub.w d6,d7 */
    }
    /* 0x062176 mulu.w #$f,d7: full 32-bit product of the low words */
    r->d[7] = (r->d[7] & 0xFFFFu) * 0x0000000Fu;

    r->a[0] = 0x00062198u + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu) * 2u; /* 0x06217A..0x06217E */
    wr32(m, a4 + 0x00FCu, r->a[0]);                 /* 0x062182 move.l a0,$fc(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4B84u;    /* 0x062186 move.w #$4b84,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Eu;    /* 0x06218A move.w #$e,d1 */
    push_long(m, r, 0x00062194u);                   /* 0x06218E jsr $2c50 */
    if (Gl_002C50(m, r) < 0) {
        return -1;
    }

    r->a[7] = sp + 4u;                              /* 0x062194 rts */
    return 0;
}
