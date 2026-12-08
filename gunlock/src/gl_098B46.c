/* ROM 0x098B46: compare three packed word fields of the record at A3 (+0x14>>8 vs +0x0C,
 * +0x16>>4 vs +0x0E, +0x18>>4 vs +0x10); D0 = 0 when all three match, else 1. */
#include "gl_auto.h"

int Gl_098B46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    int32_t s;

    /* 0x098B46 move.w $14(a3),d0 ; 0x098B4A asr.w #$8,d0 (word op, sign-extended result) */
    s = (int32_t)(int16_t)rd16(m, a3 + 0x14u);
    s >>= 8;
    r->d[0] = (uint32_t)s;

    /* 0x098B4C cmp.w $c(a3),d0 ; 0x098B50 bne.b $98b6e */
    if ((uint16_t)r->d[0] != rd16(m, a3 + 0x0Cu)) {
        r->d[0] = 1u;                              /* 0x098B6E moveq #1,d0 */
        r->a[7] = r->a[7] + 4u;                    /* 0x098B70 rts */
        return 0;
    }

    /* 0x098B52 move.w $16(a3),d0 ; 0x098B56 asr.w #$4,d0 */
    s = (int32_t)(int16_t)rd16(m, a3 + 0x16u);
    s >>= 4;
    r->d[0] = (uint32_t)s;

    /* 0x098B58 cmp.w $e(a3),d0 ; 0x098B5C bne.b $98b6e */
    if ((uint16_t)r->d[0] != rd16(m, a3 + 0x0Eu)) {
        r->d[0] = 1u;                              /* 0x098B6E */
        r->a[7] = r->a[7] + 4u;                    /* 0x098B70 rts */
        return 0;
    }

    /* 0x098B5E move.w $18(a3),d0 ; 0x098B62 asr.w #$4,d0 */
    s = (int32_t)(int16_t)rd16(m, a3 + 0x18u);
    s >>= 4;
    r->d[0] = (uint32_t)s;

    /* 0x098B64 cmp.w $10(a3),d0 ; 0x098B68 bne.b $98b6e */
    if ((uint16_t)r->d[0] != rd16(m, a3 + 0x10u)) {
        r->d[0] = 1u;                              /* 0x098B6E */
        r->a[7] = r->a[7] + 4u;                    /* 0x098B70 rts */
        return 0;
    }

    r->d[0] = 0u;                                  /* 0x098B6A moveq #0,d0 */
    r->a[7] = r->a[7] + 4u;                        /* 0x098B6C rts */
    return 0;
}
