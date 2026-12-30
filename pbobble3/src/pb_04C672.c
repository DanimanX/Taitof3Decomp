/* ROM 0x04C672: if bit 6 of flag byte A5+0x2E68 is set, call Pb_04C6DC with callback 0x12E152 and slot D0.w. */
#include "pb_auto.h"

int Pb_04C672(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    uint16_t d0, d1;
    uint8_t byte_val;

    r->a[7] = save_sp;                              /* 0x04C672 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    a0 = a5 + 0x2E68u;                              /* 0x04C676 lea.l $2e68(a5), a0 */
    push_word(m, r, 6u);                            /* 0x04C67A move.w #$6, -(a7) */
    d0 = rd16(m, r->a[7]);                          /* 0x04C67E move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1 = (uint16_t)(d0 >> 3);                       /* 0x04C680..0x04C682 move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x04C684 adda.w d1, a0 */
    d0 &= 7u;                                       /* 0x04C686 andi.w #$7, d0 */
    byte_val = rd8(m, a0);                          /* 0x04C68A btst.l d0, (a0) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C68C movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    if ((byte_val & (uint8_t)(1u << (d0 & 7u))) != 0u) { /* 0x04C690 beq.b $4c6a0 */
        /* 0x04C692..0x04C69E (no capture reaches it yet, not counted) */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x04C692 move.w d0, -(a7) */
        push_long(m, r, 0x0012E152u);               /* 0x04C694 move.l #$12e152, -(a7) */
        push_long(m, r, 0x0004C69Eu);               /* 0x04C69A jsr $4c6dc(pc) */
        if (Pb_04C6DC(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                              /* 0x04C69E addq.w #$6, a7 */
    }

    r->a[7] = sp + 4u;                              /* 0x04C6A0 rts */
    return 0;
}
