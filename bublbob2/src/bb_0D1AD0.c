/* ROM 0x0D1AD0: reset the stage state: pop the two stack args, clear the mode
 * words at A5+0x49C/0x49E and the "portrait/select" flags, reinitialise the
 * object pools (0x0A999E) and the score/HUD counters, arm the 30-frame
 * countdown (A5+0x6F22) and flush the pending sound commands through 0x0F456E.
 * Ends by pushing the yield argument; the Line-A 0xA010 at 0x0D1BA0 is outside
 * the captured function.
 * Fixed: model the 0F456E movem.l d0-d4/a0-a3 frame and pop it (was saved only in locals). */
#include "bb_auto.h"

/* ROM 0x0F456E: drain the pending sound-command ring at A5-0x72C0: for the
 * five slots (D2 = 1..5) and channels (D3 = 1..8), if the word at
 * A5+0x8E06+... is set and its byte at A5+0x8DE7+... is nonzero, clear both,
 * queue 0x058F/D2/D3/cmd and play it (0x0F4238); then write the halved word
 * at 0xC00480 back. It is entered with a movem frame and branches into
 * 0x0F45CA (inside 0x0F4580). */
static int s_0F456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1, a2, a3;
    uint32_t sv_d[5], sv_a[4];
    int i;

    for (i = 0; i < 5; i++) sv_d[i] = r->d[i];           /* 0x0F456E movem.l d0-d4/a0-a3 */
    for (i = 0; i < 4; i++) sv_a[i] = r->a[i];
    push_movem(m, r, 0x0F1Fu);                           /* 0x0F456E movem.l d0-d4/a0-a3,-(a7) */
    a1 = 0x00C00000u;                                    /* 0x0F4572 lea $c00000,a1 */
    r->a[1] = a1;                                        /* A1 is the ring base for 0x0F4238 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a1 + 0x480u); /* 0x0F4578 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] & 0xFFFFu) >> 1); /* 0x0F457C */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 1u;              /* 0x0F45CA move.w #$1,d2 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 4u;              /* 0x0F45CE move.w #$4,d4 */
    for (;;) {                                           /* 0x0F4614 dbra d4,$0F45D4 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 1u;          /* 0x0F45D4 moveq #1,d3 */
        for (;;) {                                       /* 0x0F45D6 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[2] & 0xFFFFu); /* move.w d2,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) |
                      (uint16_t)((r->d[0] & 0xFFFFu) - 1u);          /* subi.w #1,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) |
                      (uint16_t)((r->d[0] & 0xFFFFu) << 3);          /* asl.w #$3,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) |
                      (uint8_t)((r->d[0] & 0xFFu) + (r->d[3] & 0xFFu)); /* add.b d3,d0 */
            a3 = a5 - 0x71FAu + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 2u; /* 0x0F45E0 $8e06(a5,d0.w*2) */
            a2 = a5 - 0x7219u + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);      /* 0x0F45EA $8de7(a5,d0.w) */
            if (rd16(m, a3) != 0u) {                     /* 0x0F45E6 tst.w (a3) ; beq */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2); /* 0x0F45F0 move.b (a2),d0 */
                if ((r->d[0] & 0xFFu) != 0u) {           /* 0x0F45F2 beq */
                    wr16(m, a3, 0u);                     /* 0x0F45F4 clr.w (a3) */
                    wr8(m, a2, 0u);                      /* 0x0F45F6 clr.b (a2) */
                    a2 = a5 - 0x72C0u;                   /* 0x0F45F8 lea -$72c0(a5),a2 */
                    wr16(m, a2, 0x058Fu); a2 += 2u;      /* 0x0F45FC move.w #$58f,(a2)+ */
                    wr8(m, a2, (uint8_t)(r->d[2] & 0xFFu)); a2 += 1u; /* 0x0F4600 */
                    wr8(m, a2, (uint8_t)(r->d[3] & 0xFFu)); a2 += 1u; /* 0x0F4602 */
                    wr8(m, a2, (uint8_t)(r->d[0] & 0xFFu)); a2 += 1u; /* 0x0F4604 */
                    r->a[2] = a2; r->a[3] = a3;
                    push_long(m, r, 0x000F460Au);    /* 0x0F4606 bsr.w 0x0F4238 */
                    if (Bb_0F4238(m, r) < 0)
                        return -1;
                }
            }
            r->d[3] = (r->d[3] & 0xFFFF0000u) |         /* 0x0F460A addq.w #$1,d3 */
                      (uint16_t)((r->d[3] & 0xFFFFu) + 1u);
            if ((r->d[3] & 0xFFFFu) > 8u)                /* 0x0F460C cmpi.w #$8,d3 ; bls */
                break;
        }
        r->d[2] = (r->d[2] & 0xFFFF0000u) |             /* 0x0F4612 addq.w #$1,d2 */
                  (uint16_t)((r->d[2] & 0xFFFFu) + 1u);
        r->d[4] = (r->d[4] & 0xFFFF0000u) |             /* 0x0F4614 dbra d4,$0F45D4 */
                  (uint16_t)((r->d[4] & 0xFFFFu) - 1u);
        if ((r->d[4] & 0xFFFFu) == 0xFFFFu)
            break;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) |                 /* 0x0F4618 add.w d1,d1 */
              (uint16_t)((r->d[1] & 0xFFFFu) + (r->d[1] & 0xFFFFu));
    wr16(m, a1 + 0x480u, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0F461A move.w d1,$480(a1) */
    for (i = 0; i < 5; i++) r->d[i] = sv_d[i];          /* 0x0F461E movem.l (a7)+ */
    for (i = 0; i < 4; i++) r->a[i] = sv_a[i];
    r->a[7] += 0x24u;                                    /* 0x0F461E movem.l (a7)+,d0-d4/a0-a3 */
    r->a[7] += 4u;                                       /* 0x0F4622 rts */
    return 0;
}

