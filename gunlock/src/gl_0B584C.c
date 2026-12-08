/* ROM 0x0B584C: look up the per-slot byte at A5+0x7075 indexed by
 * ((A0[0]-1)<<3) + A0[2]; if that slot is non-zero, clear it and queue a 0x58F
 * sprite-list command (slot byte, sub-byte, count) through 0x0B55EA. */
#include "gl_auto.h"

static void s0B55EA(const f3mem_t *m, f3regs_t *r);

int Gl_0B584C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t a2;

    /* 0x0B584C  moveq #$0,d0  (whole long) */
    d0 = 0u;
    /* 0x0B584E  move.b (a0),d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);
    /* 0x0B5850  subi.w #$1,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 1u);
    /* 0x0B5854  asl.w #$3,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) << 3);
    /* 0x0B5856  add.b $2(a0),d0  (byte add: no carry into bit 8) */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) + rd8(m, a0 + 2u));
    r->d[0] = d0;
    /* 0x0B585A  lea.l $7075(a5,d0.w),a2 */
    a2 = a5 + 0x7075u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    r->a[2] = a2;
    /* 0x0B5860  move.b (a2),d0 ; 0x0B5862 beq.b $b587a */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);
    r->d[0] = d0;
    if ((d0 & 0xFFu) == 0u) {
        r->a[7] = sp + 4u;                        /* 0x0B587A rts */
        return 0;
    }
    /* 0x0B5864  clr.b (a2) */
    wr8(m, a2, 0u);
    /* 0x0B5866  lea.l $7122(a5),a2 ; 0x0B586A move.w #$58f,(a2)+ */
    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x058Fu);
    a2 += 2u;
    /* 0x0B586E  move.b (a0),(a2)+ ; 0x0B5870 move.b $2(a0),(a2)+ ; 0x0B5874 move.b d0,(a2)+ */
    wr8(m, a2, rd8(m, a0));
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));
    a2 += 1u;
    wr8(m, a2, (uint8_t)d0);
    a2 += 1u;
    r->a[2] = a2;
    /* 0x0B5876  bsr.w $b55ea */
    push_long(m, r, 0x0B587Au);
    s0B55EA(m, r);
    /* 0x0B587A  rts */
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x0B55EA: expand the sprite list just built at A5+0x7122 into the video
 * register window at A1+D1.w, one byte per entry, walking D1 modulo 0x400. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 + 0x7122u;
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w;

    r->d[0] = 0u;                                  /* 0x0B55EE moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2); /* 0x0B55F0 move.b (a2)+,d0 */
    a2 += 1u;
    /* 0x0B55F2  move.b d0,(a1,d1.w) */
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)r->d[0]);
    /* 0x0B55F6  subq.w #$1,d0 */
    d0w = (uint16_t)((r->d[0] & 0xFFu) - 1u);
    for (;;) {
        /* 0x0B55FE addq.w #$1,d1 ; 0x0B5600 andi.w #$3ff,d1 */
        d1w = (uint16_t)(d1w + 1u) & 0x03FFu;
        /* 0x0B5604 dbra d0,$b55fa */
        if (d0w == 0u) {
            d0w = 0xFFFFu;
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
        /* 0x0B55FA move.b (a2)+,(a1,d1.w) */
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2));
        a2 += 1u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[2] = a2;
    /* 0x0B5608 rts */
    r->a[7] += 4u;
}
