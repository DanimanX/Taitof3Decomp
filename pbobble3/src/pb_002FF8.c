/* ROM 0x002FF8: post-link entry of 0x002FF4; allocate a palette-fade slot from black (0x31FA) using caller frame args at A6+8..A6+16 and unlk a6. */
#include "pb_auto.h"

int Pb_002FF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t a6 = r->a[6];
    uint16_t d0w;

    r->a[7] = save_sp;                              /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6 + 8u);                     /* 0x002FFC movea.l $8(a6), a1 */
    d0w = rd16(m, a6 + 0x0Cu);                      /* 0x003000 move.w $c(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 0x0Eu)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6 + 0x10u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                          /* 0x00300C lea.l $31fa(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w << 6)); /* 0x003010 lsl.w #$6, d0 */

    push_long(m, r, 0x00003016u);                   /* 0x003012 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) {
        return -1;
    }

    r->d[0] = r->a[0];                              /* 0x003016 move.l a0, d0 */

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);

    r->a[6] = rd32(m, a6);                          /* 0x00301C unlk a6 */
    r->a[7] = a6 + 8u;                              /* 0x00301C-0x00301E unlk a6 ; rts */
    return 0;
}
