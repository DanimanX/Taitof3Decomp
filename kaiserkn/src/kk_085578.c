#include "kk_auto.h"

/* ROM 0x085578: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_085578(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00085578u: goto L085578;
    case 0x0008557Eu: goto L08557E;
    case 0x00085580u: goto L085580;
    case 0x00085590u: goto L085590;
    case 0x00085596u: goto L085596;
    case 0x000855B2u: goto L0855B2;
    default: return -1;
    }
L085578:
    /* 0x085578 tst.b $5796(a5) */ take = rd8(m, r->a[5] + 0x5796u) == 0u;
    /* 0x08557C beq.b $85580 */ if (take) goto L085580;
L08557E:
    /* 0x08557E rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L085580:
    /* 0x085580 addq.w #$1, $c(a2) */ wr16(m, r->a[2] + 0xCu, rd16(m, r->a[2] + 0xCu) + 0x1u);
    /* 0x085584 move.w $c(a2), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2] + 0xCu));
    /* 0x085588 move.w d0, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x08558A andi.w #$3c, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] & 0x3Cu); take = (uint16_t)r->d[1] != 0u;
    /* 0x08558E bne.b $855b2 */ if (take) goto L0855B2;
L085590:
    /* 0x085590 btst.b #$6, d0 */ take = (r->d[0] & (1u << (0x6u & 31u))) == 0u;
    /* 0x085594 beq.b $85598 */ if (take) goto L085598;
L085596:
    /* 0x085596 addq.w #$4, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x4u);
L085598:
    /* 0x085598 andi.w #$7, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x7u);
    /* 0x08559C lea.l $3e0(a16, d0.w * 8), a1 */ r->a[1] = 0x0008597Eu + (uint32_t)(int16_t)r->d[0] * 8u;
    /* 0x0855A2 movem.l (a1)+, d0/a0 */ r->d[0] = rd32(m, r->a[1]);
    r->a[0] = rd32(m, r->a[1] + 0x4u);
    r->a[1] += 8u;
    /* 0x0855A6 move.l #$10100040, d1 */ r->d[1] = 0x10100040u;
    /* 0x0855AC jsr $28aa.l */ push_long(m, r, 0x000855B2u); r->pc = 0x28AAu; return 0;
L0855B2:
    /* 0x0855B2 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
