/* ROM 0x040130: (mid-instruction entry inside 0x04012E move.w #$f0,d2) execute cmp2.b/btst, swap D0.w bytes through helper 0x040194 into D2.w, then pass D1.w&0xF through 0x040194 into D2.w and copy D2.w to D1.w. */
#include "kk_auto.h"

/* ROM 0x040194: if D0.w == 0xF return unchanged; else increment D0.w and clamp unsigned < 8 to 8 (via moveq #8,d0). */
static void sub_040194(f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];

    /* 0x040194  cmpi.w #$f, d0 ; 0x040198  beq.b $401a4 (d0w == 0xF: no capture reaches it yet, not counted) */
    if (d0w != 0x000Fu) {
        /* 0x04019A  addq.w #$1, d0 */
        d0w = (uint16_t)(d0w + 1u);
        r->d[0] = set_word(r->d[0], d0w);
        /* 0x04019C  cmpi.w #$8, d0 ; 0x0401A0  bcc.b $401a4 */
        if (d0w < 0x0008u) {
            /* 0x0401A2  moveq #$8, d0 */
            r->d[0] = 8u;
        }
    }
    r->a[7] += 4u;                                  /* 0x0401A4  rts */
}

int Kk_040130(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w;

    /* 0x040130  00f0 3001 0240: cmp2.b ($40,a0,d0.w*2), d3 (read-only; flags overwritten below) */
    /* 0x040136  0f00: btst d7, d0 (flags overwritten below) */

    /* 0x040138  ror.w #$8, d0 */
    d0w = (uint16_t)r->d[0];
    d0w = (uint16_t)((d0w >> 8) | (d0w << 8));
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x04013A  jsr $40194(pc) */
    push_long(m, r, 0x0004013Eu);
    sub_040194(r);

    /* 0x04013E  rol.w #$8, d0 */
    d0w = (uint16_t)r->d[0];
    d0w = (uint16_t)((d0w << 8) | (d0w >> 8));
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x040140  or.w d0, d2 */
    d2w = (uint16_t)((uint16_t)r->d[2] | d0w);
    r->d[2] = set_word(r->d[2], d2w);

    /* 0x040142  move.w d1, d0 ; 0x040144  andi.w #$f, d0 */
    d0w = (uint16_t)((uint16_t)r->d[1] & 0x000Fu);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x040148  jsr $40194(pc) */
    push_long(m, r, 0x0004014Cu);
    sub_040194(r);

    /* 0x04014C  or.w d0, d2 */
    d2w = (uint16_t)(d2w | (uint16_t)r->d[0]);
    r->d[2] = set_word(r->d[2], d2w);

    /* 0x04014E  move.w d2, d1 */
    r->d[1] = set_word(r->d[1], d2w);

    r->a[7] += 4u;                                  /* 0x040150  rts */
    return 0;
}
