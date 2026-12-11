/* ROM 0x067A1E: steer and advance projectile/homing segment (aim via 00AFA4 when A4+0x86 is 0, update velocity from angle A4+0x66, clamp A4+0x9C, advance A4+0x70/0x74). */
#include "gl_auto.h"

static void gl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E4E lea.l $9ef6(pc), a0 */
    uint32_t a0 = 0x009EF6u;
    /* 0x009E52 andi.w #$ff, d0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    /* 0x009E56 move.w (a0, d0.w * 2), d0 ; 0x009E5A ext.l d0 */
    int32_t val = (int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    r->a[0] = a0;
    r->d[0] = (uint32_t)val;
    /* 0x009E5C rts */
    r->a[7] += 4u;
}

static void gl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E5E lea.l $9f76(pc), a0 */
    uint32_t a0 = 0x009F76u;
    /* 0x009E62 andi.w #$ff, d0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    /* 0x009E66 move.w (a0, d0.w * 2), d0 ; 0x009E6A ext.l d0 */
    int32_t val = (int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    r->a[0] = a0;
    r->d[0] = (uint32_t)val;
    /* 0x009E6C rts */
    r->a[7] += 4u;
}

int Gl_067A1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0, d1, d2;

    /* 0x067A1E tst.w $86(a4) ; 0x067A22 bne.b $67a44 */
    if (rd16(m, a4 + 0x86u) == 0u) {
        /* 0x067A24..0x067A34 load coords >> 8 and target coords */
        r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x70u) >> 8);
        r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x74u) >> 8);
        r->d[2] = rd32(m, a4 + 0x78u);
        r->d[3] = rd32(m, a4 + 0x7Cu);
        /* 0x067A38 jsr $afa4.l */
        push_long(m, r, 0x067A3Eu);
        if (Gl_00AFA4(m, r) < 0) return -1;
        /* 0x067A3E lsl.w #$8, d0 ; 0x067A40 move.w d0, $66(a4) */
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) << 8));
        wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);
    }

    /* 0x067A44 move.b $66(a4), d0 ; 0x067A48 move.b d0, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x66u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);

    /* 0x067A4A jsr $9e5e.l */
    push_long(m, r, 0x067A50u);
    gl_009E5E(m, r);

    /* 0x067A50 asr.l #$5, d0 ; move.l d0, d2 ; asr.l #$5, d2 ; add.l d2, d0 */
    d0 = (int32_t)r->d[0] >> 5;
    d2 = d0 >> 5;
    d0 += d2;
    /* 0x067A58 sub.l $18(a4), d0 ; asr.l #$2, d0 ; add.l d0, $18(a4) */
    d0 -= (int32_t)rd32(m, a4 + 0x18u);
    d0 >>= 2;
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + (uint32_t)d0);

    /* 0x067A62 move.b d1, d0 ; 0x067A64 jsr $9e4e.l */
    r->d[0] = ((uint32_t)d0 & 0xFFFFFF00u) | (r->d[1] & 0xFFu);
    push_long(m, r, 0x067A6Au);
    gl_009E4E(m, r);

    /* 0x067A6A asr.l #$5, d0 ; move.l d0, d2 ; asr.l #$5, d2 ; add.l d2, d0 */
    d0 = (int32_t)r->d[0] >> 5;
    d2 = d0 >> 5;
    d0 += d2;
    /* 0x067A72 sub.l $1c(a4), d0 ; asr.l #$2, d0 ; add.l d0, $1c(a4) */
    d0 -= (int32_t)rd32(m, a4 + 0x1Cu);
    d0 >>= 2;
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)d0);

    /* 0x067A7C move.l $9c(a4), d1 ; 0x067A80 asr.l #$8, d1 */
    d1 = (int32_t)rd32(m, a4 + 0x9Cu) >> 8;
    /* 0x067A82 cmpi.l #$ffffff08, d1 ; 0x067A88 bgt.b $67a94 */
    if (d1 <= -248) {
        /* 0x067A8A move.l #$ffff0000, $9c(a4) */
        wr32(m, a4 + 0x9Cu, 0xFFFF0000u);
    } else {
        /* 0x067A94 move.l $20(a4), d0 ; 0x067A98 add.l d0, $9c(a4) */
        d0 = (int32_t)rd32(m, a4 + 0x20u);
        wr32(m, a4 + 0x9Cu, rd32(m, a4 + 0x9Cu) + (uint32_t)d0);
    }

    /* 0x067A9C move.l $18(a4), d0 ; lsl.l #$8, d0 ; add.l d0, $70(a4) */
    d0 = (int32_t)(rd32(m, a4 + 0x18u) << 8);
    wr32(m, a4 + 0x70u, rd32(m, a4 + 0x70u) + (uint32_t)d0);
    /* 0x067AA6 move.l $1c(a4), d0 ; lsl.l #$8, d0 ; add.l d0, $74(a4) */
    d0 = (int32_t)(rd32(m, a4 + 0x1Cu) << 8);
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x74u) + (uint32_t)d0);

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = (uint32_t)d2;
    /* 0x067AB0 rts */
    r->a[7] += 4u;
    return 0;
}
