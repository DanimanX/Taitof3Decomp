#include "kk_auto.h"

/* ROM 0x0853FA: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0853FA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x000853FAu: goto L0853FA;
    case 0x0008540Eu: goto L08540E;
    case 0x00085418u: goto L085418;
    default: return -1;
    }
L0853FA:
    /* 0x0853FA movem.w (a4)+, d0/d2-d3/d5 */ r->d[0] = (uint32_t)(int16_t)rd16(m, r->a[4]);
    r->d[2] = (uint32_t)(int16_t)rd16(m, r->a[4] + 0x2u);
    r->d[3] = (uint32_t)(int16_t)rd16(m, r->a[4] + 0x4u);
    r->d[5] = (uint32_t)(int16_t)rd16(m, r->a[4] + 0x6u);
    r->a[4] += 8u;
    /* 0x0853FE add.w (a3)+, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[3])); r->a[3] += 2u;
    /* 0x085400 sub.w -$7ec4(a5), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7EC4u));
    /* 0x085404 sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x085408 jsr $3e3c.l */ push_long(m, r, 0x0008540Eu); r->pc = 0x3E3Cu; return 0;
L08540E:
    /* 0x08540E dbra d7, $853fa */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L0853FA;
    /* 0x085412 jsr $85578.l */ push_long(m, r, 0x00085418u); r->pc = 0x00085578u; return 0;
L085418:
    /* 0x085418 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
