/* ROM 0x0B5890: flush pending sprite-slot clears from A5+0x70A2 (0x80 entries)
 * and active per-slot entries from A5+0x7075 (4x8 grid) into DPRAM 0xC00000 via
 * 0x0B55EA, updating the DPRAM write index at 0xC00480. */
#include "gl_auto.h"

/* 0x0B55EA: copy one length-prefixed packet from A5+0x7122 into (A1,D1)&0x3FF. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 + 0x7122u;
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w;

    r->d[0] = 0u;                                      /* 0x0B55EE moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2++);  /* 0x0B55F0 move.b (a2)+, d0 */
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)r->d[0]); /* 0x0B55F2 */
    d0w = (uint16_t)((r->d[0] & 0xFFu) - 1u);          /* 0x0B55F6 subq.w #$1, d0 */
    for (;;) {
        d1w = (uint16_t)(d1w + 1u) & 0x03FFu;          /* 0x0B55FE addq ; 0x0B5600 andi */
        if (d0w == 0u) {                               /* 0x0B5604 dbra d0, $b55fa */
            d0w = 0xFFFFu;
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2++)); /* 0x0B55FA */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[2] = a2;
    r->a[7] += 4u;                                     /* 0x0B5608 rts */
}

int Gl_0B5890(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t saved_sp;
    uint16_t d2w, d3w, d4w;
    uint8_t v;

    push_movem(m, r, 0x071Fu);                         /* 0x0B5890 movem.l d0-d4/a0-a2, -(a7) */
    saved_sp = r->a[7];

    r->a[1] = 0x00C00000u;                             /* 0x0B5894 lea.l $c00000.l, a1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, r->a[1] + 0x0480u) >> 1)); /* 0x0B589A..0x0B589E */
    r->d[3] = 0u;                                      /* 0x0B58A0 moveq #$0, d3 */
    r->d[0] = 0u;                                      /* 0x0B58A2 moveq #$0, d0 */
    d2w = 0x007Fu;                                     /* 0x0B58A4 moveq #$7f, d2 */
    r->d[2] = d2w;

    for (;;) {
        r->a[2] = a5 + 0x70A2u;                        /* 0x0B58A6 lea.l $70a2(a5), a2 */
        v = rd8(m, r->a[2] + (int16_t)(uint16_t)r->d[3]); /* 0x0B58AA move.b (a2, d3.w), d4 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | v;
        if (v != 0u) {                                 /* 0x0B58AE beq.b $b58d4 */
            wr8(m, r->a[2] + (int16_t)(uint16_t)r->d[3], 0u); /* 0x0B58B0 clr.b (a2, d3.w) */

            r->a[2] = a5 + 0x7122u;                    /* 0x0B58B4 */
            wr16(m, r->a[2], 0x0486u);                 /* 0x0B58B8 move.w #$486, (a2)+ */
            wr8(m, r->a[2] + 2u, v);                   /* 0x0B58BC move.b d4, (a2)+ */
            wr8(m, r->a[2] + 3u, 0u);                  /* 0x0B58BE move.b #$0, (a2)+ */
            r->a[2] += 4u;
            push_long(m, r, 0x000B58C6u);              /* 0x0B58C2 bsr.w $b55ea */
            s0B55EA(m, r);

            r->a[2] = a5 + 0x7122u;                    /* 0x0B58C6 */
            wr16(m, r->a[2], 0x0382u);                 /* 0x0B58CA move.w #$382, (a2)+ */
            wr8(m, r->a[2] + 2u, v);                   /* 0x0B58CE move.b d4, (a2)+ */
            r->a[2] += 3u;
            push_long(m, r, 0x000B58D4u);              /* 0x0B58D0 bsr.w $b55ea */
            s0B55EA(m, r);
        }
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 1u)); /* 0x0B58D4 addq.w #$1, d3 */
        if (d2w == 0u) {                               /* 0x0B58D6 dbra d2, $b58a6 */
            d2w = 0xFFFFu;
            break;
        }
        d2w = (uint16_t)(d2w - 1u);
    }

    d2w = 1u;                                          /* 0x0B58DA move.w #$1, d2 */
    d4w = 4u;                                          /* 0x0B58DE move.w #$4, d4 */
    /* 0x0B58E2 bra.b $b5916 */
    while (d4w > 0u) {
        d4w = (uint16_t)(d4w - 1u);                    /* 0x0B5916 dbra d4, $b58e4 */
        d3w = 1u;                                      /* 0x0B58E4 moveq #$1, d3 */
        for (;;) {
            uint16_t idx = (uint16_t)(((int16_t)(d2w - 1u)) << 3); /* 0x0B58E6..0x0B58EC */
            idx = (idx & 0xFF00u) | (uint8_t)(idx + (uint8_t)d3w); /* 0x0B58EE add.b d3, d0 */
            r->a[2] = a5 + 0x7075u + (int16_t)idx;     /* 0x0B58F0 lea.l $7075(a5, d0.w), a2 */
            v = rd8(m, r->a[2]);                       /* 0x0B58F6 move.b (a2), d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | v;
            if (v != 0u) {                             /* 0x0B58F8 beq.b $b590c */
                r->a[2] = a5 + 0x7122u;                /* 0x0B58FA */
                wr16(m, r->a[2], 0x058Fu);             /* 0x0B58FE move.w #$58f, (a2)+ */
                wr8(m, r->a[2] + 2u, (uint8_t)d2w);    /* 0x0B5902 move.b d2, (a2)+ */
                wr8(m, r->a[2] + 3u, (uint8_t)d3w);    /* 0x0B5904 move.b d3, (a2)+ */
                wr8(m, r->a[2] + 4u, v);               /* 0x0B5906 move.b d0, (a2)+ */
                r->a[2] += 5u;
                push_long(m, r, 0x000B590Cu);          /* 0x0B5908 bsr.w $b55ea */
                s0B55EA(m, r);
            }
            d3w = (uint16_t)(d3w + 1u);                /* 0x0B590C addq.w #$1, d3 */
            if (d3w > 8u)                              /* 0x0B590E..0x0B5912 cmpi.w #$8, d3 ; bls */
                break;
        }
        d2w = (uint16_t)(d2w + 1u);                    /* 0x0B5914 addq.w #$1, d2 */
    }

    wr16(m, r->a[1] + 0x0480u, (uint16_t)((uint16_t)r->d[1] << 1)); /* 0x0B591A..0x0B591C */

    /* 0x0B5920 movem.l (a7)+, d0-d4/a0-a2 */
    r->d[0] = rd32(m, saved_sp + 0u);
    r->d[1] = rd32(m, saved_sp + 4u);
    r->d[2] = rd32(m, saved_sp + 8u);
    r->d[3] = rd32(m, saved_sp + 12u);
    r->d[4] = rd32(m, saved_sp + 16u);
    r->a[0] = rd32(m, saved_sp + 20u);
    r->a[1] = rd32(m, saved_sp + 24u);
    r->a[2] = rd32(m, saved_sp + 28u);
    r->a[7] = sp + 4u;                                 /* 0x0B5924 rts */
    return 0;
}
