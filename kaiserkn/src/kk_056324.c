/* ROM 0x056324: select the tint palette D0 of this region (table 0x05634E) and run the tint pass 0x05C570 */
#include "kk_auto.h"

int Kk_056324(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00056324u: goto L_056324;
    case 0x00056348u: goto L_056348;
    default: return -1;
    }

L_056324:
    push_long(m, r, r->d[0]);                                          /* 0x056324 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x056328 add.w d0, d0 */
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_056336;                /* 0x05632A..0x056332 cmpi.w #$1, $1ffffe.l ; beq.b $56336 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x056334 addq.w #$1, d0 */
L_056336:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x0005634Eu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x056336 move.b $5634e(pc, d0.w), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu)); /* 0x05633A andi.w #$ff, d1 */
    wr16(m, a5 + 0x6732u, (uint16_t)r->d[1]);                          /* 0x05633E move.w d1, $6732(a5) */
    push_long(m, r, 0x00056348u);                                      /* 0x056342 jsr $5c570.l */
    r->pc = 0x0005C570u;
    if (Kk_05C570(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_056348:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x056348 movem.l (a7)+, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05634C rts  */
    return 0;
}
