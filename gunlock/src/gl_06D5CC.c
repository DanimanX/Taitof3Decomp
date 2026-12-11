/* ROM 0x06D5CC: mid-boss "core" arming entry (variant with $90(a4) = 0x06DE92): run script 0x04B736, advance motion, call 0x06DD0C and dispatch to 0x06D71C. */
#include "gl_auto.h"

/* divs.w: 32-bit dividend in Dn, 16-bit divisor; quotient -> low word, remainder -> high word. */
static uint32_t s_divs_w(uint32_t dv, int16_t div)
{
    int32_t num = (int32_t)dv, q;

    if (div == 0 || (num == (-0x7FFFFFFF - 1) && div == -1))
        return dv;
    q = num / div;
    if (q < -32768 || q > 32767)
        return dv;
    return ((uint32_t)(uint16_t)(int16_t)(num % div) << 16) | (uint32_t)(uint16_t)q;
}

static void s_divshade(const f3mem_t *m, f3regs_t *r, uint32_t div_addr, uint32_t sub_addr)
{
    int16_t div;

    r->d[2] = set_word(r->d[2], rd16(m, div_addr));    /* move.w (a5-d16), d2 */
    div = (int16_t)(r->d[2] & 0xFFFFu);
    r->d[0] = s_divs_w(r->d[0], div);                  /* divs.w d2, d0 */
    r->d[1] = r->d[1] - rd32(m, sub_addr);             /* sub.l (a5-d16), d1 */
    r->d[1] = s_divs_w(r->d[1], div);                  /* divs.w d2, d1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)div);
}

/* 0x04B736: fetch the next word of the script at A4+0x14C and dispatch. */
static int s04B736(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t cmd;

    a0 = rd32(m, a4 + 0x014Cu);                        /* 0x04B736 movea.l $14c(a4), a0 */
    cmd = rd16(m, a0);                                 /* 0x04B73A move.w (a0)+, d0 */
    a0 += 2u;
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], cmd);
    wr16(m, a4 + 0x0142u, cmd);                        /* 0x04B73C move.w d0, $142(a4) */
    if (cmd == 0u)                                     /* 0x04B740 jmp ([$4b746,pc,d0.w*4]) */
        return Gl_04B766(m, r);
    /* 0x04B756 / 0x04B75A / 0x04B764 (no capture reaches it yet, not counted) */
    return -1;
}

/* 0x06D71C: per-frame dispatch on A4+0x68, then 0x06D786. */
static int s06D71C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx;

    r->d[0] = rd32(m, a4 + 0x0008u);                   /* 0x06D71C move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x0014u) + 0x00000800u;     /* 0x06D720 addi.l #$800, d1 */
    idx = rd16(m, a4 + 0x0068u);                       /* 0x06D72A move.w $68(a4), d2 */
    r->d[2] = set_word(r->d[2], idx);
    if (idx == 3u) {                                   /* 0x06D72E jmp ([$6d734,pc,d2.w*4]) */
        s_divshade(m, r, 0x403F04u, 0x403F00u);        /* 0x06D764 jsr 0x2A12C */
        return Gl_06D786(m, r);                        /* 0x06D76A bra.b $6d786 */
    }
    /* 0x06D74C / 0x06D754 / 0x06D75C / 0x06D76C (no capture reaches it yet, not counted) */
    return -1;
}

int Gl_06D5CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0090u, 0x0006DE92u);                /* 0x06D5CC move.l #$6de92, $90(a4) */
    wr32(m, a4 + 0x0004u, 0x0006D5FCu);                /* 0x06D5D4 bra.b $6d5de -> 0x06D5DE move.l #$6d5fc, $4(a4) */
    wr16(m, a4 + 0x006Au, 0x0002u);                    /* 0x06D5E6 move.w #$2, $6a(a4) */

    for (;;) {
        push_long(m, r, 0x06D5F2u);                    /* 0x06D5EC jsr 0x4B736 */
        if (s04B736(m, r) < 0)
            return -1;
        if (rd16(m, a4 + 0x0142u) == 0x0001u)          /* 0x06D5F2 cmpi.w #$1 ; beq.w */
            return -1;                                 /* 0x06DD02 (no capture reaches it yet, not counted) */
        if (rd16(m, a4 + 0x0140u) == 0u)               /* 0x06D5FC tst.w $140(a4) ; beq */
            continue;
        break;
    }

    push_long(m, r, 0x06D608u);                        /* 0x06D602 jsr 0x4B8B2 */
    if (Gl_04B8B2(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0158u); /* 0x06D608 */
    wr8(m, a4 + 0x0038u, (uint8_t)r->d[0]);            /* 0x06D60C move.b d0, $38(a4) */

    push_long(m, r, 0x06D614u);                        /* 0x06D610 jsr 0x6DD0C */
    if (Gl_06DD0C(m, r) < 0)
        return -1;

    return s06D71C(m, r);                              /* 0x06D614 bra.w $6d71c */
}
