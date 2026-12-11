/* ROM 0x080058: Spawn a directional effect for enabled animation states. */
#include "gl_auto.h"

/* ROM 0x009E5E: Look up the cosine for the angle byte in D0. */
static void cosine(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9F76u;                                  /* 0x009E5E lea */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(
        m, r->a[0] + 2u * (uint8_t)r->d[0]);             /* 0x009E62 andi, 0x009E66 move, 0x009E6A ext */
    r->a[7] += 4u;                                       /* 0x009E6C rts */
}

/* ROM 0x009E4E: Look up the sine for the angle byte in D0. */
static void sine(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x9EF6u;                                  /* 0x009E4E lea */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(
        m, r->a[0] + 2u * (uint8_t)r->d[0]);             /* 0x009E52 andi, 0x009E56 move, 0x009E5A ext */
    r->a[7] += 4u;                                       /* 0x009E5C rts */
}

/* ROM 0x03C830: Allocate an effect record and set its velocity from the
 * phase table and heading. A clear player flag discards the record. */
static int sGl_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t w;

    push_long(m, r, 0x0003C834u);                        /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;

    if (r->a[1] == 0u) {
        /* 0x03C642 / 0x03C65C: Gl_03C61C has popped one of the two stack words. */
        r->a[7] += 4u;
        return 0;
    }

    w = (uint16_t)((uint16_t)r->d[4] & 0x0003u);         /* 0x03C834 andi.w #$3,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | w;
    w = (uint16_t)((w << 4) & 0xFFFFu);                  /* 0x03C838 lsl.w #$4,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | w;
    w = (uint16_t)(w + rd16(m, a5 - 0x5CF0u));           /* 0x03C83A add.w -$5cf0(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              rd16(m, 0x0003C59Cu + 2u * (uint32_t)(int32_t)(int16_t)w); /* 0x03C83E */

    /* 0x03C844..0x03C884 discard path (no capture reaches it yet, not counted). */
    if (rd8(m, a5 - 0x34EFu) == 0u) {
        wr32(m, r->a[1], 0xFFFFFFFFu);                   /* 0x03C87A move.l #$ffffffff,(a1) */
        r->a[1] = 0u;                                    /* 0x03C880 suba.l a1,a1 */
        r->a[7] = sp + 4u;                               /* 0x03C884 rts */
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0x000000FFu); /* 0x03C84C move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0x000000FFu); /* 0x03C84E move.b d0,d1 */
    push_long(m, r, 0x0003C856u);                        /* 0x03C850 jsr $9e5e.l */
    cosine(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] *   /* 0x03C856 muls.w d4,d0 */
                         (int32_t)(int16_t)r->d[4]);
    r->d[0] = r->d[0] << 6;         /* 0x03C858 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);         /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C85C ext.l d0 */
    wr32(m, r->a[1] + 0x14u, r->d[0]);                   /* 0x03C85E move.l d0,$14(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0x000000FFu); /* 0x03C862 move.b d1,d0 */
    push_long(m, r, 0x0003C86Au);                        /* 0x03C864 jsr $9e4e.l */
    sine(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] *   /* 0x03C86A muls.w d4,d0 */
                         (int32_t)(int16_t)r->d[4]);
    r->d[0] = r->d[0] << 6;         /* 0x03C86C asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);         /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C870 ext.l d0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);                   /* 0x03C872 move.l d0,$18(a1) */

    r->a[7] = sp + 4u;                                   /* 0x03C876 tst.l a1 ; 0x03C878 rts */
    return 0;
}

int Gl_080058(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    r->d[7] = set_word(r->d[7], rd16(m, a4 + 0xB0u));    /* 0x080058 move.w */
    r->d[7] &= 0xFFFF000Fu;                               /* 0x08005C andi.w */
    const uint32_t index = 2u * (r->d[7] & 0xFu);
    const uint16_t angle = rd16(m, 0x0800BEu + index);
    r->d[5] = set_word(r->d[5], angle);                   /* 0x080060 move.w */
    if ((int16_t)angle >= 0) {                            /* 0x080066 bmi */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) |
            (uint8_t)(r->d[5] + rd8(m, a4 + 0xA8u));      /* 0x080068 add.b */
        r->d[4] = 0x00070000u;                            /* 0x08006C moveq, 0x08006E swap */
        if (((rd16(m, a4 + 0x8Au) - 0x18u) & 0x8000u) != 0u)
            r->d[4] = set_word(r->d[4], rd16(m, 0x0800DEu + index)); /* 0x080070 cmpi, 0x080076 bpl, 0x080078 move.w */
        r->d[0] = rd32(m, a4 + 8u);                       /* 0x08007E move.l */
        r->d[0] -= 0x4800u;                               /* 0x080082 addi.l */
        r->d[1] = rd32(m, a4 + 0xCu);                     /* 0x080088 move.l */
        r->d[1] -= 0x1E00u;                               /* 0x08008C addi.l */
        r->a[0] = a4 + 8u;                                /* 0x080092 lea */
        push_long(m, r, 0x08009Cu);                       /* 0x080096 jsr */
        if (sGl_03C830(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                                       /* 0x08009C rts */
    return 0;
}
