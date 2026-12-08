/* ROM 0x03C886: rotates one object: calls 0x03C61C, then (if the effect
 * enable byte 0x404B11 is set) converts the D5 angle through the 0x9F76 and
 * 0x9EF6 tables scaled by D4.w into the a1+0x14 / a1+0x18 direction words.
 * With 0x404B11 clear it writes 0xFFFFFFFF to (A1) and clears A1. */
#include "gl_auto.h"

/* ROM 0x009E5E: A0 = 0x9F76, D0 = sign-extended word of that table [D0.b]. */
static void ang5e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;                        /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFu)); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = rd16(m, r->a[0] + (r->d[0] & 0xFFu) * 2u);     /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                /* 0x009E6C rts */
}

/* ROM 0x009E4E: A0 = 0x9EF6, D0 = sign-extended word of that table [D0.b]. */
static void ang4e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;                        /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFu)); /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = rd16(m, r->a[0] + (r->d[0] & 0xFFu) * 2u);     /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                /* 0x009E5C rts */
}

/* D0.w * D4.w, << 6, swap, ext.l — the object's fixed-point step. */
static uint32_t scale(const f3regs_t *r)
{
    uint32_t v = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                            (int32_t)(int16_t)(r->d[4] & 0xFFFFu)); /* 0x03C89C muls.w d4,d0 */
    v <<= 6;                                      /* 0x03C89E asl.l #$6,d0 */
    v = (v >> 16) | (v << 16);                    /* 0x03C8A0 swap d0 */
    return (uint32_t)(int32_t)(int16_t)(v & 0xFFFFu); /* 0x03C8A2 ext.l d0 */
}

int Gl_03C886(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1;

    push_long(m, r, 0x0003C88Au);                 /* 0x03C886 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;

    if (rd8(m, 0x404B11u) == 0) {                 /* 0x03C88A tst.b -$34ef(a5) ; beq */
        /* 0x03C8C0 */
        a1 = r->a[1];
        wr32(m, a1, 0xFFFFFFFFu);                 /* move.l #$ffffffff,(a1) */
        r->a[1] = 0x00000000u;                    /* 0x03C8C6 suba.l a1,a1 */
        r->a[7] = sp + 4u;                        /* 0x03C8CA rts */
        return 0;
    }

    a1 = r->a[1];
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu); /* 0x03C892 move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x03C894 move.b d0,d1 */
    push_long(m, r, 0x0003C89Cu);                 /* 0x03C896 jsr $9e5e.l */
    ang5e(m, r);
    r->d[0] = scale(r);                           /* 0x03C89C..0x03C8A2 */
    wr32(m, a1 + 0x14u, r->d[0]);                 /* 0x03C8A4 move.l d0,$14(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu); /* 0x03C8A8 move.b d1,d0 */
    push_long(m, r, 0x0003C8B0u);                 /* 0x03C8AA jsr $9e4e.l */
    ang4e(m, r);
    r->d[0] = scale(r);                           /* 0x03C8B0..0x03C8B6 */
    wr32(m, a1 + 0x18u, r->d[0]);                 /* 0x03C8B8 move.l d0,$18(a1) */

    r->a[7] = sp + 4u;                            /* 0x03C8BE tst.l a1 ; rts */
    return 0;
}
