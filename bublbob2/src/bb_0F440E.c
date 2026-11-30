/* ROM 0x0F440E: sound command type 2 (A0 = command bytes after the type):
 * slot (row (A0)-1, column 2(A0)): if a note is pending in the 8x8 tables
 * (word A5-0x71FA, byte A5-0x7219) queue 05 8F <row> <col> <byte>; then
 * queue 06 8D <row> <col> 3(A0) 4(A0) and 06 8E <row> <col> 5(A0) 1(A0)
 * (all through 0x0F4238), store 5(A0) as the slot byte and 6(A0) as its
 * duration (x60 frames; 0 means 1, negative kept as is) in the slot word. */
#include "bb_auto.h"

static void push32(const f3mem_t *m, f3regs_t *r, uint32_t v) { r->a[7] -= 4u; wr32(m, r->a[7], v); }

/* A5-0x72C0 = n bytes (big-endian word + bytes), then 0x0F4238 */
static void queue(const f3mem_t *m, f3regs_t *r, uint16_t w, const uint8_t *b, int n, uint32_t ret)
{
    uint32_t a2 = r->a[5] - 0x72C0u;
    int i;

    wr16(m, a2, w);
    for (i = 0; i < n; i++)
        wr8(m, a2 + 2u + (uint32_t)i, b[i]);
    r->a[2] = a2 + 2u + (uint32_t)n;
    push32(m, r, ret);                          /* bsr.w 0x0F4238 */
    Bb_0F4238(m, r);
}

int Bb_0F440E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5];
    uint32_t d0, pw, pb;
    uint8_t b[4];

    d0 = rd8(m, a0);                            /* 0x0F440E moveq ; move.b (a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x0F4412 subi.w #1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 << 3); /* 0x0F4416 asl.w #3 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u)); /* 0x0F4418 add.b 2(a0),d0 */
    pw = a5 - 0x71FAu + (uint32_t)((int32_t)(int16_t)d0 * 2); /* $8e06(a5,d0.w*2) */
    pb = a5 - 0x7219u + (uint32_t)(int32_t)(int16_t)d0;       /* $8de7(a5,d0.w) */
    push32(m, r, pw);                           /* 0x0F441C pea */
    push32(m, r, pb);                           /* 0x0F4422 pea */
    if (rd16(m, pw) != 0u) {                    /* 0x0F4428 tst.w ; beq */
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, pb);   /* 0x0F4430 move.b ; beq */
        if ((uint8_t)d0 != 0u) {
            b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 2u); b[2] = (uint8_t)d0;
            r->d[0] = d0;
            queue(m, r, 0x058Fu, b, 3, 0x000F444Cu); /* 0x0F4438-0x0F4448 */
            d0 = r->d[0];
        }
    }
    r->d[0] = d0;
    b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 2u); b[2] = rd8(m, a0 + 3u); b[3] = rd8(m, a0 + 4u);
    queue(m, r, 0x068Du, b, 4, 0x000F4466u);    /* 0x0F444C-0x0F4462 */
    b[0] = rd8(m, a0); b[1] = rd8(m, a0 + 2u); b[2] = rd8(m, a0 + 5u); b[3] = rd8(m, a0 + 1u);
    queue(m, r, 0x068Eu, b, 4, 0x000F4480u);    /* 0x0F4466-0x0F447C */
    pb = rd32(m, r->a[7]); r->a[7] += 4u;       /* 0x0F4480 movea.l (a7)+,a2 */
    wr8(m, pb, rd8(m, a0 + 5u));                /* 0x0F4482 */
    pw = rd32(m, r->a[7]); r->a[7] += 4u;       /* 0x0F4486 movea.l (a7)+,a2 */
    d0 = rd8(m, a0 + 6u);                       /* 0x0F4488 moveq ; move.b 6(a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(uint8_t)d0; /* 0x0F448E ext.w */
    if (!(d0 & 0x8000u)) {                      /* 0x0F4490 bmi 0x0F449A */
        if ((uint16_t)d0 == 0u)                 /* 0x0F4492 bne */
            d0 = 1u;                            /* 0x0F4494 moveq #1 */
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 60); /* 0x0F4496 muls.w #$3c */
    }
    wr16(m, pw, (uint16_t)d0);                  /* 0x0F449A */
    r->d[0] = d0;
    r->a[2] = pw;
    r->a[7] += 4u;                              /* 0x0F449C rts */
    return 0;
}
