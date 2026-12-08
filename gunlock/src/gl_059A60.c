/* ROM 0x059A60: draw the 5-segment ring (table 0x59A56) of the object A4 in
 * the sprite chain at (A4+0x7C): sin/cos from A4+0x38+offset, radius from
 * A4+0x78, emit each segment through 0x29B76. */
#include "gl_auto.h"

/* ROM 0x009E4E: 256-word sine table at 0x9EF6, A0 = table base.
 * (not in gl_auto.h yet; modelled here) */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x009E4E  lea 0x9ef6(pc),a0 ; 0x009E52 andi.w #$ff,d0 */
    r->a[0] = 0x00009EF6u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x000000FFu);
    /* 0x009E56  move.w (a0,d0.w*2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint32_t)rd16(m, 0x00009EF6u + (r->d[0] & 0xFFu) * 2u);
    /* 0x009E5A  ext.l d0 ; 0x009E5C rts */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    r->a[7] = sp + 4u;
}

/* ROM 0x009E5E: the same for the 256-word table at 0x9F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x009E5E  lea 0x9f76(pc),a0 ; 0x009E62 andi.w #$ff,d0 */
    r->a[0] = 0x00009F76u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x000000FFu);
    /* 0x009E66  move.w (a0,d0.w*2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint32_t)rd16(m, 0x00009F76u + (r->d[0] & 0xFFu) * 2u);
    /* 0x009E6A  ext.l d0 ; 0x009E6C rts */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    r->a[7] = sp + 4u;
}

int Gl_059A60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a3, d0, d1, d2, d5, d6, d7;
    uint16_t w;

    /* 0x059A60  movea.l $7c(a4),a3 ; 0x059A64 moveq #$4,d7 */
    a3 = rd32(m, a4 + 0x007Cu);
    r->a[3] = a3;
    d7 = 4u;

    for (;;) {
        /* 0x059A66  move.w $78(a4),d5 ; 0x059A6A asr.w #2,d5 */
        w = rd16(m, a4 + 0x0078u);
        d5 = (r->d[5] & 0xFFFF0000u) | (uint32_t)(uint16_t)((int16_t)w >> 2);
        r->d[5] = d5;

        /* 0x059A6C  move.w $59a56(pc,d7.w),d6 (word index, scale 2) */
        d6 = (r->d[6] & 0xFFFF0000u) | (uint32_t)rd16(m, 0x00059A56u + (d7 & 0xFFFFu) * 2u);
        /* 0x059A70  add.b $38(a4),d6 */
        d6 = (d6 & 0xFFFFFF00u) |
             (uint32_t)(uint8_t)((uint8_t)d6 + rd8(m, a4 + 0x0038u));
        r->d[6] = d6;

        /* 0x059A74  move.w d6,d0 ; 0x059A76 jsr $9e4e */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d6 & 0x0000FFFFu);
        push_long(m, r, 0x00059A7Cu);
        sGl_009E4E(m, r);

        /* 0x059A7C  asr.l #2,d0 ; 0x059A7E move.l d0,d2 ; 0x059A80 asr.l #1,d2
         * 0x059A82 add.l d2,d0  -> d0 = sin * 1.5 */
        d0 = (uint32_t)((int32_t)r->d[0] >> 2);
        d2 = (uint32_t)((int32_t)d0 >> 1);
        d0 += d2;

        /* 0x059A84  move.l d0,d1 ; 0x059A86 add.l $c(a3),d1
         * 0x059A8A addi.l #$1b00,d1 */
        d1 = d0 + rd32(m, a3 + 0x000Cu) + 0x00001B00u;
        r->d[1] = d1;

        /* 0x059A90  move.w d6,d0 ; 0x059A92 jsr $9e5e */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d6 & 0x0000FFFFu);
        push_long(m, r, 0x00059A98u);
        sGl_009E5E(m, r);

        /* 0x059A98  asr.l #2,d0 ; 0x059A9A move.l d0,d2 ; 0x059A9C asr.l #1,d2
         * 0x059A9E add.l d2,d0 ; 0x059AA0 add.l $8(a3),d0 */
        d0 = (uint32_t)((int32_t)r->d[0] >> 2);
        d2 = (uint32_t)((int32_t)d0 >> 1);
        d0 += d2;
        d0 += rd32(m, a3 + 0x0008u);
        r->d[0] = d0;

        /* 0x059AA4  move.l #$1e00,d2 ; 0x059AAA moveq #$c,d3
         * 0x059AAC lea $c0582.l,a0 ; 0x059AB2 jsr $29b76.l */
        r->d[2] = 0x00001E00u;
        r->d[3] = 0x0000000Cu;
        r->a[0] = 0x000C0582u;
        push_long(m, r, 0x00059AB8u);
        if (Gl_029B76(m, r) < 0)
            return -1;

        /* 0x059AB8  dbra d7,$59a66 */
        d7 = (d7 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d7 - 1u);
        r->d[7] = d7;
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

    /* 0x059ABC  rts */
    r->a[7] = sp + 4u;
    return 0;
}
