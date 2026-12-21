/* ROM 0x05581C: stop task 0x5E and the remaining stage tasks, then start task 3. */
#include "kk_auto.h"

int Kk_05581C(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x005Eu);                      /* 0x05581C move.w #$5e,-(a7) */
    push_long(m, r, 0x055824u);                    /* 0x055820 jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x000A86u;                         /* 0x000B94 bra.w $a86 */
        return 0;
    }

    /* Each continuation drops the previous ID and can yield inside $B56. */
    r->pc = 0x055824u;                             /* 0x000B8C rts */
    if (Kk_055824(m, r) < 0) return -1;            /* 0x055824..0x05582A */
    if (r->pc == 0x000A86u) return 0;
    if (Kk_05582E(m, r) < 0) return -1;            /* 0x05582E..0x055834 */
    if (r->pc == 0x000A86u) return 0;
    if (Kk_055838(m, r) < 0) return -1;            /* 0x055838..0x05583E */
    if (r->pc == 0x000A86u) return 0;
    if (Kk_055842(m, r) < 0) return -1;            /* 0x055842..0x055848 */
    if (r->pc == 0x000A86u) return 0;
    if (Kk_05584C(m, r) < 0) return -1;            /* 0x05584C..0x055852 */
    if (r->pc == 0x000A86u) return 0;
    if (Kk_055856(m, r) < 0) return -1;            /* 0x055856..0x05586C */
    if (r->pc == 0x000A86u) return 0;
    r->pc = rd32(m, r->a[7]);                      /* 0x05586E rts */
    r->a[7] += 4u;
    return 0;
}
