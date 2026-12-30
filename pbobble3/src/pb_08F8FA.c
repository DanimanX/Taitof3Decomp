/* ROM 0x08F8FA: iterate null-terminated string pointer list at A0, calling Pb_08A8A8 and stepping Y (D1) by 0x10. */
#include "pb_auto.h"

int Pb_08F8FA(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint32_t a0 = r->a[0];
        uint32_t d2 = rd32(m, a0);                      /* 0x08F8FA move.l (a0)+, d2 */
        r->a[0] = a0 + 4u;
        r->d[2] = d2;
        if (d2 == 0u) {                                 /* 0x08F8FC beq.b $8f918 */
            r->a[7] += 4u;                              /* 0x08F918 rts */
            return 0;
        }
        push_long(m, r, r->a[0]);                       /* 0x08F8FE movem.l a0, -(a7) */
        r->a[0] = d2;                                   /* 0x08F902 movea.l d2, a0 */
        r->d[2] = set_word(d2, 0x0126u);                /* 0x08F904 move.w #$126, d2 */
        push_long(m, r, 0x0008F90Eu);                   /* 0x08F908 jsr $8a8a8.l */
        if (Pb_08A8A8(m, r) != 0) {
            return -1;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x0010u)); /* 0x08F90E addi.w #$10, d1 */
        r->a[0] = rd32(m, r->a[7]);                     /* 0x08F912 movem.l (a7)+, a0 */
        r->a[7] += 4u;
    }
}
