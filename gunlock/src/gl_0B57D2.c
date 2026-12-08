/* ROM 0x0B57D2: dispatch a sprite-slot record (index argument word) on its first
 * byte: 0/1 queue two 0x486/0x382 list commands, 2 queues the 0x58F command of
 * 0x0B584C, 3/4 do nothing; then double the video scroll word at 0xC00480. */
#include "gl_auto.h"

static void s0B55EA(const f3mem_t *m, f3regs_t *r);
static int s0B5814(const f3mem_t *m, f3regs_t *r);
static int s0B584C(const f3mem_t *m, f3regs_t *r);

int Gl_0B57D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, a0;
    uint16_t d0w, d1w, sel;

    /* 0x0B57D2  movem.l d0-d2/a0-a2,-(a7)  (6 longs, A0 lowest of the A's) */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    /* 0x0B57D6  move.w $1c(a7),d0  (stack argument above the saved frame) */
    d0w = rd16(m, r->a[7] + 0x1Cu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0B57DA  lea.l $c00000.l,a1 ; 0x0B57E0 move.w $480(a1),d1 ; 0x0B57E4 lsr.w #$1,d1 */
    a1 = 0x00C00000u;
    r->a[1] = a1;
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    /* 0x0B57E6  movea.l $709c(a5),a0 ; 0x0B57EA movea.l (a0,d0.w*4),a0 */
    a0 = rd32(m, r->a[5] + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u);
    /* 0x0B57EE  moveq #$0,d0 ; 0x0B57F0 move.b (a0)+,d0 */
    r->d[0] = 0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);
    a0 += 1u;
    r->a[0] = a0;
    /* 0x0B57F2  move.w $b580a(pc,d0.w*2),d0  (brief ext word 0x0216: index D0.w,
     * scale 2, d8=0x16 -> word table at 0x0B580A; the entries are byte offsets
     * into the same base for the jsr below) */
    sel = rd16(m, 0x0B580Au + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | sel;
    /* 0x0B57F6  nop ; 0x0B57F8 nop ; 0x0B57FA jsr $b580a(pc,d0.w) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | sel;
    if (sel == 0x000Au) {
        push_long(m, r, 0x0B57FEu);               /* 0x0B57FA jsr $b5814 */
        if (s0B5814(m, r) < 0)
            return -1;
    } else if (sel == 0x0042u) {
        push_long(m, r, 0x0B57FEu);
        if (s0B584C(m, r) < 0)
            return -1;
    } else if (sel != 0x0072u) {
        return -1;                                /* unknown dispatch target */
    }

    /* 0x0B57FE  add.w d1,d1 ; 0x0B5800 move.w d1,$480(a1)
     * (D1 was incremented by the 0x0B55EA expansions called above) */
    d1w = (uint16_t)r->d[1];
    d1w = (uint16_t)(d1w + d1w);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    wr16(m, a1 + 0x0480u, d1w);

    /* 0x0B5804  movem.l (a7)+,d0-d2/a0-a2 ; 0x0B5808 rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;
    return 0;
}

/* 0x0B5814: sprite-slot handler 0/1 of the table at 0x0B580A (entered by the
 * jsr (d8,pc,d0.w) in 0x0B57D2, ends at the shared rts at 0x0B584A). */
static int s0B5814(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a2;
    uint16_t d0w;

    /* 0x0B5814  moveq #$0,d0 ; 0x0B5816 move.b (a0),d0 ; 0x0B5818 andi.b #$7f,d0 */
    r->d[0] = 0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]);
    d0w = (uint16_t)(r->d[0] & 0x007Fu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0B581C  lea.l $70a2(a5),a2 ; 0x0B5820 move.b (a2,d0.w),d2 ; 0x0B5824 beq */
    a2 = a5 + 0x70A2u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a2 + d0w);
    if ((r->d[2] & 0xFFu) == 0u) {
        r->a[7] = sp + 4u;                        /* 0x0B584A rts */
        return 0;
    }
    /* 0x0B5826  clr.b (a2,d0.w) */
    wr8(m, a2 + d0w, 0u);
    /* 0x0B582A  lea.l $7122(a5),a2 ; 0x0B582E move.w #$486,(a2)+ */
    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x0486u);
    a2 += 2u;
    /* 0x0B5832  move.b d2,(a2)+ ; 0x0B5834 move.b #$0,(a2)+ */
    wr8(m, a2, (uint8_t)r->d[2]);
    a2 += 1u;
    wr8(m, a2, 0u);
    a2 += 1u;
    r->a[2] = a2;
    /* 0x0B5838  bsr.w $b55ea */
    push_long(m, r, 0x0B583Cu);
    s0B55EA(m, r);
    /* 0x0B583C  lea.l $7122(a5),a2 ; 0x0B5840 move.w #$382,(a2)+ */
    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x0382u);
    a2 += 2u;
    /* 0x0B5844  move.b d2,(a2)+ */
    wr8(m, a2, (uint8_t)r->d[2]);
    a2 += 1u;
    r->a[2] = a2;
    /* 0x0B5846  bsr.w $b55ea ; 0x0B584A rts */
    push_long(m, r, 0x0B584Au);
    s0B55EA(m, r);
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x0B584C: sprite-slot handler 2 of the table at 0x0B580A; clears the per-slot
 * byte at A5+0x7075[k] and queues its 0x58F list command. */
static int s0B584C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t a2;

    d0 = 0u;                                       /* 0x0B584C moveq #$0,d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);          /* 0x0B584E move.b (a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 1u);  /* 0x0B5850 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) << 3);  /* 0x0B5854 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) + rd8(m, a0 + 2u)); /* 0x0B5856 */
    r->d[0] = d0;
    a2 = a5 + 0x7075u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0B585A */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);          /* 0x0B5860 move.b (a2),d0 */
    r->d[0] = d0;
    if ((d0 & 0xFFu) == 0u) {
        r->a[7] = sp + 4u;                         /* 0x0B587A rts */
        return 0;
    }
    wr8(m, a2, 0u);                                /* 0x0B5864 clr.b (a2) */
    a2 = a5 + 0x7122u;                             /* 0x0B5866 lea */
    wr16(m, a2, 0x058Fu);                          /* 0x0B586A move.w #$58f,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                        /* 0x0B586E move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                   /* 0x0B5870 */
    a2 += 1u;
    wr8(m, a2, (uint8_t)d0);                       /* 0x0B5874 move.b d0,(a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x0B587Au);                    /* 0x0B5876 bsr.w $b55ea */
    s0B55EA(m, r);
    r->a[7] = sp + 4u;                             /* 0x0B587A rts */
    return 0;
}

/* 0x0B55EA: expand the sprite list at A5+0x7122 into A1+D1.w, one byte per
 * entry, walking D1 modulo 0x400; leaves D0 = 0xFFFF, A2 past the list. */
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
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)r->d[0]); /* 0x0B55F2 */
    d0w = (uint16_t)((r->d[0] & 0xFFu) - 1u);      /* 0x0B55F6 subq.w #$1,d0 */
    for (;;) {
        d1w = (uint16_t)(d1w + 1u) & 0x03FFu;      /* 0x0B55FE addq ; 0x0B5600 andi */
        if (d0w == 0u) {                           /* 0x0B5604 dbra d0,$b55fa */
            d0w = 0xFFFFu;
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2)); /* 0x0B55FA */
        a2 += 1u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[2] = a2;
    r->a[7] += 4u;                                 /* 0x0B5608 rts */
}
