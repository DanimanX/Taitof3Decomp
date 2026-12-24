/* ROM 0x03332C: AI task body: pick a script (2AE04), draw a random repeat count, start the first wait in 02A8A2 */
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

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_03332C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033360u: goto L_033360;
    case 0x033364u: goto L_033364;
    default: goto L_03332C;
    }

L_03332C:
    r->a[0] = 0x03331Cu;                                               /* 0x03332C lea.l $3331c(pc), a0 */
    push_long(m, r, 0x033336u);                                        /* 0x033330 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x033336 beq.b $3333c */
        r->a[0] = 0x033324u;                                           /* 0x033338 lea.l $33324(pc), a0 */
    }
    push_long(m, r, r->a[0]);                                          /* 0x03333C movem.l a0, -(a7) */
    push_long(m, r, 0x033344u);                                        /* 0x033340 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->a[0] = rd32(m, r->a[7]);                                        /* 0x033344 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x033348 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x03334C add.w d0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + (uint32_t)(int16_t)r->d[0])); /* 0x03334E move.w (a0, d0.w), d1 */
L_033352:
    push_long(m, r, r->d[1]);                                          /* 0x033352 movem.l d1, -(a7) */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x033356 clr.w $58(a2) */
    push_long(m, r, 0x033360u);                                        /* 0x03335A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_033360:
    push_long(m, r, 0x033364u);                                        /* 0x033360 jsr $3107a(pc) */
    return leave(r, 0x03107Au);
L_033364:
    r->d[1] = rd32(m, r->a[7]);                                        /* 0x033364 movem.l (a7)+, d1 */
    r->a[7] += 4u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x033368 subq.w #$1, d1 */
    if ((int16_t)r->d[1] >= 0) goto L_033352;                          /* 0x03336A tst.w d1; 0x03336C bpl.w $33352 */
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x033370 move.w #$ffff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x033374 rts */
}
