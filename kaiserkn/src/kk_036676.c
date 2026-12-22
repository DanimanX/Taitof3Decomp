/* ROM 0x036676: AI handlers 0x036676-0x0366C1 (bra 036490), ending in 0x0337C8, 0x03380C */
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

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_036676(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03669Au: goto L_03669A;
    case 0x03669Eu: goto L_03669E;
    case 0x0366CAu: goto L_0366CA;
    default: goto L_036676;
    }

L_036676:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x036676 move.l a0, $134(a2) */
    push_long(m, r, 0x03667Eu);                                        /* 0x03667A jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03667E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x036682 beq.w $3668e */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 2)); /* 0x036686 lsl.w #$2, d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x036688 swap d0 */
        wr16(m, r->a[2] + 0x132u, (uint16_t)r->d[0]);                  /* 0x03668A move.w d0, $132(a2) */
    }
L_03668E:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x03668E move.w #$1, $58(a2) */
    push_long(m, r, 0x03669Au);                                        /* 0x036694 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03669A:
    push_long(m, r, 0x03669Eu);                                        /* 0x03669A jsr $33896(pc) */
    return leave(r, 0x033896u);
L_03669E:
    if (rd16(m, r->a[2] + 0x138u) != 0u) return leave(r, 0x03380Cu);   /* 0x03669E tst.w $138(a2); 0x0366A2 bne.w $3380c */
    wr16(m, r->a[2] + 0x132u, (uint16_t)(rd16(m, r->a[2] + 0x132u) - 1u)); /* 0x0366A6 subq.w #$1, $132(a2) */
    if (rd16(m, r->a[2] + 0x132u) == 0u) return leave(r, 0x0337C8u);   /* 0x0366AA tst.w $132(a2); 0x0366AE beq.w $337c8 */
    r->a[0] = rd32(m, r->a[2] + 0x134u);                               /* 0x0366B2 movea.l $134(a2), a0 */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_03668E;      /* 0x0366B6 cmp.w $2(a0), d2; 0x0366BA bhi.w $3668e */
    r->a[0] = rd32(m, r->a[2] + 0x134u);                               /* 0x0366BE movea.l $134(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x0366C2 move.w (a0), d0 */
    push_long(m, r, 0x0366CAu);                                        /* 0x0366C4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0366CA:
    return leave(r, 0x0337C8u);                                        /* 0x0366CA bra.w $337c8 */
}
