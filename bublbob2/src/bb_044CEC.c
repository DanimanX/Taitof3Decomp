/* ROM 0x044CEC: (mid-function chunk of the per-frame loop 0x044B06) while
 * (D0 & 0xFFFF) < 0x3333 it queues a 2-word effect record (kernel command
 * 0x22) through the effect dispatcher 0x042694; either way it then clears the
 * long at A5+0x462+D6.w*4, adds the A5+0x158 bias into it, bumps the long at
 * A5+0x472+D6.w*4, advances D6 and steps the D7 dbra (loop-back to 0x044B10). */
#include "bb_auto.h"

/* ROM 0x042694: kernel effect dispatcher (jsr $42694 in the ROM).
 * Descriptor = 0x0426DE + cmd*8, A1 = descriptor[0], A0 = descriptor+4; the
 * selectors are: cmd.w, D2.l, D1.l, A1.l, A6.l at entry SP+4/+6/+10/+14/+18,
 * then count.w at +18 and count words from +20 upward, which it rewrites as
 * the handler's trailing word arguments. It restores D0-D4/A0-A2/A6 and
 * returns with A7 = entry SP + 4, exactly like the verified translation. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    int status;

    push_movem(m, r, 0x471Fu);                /* 0x042694 movem.l d0-d4/a0-a2/a6 */
    r->a[6] = rd32(m, sp + 6u);               /* 0x042698 movea.l $2a(a7),a6 */
    uint16_t command = rd16(m, sp + 4u);      /* 0x04269C move.w $28(a7),d0 */
    r->d[0] = set_word(r->d[0], command);
    uint32_t descriptor = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor);            /* 0x0426A4 movea.l (a0)+,a1 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);              /* 0x0426A6 move.l $32(a7),d1 */
    r->d[2] = rd32(m, sp + 10u);              /* 0x0426AA move.l $2e(a7),d2 */
    uint32_t extra = sp + 20u;                /* 0x0426AE lea $36(a7),a2 */
    uint16_t count = rd16(m, sp + 18u);       /* 0x0426B6 move.w (a2)+,d3 */
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)    /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);     /* 0x0426B6 subq.w #1,d3 */
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count)); /* 0x0426B2/0x0426C2 */
    push_long(m, r, r->a[6]);                 /* 0x0426C8 pea.l (a6) */
    push_long(m, r, r->a[1]);                 /* 0x0426CA pea.l (a1) */
    push_long(m, r, r->d[1]);                 /* 0x0426CC move.l d1,-(a7) */
    push_long(m, r, r->d[2]);                 /* 0x0426CE move.l d2,-(a7) */
    push_word(m, r, command);                 /* 0x0426D0 move.w d0,-(a7) */
    push_long(m, r, 0x0426D6u);               /* 0x0426D2 jsr ([a0]) */
    switch (rd32(m, r->a[0])) {
    case 0x043BFEu: status = Bb_043BFE(m, r); break;
    case 0x042B4Eu: status = Bb_042B4E(m, r); break;
    default: return -1;
    }
    if (status < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)          /* 0x0426D8 movem.l (a7)+ */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                        /* 0x0426DC rts */
    return 0;
}

int Bb_044CEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t d6 = (int32_t)(int16_t)r->d[6];
    uint32_t idx = (uint32_t)d6 * 4u;

    r->d[0] &= 0x0000FFFFu;                   /* 0x044CEC andi.l #$FFFF,d0 */
    if ((int32_t)r->d[0] < 0x3333) {          /* 0x044CF2 cmpi.l / 0x044CF8 bpl */
        push_word(m, r, rd16(m, 0x044D54u + (uint32_t)d6 * 2u)); /* 0x044CFA */
        push_word(m, r, (uint16_t)r->d[6]);   /* 0x044D00 move.w d6,-(a7) */
        push_word(m, r, 2u);                  /* 0x044D02 move.w #2,-(a7) */
        push_long(m, r, rd32(m, 0x044D5Cu + (uint32_t)d6 * 8u)); /* 0x044D06 */
        push_long(m, r, rd32(m, 0x044D60u + (uint32_t)d6 * 8u)); /* 0x044D0C */
        push_long(m, r, 0u);                  /* 0x044D12 pea.l $0.w */
        push_word(m, r, 0x0022u);             /* 0x044D16 move.w #$22,-(a7) */
        push_long(m, r, 0x044D1Eu);           /* 0x044D1A jsr $42694(pc) */
        if (dispatch_effect(m, r) < 0)
            return -1;
        r->a[7] += 20u;                       /* 0x044D1E adda.w #$14,a7 */
    }
    wr32(m, a5 + 0x462u + idx, 0u);           /* 0x044D22 move.l #$0 */
    r->d[0] = rd32(m, a5 + 0x158u);           /* 0x044D2C move.l $158(a5),d0 */
    wr32(m, a5 + 0x462u + idx,
         rd32(m, a5 + 0x462u + idx) + r->d[0]); /* 0x044D30 add.l d0 */
    wr32(m, a5 + 0x472u + idx,
         rd32(m, a5 + 0x472u + idx) + 1u);    /* 0x044D36 addq.l #1 */
    r->d[6] += 1u;                            /* 0x044D3C addq.l #1,d6 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u)); /* 0x044D3E dbra d7 */
    if ((uint16_t)r->d[7] != 0xFFFFu)
        return -1; /* 0x044B10 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                            /* 0x044D42 rts */
    return 0;
}
