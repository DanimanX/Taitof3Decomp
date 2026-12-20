/* ROM 0x02795A: damped screen-shake task stepping D7 from 0x80000 down by 0x5555, alternating +D7 and D7>>2 into A5-0x7EDC across frames, then clearing A5-0x7ED4/A5-0x7EDC and exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_02795A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x02795Au: break;
    case 0x02796Cu: goto L_02796C;
    case 0x02797Eu: goto L_02797E;
    default: return -1;
    }

    r->d[7] = 0x00080000u;                             /* 0x02795A move.l #$80000, d7 */

L_027960:
    wr32(m, a5 - 0x7EDCu, r->d[7]);                    /* 0x027960 move.l d7, -$7edc(a5) */
    push_word(m, r, 0x0001u);                          /* 0x027964 move.w #$1, -(a7) */
    push_long(m, r, 0x0002796Cu);                      /* 0x027968 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02796C:
    r->a[7] += 2u;                                     /* 0x02796C addq.l #$2, a7 */
    r->d[0] = (uint32_t)((int32_t)r->d[7] >> 2);       /* 0x02796E..0x027970 move.l d7, d0 ; asr.l #$2, d0 */
    wr32(m, a5 - 0x7EDCu, r->d[0]);                    /* 0x027972 move.l d0, -$7edc(a5) */
    push_word(m, r, 0x0001u);                          /* 0x027976 move.w #$1, -(a7) */
    push_long(m, r, 0x0002797Eu);                      /* 0x02797A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02797E:
    r->a[7] += 2u;                                     /* 0x02797E addq.l #$2, a7 */
    r->d[7] = r->d[7] - 0x00005555u;                   /* 0x027980 subi.l #$5555, d7 */
    if ((int32_t)r->d[7] >= 0) {                       /* 0x027986 bpl.b $27960 */
        goto L_027960;
    }
    /* 0x027988 (no capture reaches it yet, not counted) */
    wr32(m, a5 - 0x7ED4u, 0u);                         /* 0x027988 clr.l -$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, 0u);                         /* 0x02798C clr.l -$7edc(a5) */
    push_long(m, r, 0x00027994u);                      /* 0x027990 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
