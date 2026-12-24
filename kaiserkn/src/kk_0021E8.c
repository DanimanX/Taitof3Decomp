/* ROM 0x0021E8: Line-F exception handler; masks interrupts, prints "1111 EMULATE" at 0x61CA4E via 0x0022B2, and branches to 0x002230. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated string after caller's return address backwards as (D6[15:8]<<8)|ch words into -(A0), then word-align the return address. */
static int sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                   /* 0x0022B2 movea.l (a7),a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];
    uint32_t tmp;

    for (;;) {
        uint8_t ch = rd8(m, a1);                      /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                               /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                     /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    tmp = d6;                                         /* 0x0022BC exg.l d6,a1 */
    d6 = a1;
    a1 = tmp;
    d6 = (d6 + 1u) & ~1u;                             /* 0x0022BE addq.l #$1,d6 ; 0x0022C0 bclr.b #$0,d6 */
    wr32(m, r->a[7], d6);                             /* 0x0022C4 move.l d6,(a7) */
    tmp = d6;                                         /* 0x0022C6 exg.l d6,a1 */
    d6 = a1;
    a1 = tmp;

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[6] = d6;
    r->a[7] += 4u;                                    /* 0x0022C8 rts */
    return 0;
}

int Kk_0021E8(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0022B2u) { if (sKk_0022B2(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    r->sr |= 0x0700u;                                 /* 0x0021E8 ori.w #$700,sr */
    r->d[6] = set_word(r->d[6], 0x8500u);             /* 0x0021EC move.w #$8500,d6 */
    r->a[0] = 0x0061CA4Eu;                            /* 0x0021F0 lea.l $61ca4e.l,a0 */
    push_long(m, r, 0x000021FAu);                     /* 0x0021F6 jsr $22b2.w ("1111 EMULATE\0" at 0x0021FA) */
    sKk_0022B2(m, r);
    r->pc = 0x00002230u;                              /* 0x002208 bra.w $2230 (exit PC in capture) */
    return 0;
}
