/* ROM 0x0AF160: standing/falling state step of an AI object (A4). It asks
 * 0x0AEF0C whether the probe box under the object is still clear; if not it
 * re-arms the fall (velocity +0x64 = 0x1C000, handler +0x1C = 0x0AF6E0,
 * sprite ptr +0x20 = A4+0x34, flags +0x44 = 0). If the box is clear it asks
 * 0x00471A for the player/camera position and, when the horizontal distance
 * to the object's X is <= 0x30, switches to the "landing" handler 0x0AF6AA
 * with velocity +0x68 = -0x1E000. Both paths end in the tail jump
 * `jmp $3FDE.w` (jmp ([$14,A4])), which is where the capture stops.
 *
 *   0AF160  bsr.w 0x0AEF0C ; tst.w d0 ; beq 0x0AF188
 *   0AF168  long 0x1C000 -> +0x64 ; long 0x0AF6E0 -> +0x1C
 *   0AF178  A0 = A4+0x34 ; +0x20 = A0 ; word 0 -> +0x44 ; jmp 0x3FDE
 *   0AF188  jsr 0x00471A ; d0.w -= w[+0x46] ; if negative neg.w d0
 *   0AF194  if d0.w > 0x30 -> jmp 0x3FDE
 *   0AF19A  long 0x1C000 -> +0x64 ; long -0x1E000 -> +0x68
 *   0AF1AA  long 0x0AF6AA -> +0x1C ; A0 = A4+0x34 ; +0x20 = A0
 *   0AF1BA  word 0 -> +0x44 ; jmp 0x3FDE */
#include "ea_auto.h"

int Ea_0AF160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    push_long(m, r, 0x000AF164u);                      /* 0x0AF160 bsr.w $aef0c */
    Ea_0AEF0C(m, r);
    if ((uint16_t)r->d[0] != 0u) {                     /* 0x0AF164 tst.w d0 ; beq */
        wr32(m, a4 + 0x64u, 0x0001C000u);              /* 0x0AF168 */
        wr32(m, a4 + 0x1Cu, 0x000AF6E0u);              /* 0x0AF170 */
        r->a[0] = a4 + 0x34u;                          /* 0x0AF178 lea $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0AF17C */
        wr16(m, a4 + 0x44u, 0u);                       /* 0x0AF180 */
        return 0;                                      /* 0x0AF184 jmp $3fde.w */
    }

    push_long(m, r, 0x000AF18Cu);                      /* 0x0AF188 jsr $471a.w */
    Ea_00471A(m, r);
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x46u))); /* 0x0AF18C */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 < 0) {                   /* 0x0AF190 bge */
        d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0AF192 neg.w d0 */
        r->d[0] = d0;
    }
    if ((int16_t)(uint16_t)d0 > 0x0030)                /* 0x0AF194 cmpi.w #$30 ; bgt */
        return 0;                                      /* 0x0AF1BE jmp $3fde.w */

    wr32(m, a4 + 0x64u, 0x0001C000u);                  /* 0x0AF19A */
    wr32(m, a4 + 0x68u, 0xFFFE2000u);                  /* 0x0AF1A2 */
    wr32(m, a4 + 0x1Cu, 0x000AF6AAu);                  /* 0x0AF1AA */
    r->a[0] = a4 + 0x34u;                              /* 0x0AF1B2 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x0AF1B6 */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x0AF1BA */
    return 0;                                          /* 0x0AF1BE jmp $3fde.w */
}
