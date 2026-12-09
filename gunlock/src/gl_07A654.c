/* ROM 0x07A654: polar-to-cartesian helper - takes the angle byte in D5, adds
 * sin(angle)*D7/64 to A4+0x08 and cos(angle)*D7/64 to A4+0x0C, then either
 * returns (A3 mark 0), enters the spawn path (A3 mark > 0) or queues the
 * sprite through 0x29B76 (A3 mark < 0). */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: D0 = sign-extended sine/cosine word table entry
 * (0x9EF6 / 0x9F76) for the byte index in D0. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r, uint32_t base)
{
    uint8_t idx = (uint8_t)r->d[0];                      /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)               /* 0x009E56 move.w (a0,d0.w*2),d0 ; ext.l */
          rd16(m, base + 2u * (uint32_t)idx);
    r->a[7] += 4u;                                       /* 0x009E5C rts */
}

int Gl_07A654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int8_t mark;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0x000000FFu); /* 0x07A654 move.b d5,d0 */
    push_long(m, r, 0x0007A65Cu);                        /* 0x07A656 jsr $9e4e.l */
    sGl_009E4E(m, r, 0x00009EF6u);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] *   /* 0x07A65C muls.w d7,d0 */
                         (int32_t)(int16_t)r->d[7]);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);         /* 0x07A65E asr.l #$6,d0 */
    r->d[1] = r->d[0];                                   /* 0x07A660 move.l d0,d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0x000000FFu); /* 0x07A662 move.b d5,d0 */
    push_long(m, r, 0x0007A66Au);                        /* 0x07A664 jsr $9e5e.l */
    sGl_009E4E(m, r, 0x00009F76u);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] *   /* 0x07A66A muls.w d7,d0 */
                         (int32_t)(int16_t)r->d[7]);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);         /* 0x07A66C asr.l #$6,d0 */
    r->d[0] += rd32(m, a4 + 0x08u);                      /* 0x07A66E add.l $8(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x0Cu);                      /* 0x07A672 add.l $c(a4),d1 */

    mark = (int8_t)rd8(m, r->a[3]);                      /* 0x07A676 tst.b (a3) */
    if (mark == 0) {                                     /* 0x07A678 beq.b $7a694 */
        r->a[7] = sp + 4u;                               /* 0x07A694 rts */
        return 0;
    }
    if (mark > 0) {
        /* 0x07A696..0x07A700: clr.b (a3), spawn probe 0x3A8EA, pattern 0x0AFA4,
         * 0x42DFC and the 0x2D844 sprite push (0x07A696 no capture reaches it
         * yet, not counted) */
        return -1;
    }

    r->d[2] = rd32(m, a4 + 0x10u);                       /* 0x07A67C move.l $10(a4),d2 */
    r->a[0] = 0x000C0BCAu;                               /* 0x07A680 lea $c0bca.l,a0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x07A686 move.w $6c(a4),d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07A68A move.w $46(a4),d3 */

    /* 0x07A68E jmp $29b76.l - a tail call, so the callee's rts pops our own
     * return address and there is no extra frame. */
    return Gl_029B76(m, r);
}