int Bb_0D1AD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 8u;                             /* 0x0D1AD0 addq.l #$8,a7 */
    push_long(m, r, 0x000D1AD8u);              /* 0x0D1AD2 jsr 0x00EDB8 */
    if (Bb_00EDB8(m, r) < 0)
        return -1;
    wr16(m, a5 + 0x49Cu, 0u);                  /* 0x0D1AD8 */
    wr16(m, a5 + 0x49Eu, 0u);                  /* 0x0D1ADE */
    wr8(m, a5 + 0x1F6u, 0u);                   /* 0x0D1AE4 */
    wr8(m, a5 + 0x1F7u, 0u);                   /* 0x0D1AEA */
    wr8(m, a5 + 0x1F8u, 0u);                   /* 0x0D1AF0 */
    wr16(m, a5 + 0x18Cu, 0u);                  /* 0x0D1AF6 */
    wr16(m, a5 + 0x102u, 0u);                  /* 0x0D1AFC */
    wr8(m, a5 + 0x1FBu, 1u);                   /* 0x0D1B02 */
    push_long(m, r, 0x000D1B0Eu);              /* 0x0D1B08 jsr 0x00D49A */
    if (Bb_00D49A(m, r) < 0)
        return -1;
    wr32(m, a5 + 0x272u, 0xFFFFFFFFu);         /* 0x0D1B0E */
    push_long(m, r, 0x000D1B1Cu);              /* 0x0D1B16 jsr 0x0F456E */
    if (s_0F456E(m, r) < 0)
        return -1;
    push_long(m, r, 0x000D1B22u);              /* 0x0D1B1C jsr 0x043378 */
    if (Bb_043378(m, r) < 0)
        return -1;
    push_long(m, r, 0x000D1B28u);              /* 0x0D1B22 jsr 0x0A999E */
    if (Bb_0A999E(m, r) < 0)
        return -1;
    wr16(m, a5 + 0x35Au, 0u);                  /* 0x0D1B28 */
    wr16(m, a5 + 0x36Cu, 0u);                  /* 0x0D1B2E */
    wr32(m, a5 + 0x35Cu, 0u);                  /* 0x0D1B34 */
    wr32(m, a5 + 0x360u, 0u);                  /* 0x0D1B3C */
    wr32(m, a5 + 0x364u, 0u);                  /* 0x0D1B44 */
    wr32(m, a5 + 0x368u, 0u);                  /* 0x0D1B4C */
    wr16(m, a5 + 0x6F1Cu, 0u);                 /* 0x0D1B54 clr.w */
    wr8(m, a5 + 0x6F1Eu, 0u);                  /* 0x0D1B58 clr.b */
    wr8(m, a5 + 0x6F1Fu, 0u);                  /* 0x0D1B5C clr.b */
    wr16(m, a5 + 0x6F22u, 0x001Eu);            /* 0x0D1B60 */
    wr16(m, a5 + 0x6F24u, 0x0384u);            /* 0x0D1B66 */
    wr8(m, a5 + 0x6F26u, 0u);                  /* 0x0D1B6C clr.b */
    wr16(m, a5 + 0x6F20u, 0u);                 /* 0x0D1B70 clr.w */
    wr16(m, a5 + 0x6E80u, 0u);                 /* 0x0D1B74 clr.w */
    wr16(m, a5 + 0x6E82u, 0u);                 /* 0x0D1B78 clr.w */
    wr8(m, a5 + 0x6CE5u, 0u);                  /* 0x0D1B7C clr.b */
    push_long(m, r, 0x000D1B84u);              /* 0x0D1B80 bsr.w 0x0D1E90 */
    if (Bb_0D1E90(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x1FEu, 0u);                   /* 0x0D1B84 */
    wr8(m, a5 + 0x1FFu, 0u);                   /* 0x0D1B8A */
    wr16(m, a5 + 0x1E4u, 0u);                  /* 0x0D1B90 clr.w $1e4(a5) */
    wr32(m, a5 + 0x28Au, 0u);                  /* 0x0D1B94 clr.l $28a(a5) */
    wr32(m, a5 + 0x28Eu, 0u);                  /* 0x0D1B98 clr.l $28e(a5) */
    push_word(m, r, 0x0001u);                  /* 0x0D1B9C move.w #$1,-(a7) */
    return 0;                                  /* capture post = 0x0D1BA0 */
}
