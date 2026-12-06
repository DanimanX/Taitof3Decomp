/* ROM 0x0EF318: step the sound-driver test pattern (Bb_0EDC68) and dispatch on
 * Fixed: D2 - Bb_0EDC68's last rotate count (move.b $b(a0),d2) is left in D2.
 * bits 4-5 of the new byte A5-0x735E to one of four handlers (0x0EF392,
 * 0x0EF3B2, 0x0EF36A, 0x0EF2B6), then draw the "STYLE/HPOS/VPOS/COLOR" debug
 * line (Bb_0EF3E2) and advance its blink state (0x0EF350). */
#include "bb_auto.h"

/* Line-A dispatcher 0x0EA2BC: frame with the caller's arguments at A6+0xC,
 * D0/A0 saved at A6-8/A6-4, handler called, D0/A0 reloaded. */
static int sLineA(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);
    if (handler(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = frame + 12u;
    return 0;
}

/* 0xEF2B6: LineFx 3D row blit request (Line-A 0xA023 -> Bb_0EF440), reset the
 * record at A5-0x737E and reload the 0x14-byte control block from 0x0EF304. */
static int sub_0EF2B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0;

    push_long(m, r, a5 - 0x737Eu);             /* 0x0EF2B6 pea.l -$737e(a5) */
    push_word(m, r, 0x0001u);                  /* 0x0EF2BA move.w #$1,-(a7) */
    push_word(m, r, 0x0020u);                  /* 0x0EF2BE move.w #$20,-(a7) */
    push_word(m, r, 0x0000u);                  /* 0x0EF2C2 move.w #0,-(a7) */
    push_word(m, r, 0x0000u);                  /* 0x0EF2C6 move.w #0,-(a7) */
    if (sLineA(m, r, 0x000EF2CCu, Bb_0EF440) < 0) /* 0x0EF2CA dc.w $a023 */
        return -1;
    r->a[7] += 12u;                            /* 0x0EF2CE adda.w #$c,a7 */
    a0 = a5 - 0x737Eu;                         /* 0x0EF2D2 lea.l -$737e(a5),a0 */
    r->a[0] = a0;
    wr16(m, a0 + 0x06u, 0x00A0u);              /* 0x0EF2D6 */
    wr16(m, a0 + 0x0Au, 0x0070u);              /* 0x0EF2DC */
    wr8(m, a0 + 0x0Eu, 0u);                    /* 0x0EF2E2 */
    wr16(m, a0 + 0x10u, 0u);                   /* 0x0EF2E6 */
    wr16(m, a0 + 0x04u, 0u);                   /* 0x0EF2EA */
    wr8(m, a0 + 0x00u, 0x8Cu);                 /* 0x0EF2EE move.b #$8c,(a0) */
    a0 = a5 - 0x735Eu;                         /* 0x0EF2F2 lea.l -$735e(a5),a0 */
    r->a[0] = a0;
    r->a[1] = 0x000EF304u;                     /* 0x0EF2F6 lea.l $ef304(pc),a1 */
    r->d[0] = 0x0013u;                         /* 0x0EF2FA moveq #$13,d0 (full long) */
    for (;;) {                                 /* 0x0EF2FC move.b (a1)+,(a0)+ ; dbra d0 */
        wr8(m, a0, rd8(m, r->a[1]));
        a0 += 1u;
        r->a[1] += 1u;
        if ((uint16_t)r->d[0] == 0u)
            break;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 1u);
    }
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                             /* 0x0EF302 rts */
    return 0;
}

/* 0xEF350: blink the debug line: count A0+0x1F, clear bit 2 of A0 and set it
 * again unless bit 4 of the counter is set. */
static int sub_0EF350(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x737Eu;

    r->a[0] = a0;                              /* 0x0EF350 lea -$737e(a5),a0 */
    wr8(m, a0 + 0x1Fu, (uint8_t)(rd8(m, a0 + 0x1Fu) + 1u)); /* 0x0EF354 addq.b #1,$1f(a0) */
    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u)); /* 0x0EF358 bclr.b #2,(a0) */
    if ((rd8(m, a0 + 0x1Fu) & 0x10u) == 0u)     /* 0x0EF35C-0x0EF362 btst.b #4,$1f(a0) */
        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u)); /* 0x0EF364 bset.b #2,(a0) */
    r->a[7] += 4u;                             /* 0x0EF368 rts */
    return 0;
}

int Bb_0EF318(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], idx;

    r->a[0] = a5 - 0x735Eu;                    /* 0x0EF318 lea.l -$735e(a5),a0 */
    push_long(m, r, 0x000EF322u);              /* 0x0EF31C jsr $edc68 */
    if (Bb_0EDC68(m, r) < 0)
        return -1;
    /* 0x0EDC9C move.b $b(a0),d2: Bb_0EDC68 keeps its last rotate count in a
     * local, the ROM leaves it in D2 (word-preserving byte write). */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a5 - 0x735Eu + 0x0Bu);
    r->a[0] = a5 - 0x737Eu;                    /* 0x0EF322 lea.l -$737e(a5),a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x735Eu); /* 0x0EF326 move.b */
    idx = (r->d[0] >> 4) & 3u;                 /* 0x0EF32A bfextu d0{26:2},d0 */
    r->d[0] = idx;
    push_long(m, r, 0x000EF334u);              /* 0x0EF32E jsr ([$ef340,pc,d0.w*4]) */
    {
        static const uint32_t table[4] = {
            0x000EF392u, 0x000EF3B2u, 0x000EF36Au, 0x000EF2B6u
        };
        int rc;
        switch (table[idx]) {
        case 0x000EF392u: rc = Bb_0EF392(m, r); break;
        case 0x000EF3B2u: rc = Bb_0EF3B2(m, r); break;
        case 0x000EF36Au: rc = Bb_0EF36A(m, r); break;
        default:          rc = sub_0EF2B6(m, r); break;
        }
        if (rc < 0)
            return -1;
    }
    r->a[0] = a5 - 0x737Eu;                    /* 0x0EF336 bsr.w $ef3e2 (own lea) */
    push_long(m, r, 0x000EF33Au);
    if (Bb_0EF3E2(m, r) < 0)
        return -1;
    push_long(m, r, 0x000EF33Eu);              /* 0x0EF33A bsr.w $ef350 */
    if (sub_0EF350(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0EF33E rts */
    return 0;
}
