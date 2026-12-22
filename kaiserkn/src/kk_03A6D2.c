/* ROM 0x03A6D2: AI handlers 0x03A6D2-0x03A727 (bgt 03A6F4), ending in 0x03A03E */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_03A6D2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A71Au: goto L_03A71A;
    default: goto L_03A6D2;
    }

L_03A6D2:
    r->a[7] = rd32(m, r->a[2] + 0x120u);                               /* 0x03A6D2 movea.l $120(a2), a7 */
    push_long(m, r, 0x03A6DCu);                                        /* 0x03A6D6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    if ((int16_t)r->d[2] < 0) return leave(r, 0x03A03Eu);              /* 0x03A6DC tst.w d2; 0x03A6DE bmi.w $3a03e */
    if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x03A03Eu);         /* 0x03A6E2 cmpi.w #$60, d2; 0x03A6E6 bhi.w $3a03e */
    push_long(m, r, 0x03A6F0u);                                        /* 0x03A6EA jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) {                                    /* 0x03A6F0 cmpi.w #$a0, d0; 0x03A6F4 bgt.b $3a6fc */
        if ((int16_t)r->d[0] >= 0) return leave(r, 0x03A03Eu);         /* 0x03A6F6 tst.w d0; 0x03A6F8 bpl.w $3a03e */
    }
    if ((r->d[6] & 0x4000000u) != 0u) return leave(r, 0x03A03Eu);      /* 0x03A6FC btst.b #$1a, d6; 0x03A700 bne.w $3a03e */
    if ((uint16_t)r->d[2] > 0x48u) return leave(r, 0x03A03Eu);         /* 0x03A704 cmpi.w #$48, d2; 0x03A708 bhi.w $3a03e */
    push_long(m, r, 0x03A712u);                                        /* 0x03A70C jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03A71E;                        /* 0x03A712 beq.w $3a71e */
    push_long(m, r, 0x03A71Au);                                        /* 0x03A716 jsr $3a668(pc) */
    return leave(r, 0x03A668u);
L_03A71A:
    return leave(r, 0x03A03Eu);                                        /* 0x03A71A bra.w $3a03e */
L_03A71E:
    wr16(m, r->a[2] + 0x11Eu, 0xAu);                                   /* 0x03A71E move.w #$a, $11e(a2) */
    return leave(r, 0x03A03Eu);                                        /* 0x03A724 bra.w $3a03e */
}
