/* ROM 0x00EF9A: round/stage reset tick.  First drain the pending sound
 * commands (0x0F456E); then, when the "reset request" byte A5+0x21C (0x40821C)
 * is clear or the game mode A5-0x326B (0x404D95) is 2, arm the stop request
 * A5+0x20C8 = 0xFFFF and run the music/stop service 0x045B5C.
 *
 *   PREFIX ONLY (0x00EF9A-0x00EFBA).  The capture bublbob2/work/ram/
 *   fn_00EF9A_* is an explicit-exit capture at 0x00EFBA
 *   (inj.py 00EF9A P_play2500 01B6E0 N=4 MAXF=60 F3_EXIT=0EFBA
 *   F3_INJECT_ABORT=1): its post state is exactly the state after the
 *   0x045B5C return - A5+0x20C4 = 0xFFFF, A5+0x21DC = 3, and *no* screen,
 *   text, line or object-table write at all (0x401948 keeps its live bubble).
 *   The tail (0x0064FA screen reset -> 0x0E9DA -> clear the object list at
 *   0x0EFD4 through 0x017578) is not covered: any capture that reaches it spans
 *   nine frames (0x0064FA clears 64 KiB of pivot RAM, 8 KiB of playfield RAM
 *   and repaints line RAM), and the runner skips every pair whose frame
 *   counter advances.  So this draft stops where the capture stops.
 * Fixed (stack check): added movem.l d0-d4/a0-a3 save/pop (0x0F1F) in s_0F456E. */
#include "bb_auto.h"

/* ROM 0x0F456E: drain the pending sound-command ring at A5-0x72C0: for the
 * five slots (D2 = 1..5) and channels (D3 = 1..8), if the word at
 * A5+0x8E06+... (0x400E06+2i; 0x8E06 is signed, -0x71FA) is set and its byte
 * at A5+0x8DE7+... (0x400DE7+i) is nonzero, clear both, queue
 * 0x058F/D2/D3/cmd and play it (0x0F4238); then write the word at 0xC00480
 * back doubled.  Entered with a movem frame and jumps into the shared tail
 * 0x0F45CA (inside 0x0F4580).  Same helper as src/bb_0D1AD0.c. */
static int s_0F456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1, a2, a3;
    uint32_t sv_d[5], sv_a[4];
    int i;

    for (i = 0; i < 5; i++) sv_d[i] = r->d[i];           /* 0x0F456E movem.l d0-d4/a0-a3 */
    for (i = 0; i < 4; i++) sv_a[i] = r->a[i];
    push_movem(m, r, 0x0F1Fu);
    a1 = 0x00C00000u;                                    /* 0x0F4572 lea $c00000,a1 */
    r->a[1] = a1;                                        /* ring base for 0x0F4238 */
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
            a3 = a5 - 0x71FAu + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 2u; /* 0x0F45E0 */
            a2 = a5 - 0x7219u + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);      /* 0x0F45EA */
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
    r->a[7] += 36u;
    r->a[7] += 4u;                                       /* 0x0F4622 rts */
    return 0;
}

int Bb_00EF9A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000EFA0u);               /* 0x00EF9A jsr $f456e.l */
    if (s_0F456E(m, r) < 0)
        return -1;
    if (rd8(m, r->a[5] + 0x21Cu) == 0u) {       /* 0x00EFA0 tst.b $21c(a5) ; beq */
        /* 0x00EFAE */
    } else if (rd8(m, r->a[5] - 0x326Bu) != 2u) { /* 0x00EFA6 cmpi.b #2 ; bne */
        goto skip;
    }
    wr16(m, r->a[5] + 0x20C8u, 0xFFFFu);        /* 0x00EFAE move.w #$ffff,$20c8(a5) */
    push_long(m, r, 0x0000EFBAu);               /* 0x00EFB4 jsr $45b5c.l */
    if (Bb_045B5C(m, r) < 0)
        return -1;
skip:
    /* 0x00EFBA jsr $64fa.l ; 0x00EFC0 jsr $e9da(pc) ;
     * 0x00EFC4 pea.l $efd4(pc) ; 0x00EFC8 jsr $17578.l ; 0x00EFD2 rts.
     * Not covered by the capture (see the header): stop at the capture exit,
     * which also means no rts pop (SP = entry). */
    return 0;
}
