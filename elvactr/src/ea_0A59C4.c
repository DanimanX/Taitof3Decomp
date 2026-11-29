/* ROM 0x0A59C4: decrement d3/d5 counters, reload from (a2)/(a3) on zero, store d2/d4 to A5 offsets */
#include "ea_auto.h"

int Ea_0A59C4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3 = r->d[3] & 0xFFFF;
    uint16_t d5 = r->d[5] & 0xFFFF;
    uint16_t d2 = r->d[2] & 0xFFFF;
    uint16_t d4 = r->d[4] & 0xFFFF;
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];

    d3--;                                          /* 0x0A59C4 subq.w #$1, d3 */
    if (d3 == 0) {                                 /* 0x0A59C6 bne.b $a59cc */
        d3 = rd16(m, a2); a2 += 2;                 /* 0x0A59C8 move.w (a2)+, d3 */
        d2 = rd16(m, a2); a2 += 2;                 /* 0x0A59CA move.w (a2)+, d2 */
    }

    d5--;                                          /* 0x0A59CC subq.w #$1, d5 */
    if (d5 == 0) {                                 /* 0x0A59CE bne.b $a59d4 */
        d5 = rd16(m, a3); a3 += 2;                 /* 0x0A59D0 move.w (a3)+, d5 */
        d4 = rd16(m, a3); a3 += 2;                 /* 0x0A59D2 move.w (a3)+, d4 */
    }

    wr16(m, a5 - 0x7F48u, d2);                    /* 0x0A59D4 move.w d2, -$7f48(a5) */
    wr16(m, a5 - 0x7F44u, d4);                    /* 0x0A59D8 move.w d4, -$7f44(a5) */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)d2; /* 0x0A59D4 restore d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)d3; /* 0x0A59C4 restore d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint32_t)d4; /* 0x0A59D2 restore d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)d5; /* 0x0A59CC restore d5 */
    r->a[2] = a2;                                  /* 0x0A59C8 restore a2 */
    r->a[3] = a3;                                  /* 0x0A59D0 restore a3 */
    r->a[7] = r->a[7] + 4;                         /* 0x0A59DC rts */
    return 0;
}
