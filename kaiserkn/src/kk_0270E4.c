/* ROM 0x0270E4: task body (task id 3, started by 0x026818 at 0x0270D2 via
 * jsr $C56): fade step: for D1 = 8..15 put D1 in the low nibble of
 * A5+0x40DC and wait 4 frames (jsr $A86), then end the task (jsr $CFE). */
#include "kk_auto.h"

int Kk_0270E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0, d1;

    switch (r->pc) {
    case 0x0270E4u: goto L_0270E4;
    case 0x0270FCu: goto L_0270FC;
    default: return -1;
    }

L_0270E4:
    r->d[1] = 8u;                                                 /* 0x0270E4 moveq #$8,d1 */
L_0270E6:
    d0 = rd16(m, a5 + 0x40DCu);                                   /* 0x0270E6 move.w $40dc(a5),d0 */
    d0 &= 0xFFF0u;                                                /* 0x0270EA andi.w #$fff0,d0 */
    d0 |= (uint16_t)r->d[1];                                      /* 0x0270EE or.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a5 + 0x40DCu, d0);                                    /* 0x0270F0 move.w d0,$40dc(a5) */
    push_word(m, r, 4u);                                          /* 0x0270F4 move.w #$4,-(a7) */
    push_long(m, r, 0x0270FCu);                                   /* 0x0270F8 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0270FC:
    r->a[7] += 2u;                                                /* 0x0270FC addq.l #2,a7 */
    d1 = (uint16_t)(r->d[1] + 1u);                                /* 0x0270FE addq.w #1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 < 0x10u) goto L_0270E6;                                /* 0x027100..0x027104 cmpi.w #$10,d1 ; bcs.b $270e6 */
    push_long(m, r, 0x02710Au);                                   /* 0x027106 jsr $cfe.w (end task) */
    r->pc = 0x000CFEu;
    return 0;
}
