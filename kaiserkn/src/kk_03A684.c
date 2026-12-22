/* ROM 0x03A684: AI handlers 0x03A684-0x03A6D1 (reached by call 0x03A684), ending in 0x02AB1E */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03A684(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A694u: goto L_03A694;   /* other entry of this span */
    case 0x03A6AAu: goto L_03A6AA;   /* other entry of this span */
    case 0x03A6CEu: goto L_03A6CE;
    default: goto L_03A684;
    }

L_03A684:
    push_long(m, r, 0x03A688u);                                        /* 0x03A684 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03A688 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));             /* 0x03A68C addq.w #$1, d0 */
    return leave(r, 0x02AB1Eu);                                        /* 0x03A68E jmp $2ab1e.l */
L_03A694:
    push_long(m, r, 0x03A69Au);                                        /* 0x03A694 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03A69Eu);                                        /* 0x03A69A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03A69E andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));             /* 0x03A6A2 addq.w #$1, d0 */
    return leave(r, 0x02AB1Eu);                                        /* 0x03A6A4 jmp $2ab1e.l */
L_03A6AA:
    if ((r->d[6] & 0x20000000u) == 0u) goto L_03A6D0;                  /* 0x03A6AA btst.b #$1d, d6; 0x03A6AE beq.w $3a6d0 */
    r->d[0] = 0u;                                                      /* 0x03A6B2 moveq #$0, d0 */
    if (rd16(m, r->a[3] + 0x62u) < 8u) {                               /* 0x03A6B4 cmpi.w #$8, $62(a3); 0x03A6BA bcc.b $3a6be */
        r->d[0] = 3u;                                                  /* 0x03A6BC moveq #$3, d0 */
    }
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x03A6BE move.w d0, $58(a2) */
    push_long(m, r, 0x03A6C8u);                                        /* 0x03A6C2 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03A6CEu);                                        /* 0x03A6C8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03A6CE:
    goto L_03A6AA;                                                     /* 0x03A6CE bra.b $3a6aa */
L_03A6D0:
    return rts(m, r);                                                  /* 0x03A6D0 rts */
}
