/* ROM 0x0887EC: bouncing sprite task prologue (initializes stack frame, ticks script via Kk_0888FA while (A5+0x760C)<2 yielding at 0x000A86, then spawns effect via Kk_08A690 and exits to 0x088868). */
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

int Kk_0887EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d2w, d3w, d1w;

    switch (r->pc) {
    case 0x0887ECu: goto L_0887EC;
    case 0x088832u: goto L_088832;
    default: return -1;
    }

L_0887EC:
    push_long(m, r, r->a[6]);                                      /* 0x0887EC link.w a6, #$ffe0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 0x20u;
    wr32(m, a6 - 0x20u, 0x00500000u);                              /* 0x0887F0 move.l #$500000, -$20(a6) */
    wr32(m, a6 - 0x1Cu, 0x00290000u);                              /* 0x0887F8 move.l #$290000, -$1c(a6) */
    wr16(m, a6 - 0x14u, 0x0029u);                                  /* 0x088800 move.w #$29, -$14(a6) */
    wr16(m, a6 - 0x18u, 0x0001u);                                  /* 0x088806 move.w #$1, -$18(a6) */
    wr8(m, a6 - 0x16u, 0xFFu);                                     /* 0x08880C st.b -$16(a6) */
    wr16(m, a6 - 0x12u, 0x0003u);                                  /* 0x088810 move.w #$3, -$12(a6) */
    wr16(m, a6 - 0x10u, 0x0000u);                                  /* 0x088816 clr.w -$10(a6) */
    r->a[0] = 0x0008896Eu;                                         /* 0x08881A lea.l $8896e(pc), a0 */
    r->a[2] = a6 - 6u;                                             /* 0x08881E lea.l -$6(a6), a2 */
    push_long(m, r, 0x00088826u);                                  /* 0x088822 jsr $87514(pc) */
    sKk_087514(m, r);

L_088826:
    push_long(m, r, 0x0008882Au);                                  /* 0x088826 jsr $888fa(pc) */
    if (Kk_0888FA(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x08882A move.w #$1, -(a7) */
    push_long(m, r, 0x00088832u);                                  /* 0x08882E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_088832:
    r->a[7] += 2u;                                                 /* 0x088832 addq.l #$2, a7 */
    if (rd8(m, r->a[5] + 0x760Cu) < 2u) {                          /* 0x088834..0x08883A cmpi.b #$2, $760c(a5) ; bcs.b $88826 */
        goto L_088826;
    }
    d2w = rd16(m, a6 - 0x20u);                                     /* 0x08883C move.w -$20(a6), d2 */
    d3w = rd16(m, a6 - 0x1Cu);                                     /* 0x088840 move.w -$1c(a6), d3 */
    d1w = rd16(m, a6 - 0x14u);                                     /* 0x088844 move.w -$14(a6), d1 */
    d2w = (uint16_t)(d2w - 4u);                                    /* 0x088848 subq.w #$4, d2 */
    d3w = (uint16_t)(d3w + 0x44u);                                 /* 0x08884A addi.w #$44, d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], 0x0004u);                          /* 0x08884E move.w #$4, d4 */
    r->d[5] = set_word(r->d[5], 0x030Cu);                          /* 0x088852 move.w #$30c, d5 */
    r->a[1] = 0x0008A6C4u;                                         /* 0x088856 lea.l $8a6c4(pc), a1 */
    push_long(m, r, 0x0008885Eu);                                  /* 0x08885A jsr $8a690(pc) */
    if (Kk_08A690(m, r) < 0) {
        return -1;
    }
    wr8(m, a6 - 0x16u, 0x00u);                                     /* 0x08885E sf.b -$16(a6) */
    r->d[7] = 9u;                                                  /* 0x088862 moveq #$9, d7 */
    r->pc = 0x00088868u;                                           /* 0x088864 bra.w $88868 */
    return 0;
}
