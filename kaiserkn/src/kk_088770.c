/* ROM 0x088770: bouncing sprite task prologue (initializes stack frame, ticks script via Kk_0888FA while (A5+0x760C)==0 yielding at 0x000A86, then spawns effect via Kk_08A690 and exits to 0x088868). */
#include "kk_auto.h"

/* ROM 0x087514: initialize 6-byte animation script header at A2 from A0 - 4. */
static void sKk_087514(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0] - 4u;                                    /* 0x087514 subq.l #$4, a0 */
    r->a[0] = a0;
    wr32(m, r->a[2], a0);                                          /* 0x087516 move.l a0, (a2) */
    wr16(m, r->a[2] + 4u, 0u);                                     /* 0x087518 clr.w $4(a2) */
    r->a[7] += 4u;                                                 /* 0x08751C rts */
}

int Kk_088770(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d2w, d3w, d1w;

    switch (r->pc) {
    case 0x088770u: goto L_088770;
    case 0x0887B8u: goto L_0887B8;
    default: return -1;
    }

L_088770:
    push_long(m, r, r->a[6]);                                      /* 0x088770 link.w a6, #$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 0x20u;
    wr32(m, a6 - 0x20u, 0x00A00000u);                              /* 0x088774 move.l #$a00000, -$20(a6) */
    wr32(m, a6 - 0x1Cu, 0x00250000u);                              /* 0x08877C move.l #$250000, -$1c(a6) */
    wr16(m, a6 - 0x14u, 0x0025u);                                  /* 0x088784 move.w #$25, -$14(a6) */
    wr16(m, a6 - 0x18u, 0x0002u);                                  /* 0x08878A move.w #$2, -$18(a6) */
    wr8(m, a6 - 0x16u, 0x00u);                                     /* 0x088790 sf.b -$16(a6) */
    wr16(m, a6 - 0x12u, 0xFFFEu);                                  /* 0x088794 move.w #$fffe, -$12(a6) */
    wr16(m, a6 - 0x10u, 0x0001u);                                  /* 0x08879A move.w #$1, -$10(a6) */
    r->a[0] = 0x0008895Cu;                                         /* 0x0887A0 lea.l $8895c(pc), a0 */
    r->a[2] = a6 - 6u;                                             /* 0x0887A4 lea.l -$6(a6), a2 */
    push_long(m, r, 0x000887ACu);                                  /* 0x0887A8 jsr $87514(pc) */
    sKk_087514(m, r);

L_0887AC:
    push_long(m, r, 0x000887B0u);                                  /* 0x0887AC jsr $888fa(pc) */
    if (Kk_0888FA(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x0887B0 move.w #$1, -(a7) */
    push_long(m, r, 0x000887B8u);                                  /* 0x0887B4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0887B8:
    r->a[7] += 2u;                                                 /* 0x0887B8 addq.l #$2, a7 */
    if (rd8(m, r->a[5] + 0x760Cu) == 0u) {                         /* 0x0887BA..0x0887BE tst.b $760c(a5) ; beq.b $887ac */
        goto L_0887AC;
    }
    d2w = rd16(m, a6 - 0x20u);                                     /* 0x0887C0 move.w -$20(a6), d2 */
    d3w = rd16(m, a6 - 0x1Cu);                                     /* 0x0887C4 move.w -$1c(a6), d3 */
    d1w = rd16(m, a6 - 0x14u);                                     /* 0x0887C8 move.w -$14(a6), d1 */
    d2w = (uint16_t)(d2w + 8u);                                    /* 0x0887CC addq.w #$8, d2 */
    d3w = (uint16_t)(d3w + 0x44u);                                 /* 0x0887CE addi.w #$44, d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], 0x0004u);                          /* 0x0887D2 move.w #$4, d4 */
    r->d[5] = set_word(r->d[5], 0x020Cu);                          /* 0x0887D6 move.w #$20c, d5 */
    r->a[1] = 0x0008A6C4u;                                         /* 0x0887DA lea.l $8a6c4(pc), a1 */
    push_long(m, r, 0x000887E2u);                                  /* 0x0887DE jsr $8a690(pc) */
    if (Kk_08A690(m, r) < 0) {
        return -1;
    }
    wr8(m, a6 - 0x16u, 0xFFu);                                     /* 0x0887E2 st.b -$16(a6) */
    r->d[7] = 9u;                                                  /* 0x0887E6 moveq #$9, d7 */
    r->pc = 0x00088868u;                                           /* 0x0887E8 bra.w $88868 */
    return 0;
}
