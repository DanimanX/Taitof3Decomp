#include "kk_auto.h"

/* ROM 0x0896A8: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0896A4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x000896A8u: goto L0896A8;
    case 0x000896B0u: goto L0896B0;
    case 0x000896B8u: goto L0896B8;
    case 0x000896C6u: goto L0896C6;
    case 0x000896D4u: goto L0896D4;
    case 0x000896E4u: goto L0896E4;
    case 0x000896F4u: goto L0896F4;
    case 0x00089704u: goto L089704;
    case 0x0008970Eu: goto L08970E;
    default: return -1;
    }
L0896A8:
    /* 0x0896A8 lea.l $89650(pc), a0 */ r->a[0] = 0x00089650u;
    /* 0x0896AC jsr $87492(pc) */ push_long(m, r, 0x000896B0u); r->pc = 0x00087492u; return 0;
L0896B0:
    /* 0x0896B0 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0896B4 jsr $a86.w */ push_long(m, r, 0x000896B8u); r->pc = 0xA86u; return 0;
L0896B8:
    /* 0x0896B8 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0896BA move.w #$6, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x6u);
    /* 0x0896BE move.w d0, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x0896C0 jsr $43434.l */ push_long(m, r, 0x000896C6u); r->pc = 0x00043434u; return 0;
L0896C6:
    /* 0x0896C6 move.l #$89712, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089712u);
    /* 0x0896CC move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x0896D0 jsr $c56.w */ push_long(m, r, 0x000896D4u); r->pc = 0xC56u; return 0;
L0896D4:
    /* 0x0896D4 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x0896D6 move.l #$89884, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00089884u);
    /* 0x0896DC move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x0896E0 jsr $c56.w */ push_long(m, r, 0x000896E4u); r->pc = 0xC56u; return 0;
L0896E4:
    /* 0x0896E4 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x0896E6 move.l #$8993a, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008993Au);
    /* 0x0896EC move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x0896F0 jsr $c56.w */ push_long(m, r, 0x000896F4u); r->pc = 0xC56u; return 0;
L0896F4:
    /* 0x0896F4 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x0896F6 move.l #$8a632, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A632u);
    /* 0x0896FC move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x089700 jsr $cdc.w */ push_long(m, r, 0x00089704u); r->pc = 0xCDCu; return 0;
L089704:
    /* 0x089704 addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
L089706:
    /* 0x089706 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08970A jsr $a86.w */ push_long(m, r, 0x0008970Eu); r->pc = 0xA86u; return 0;
L08970E:
    /* 0x08970E addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x089710 bra.b $89706 */ goto L089706;
}
