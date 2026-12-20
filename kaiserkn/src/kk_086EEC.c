/* ROM 0x086EEC: queue three palette uploads via 0x087492 and yield one frame via 0x000A86 (later task segments not yet captured). */
#include "kk_auto.h"

int Kk_086EEC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x00086EECu) {
        /* 0x086F1E..0x087118 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = 0x0E00001Fu;                                         /* 0x086EEC move.l #$e00001f, d0 */
    r->a[0] = 0x00086A0Eu;                                         /* 0x086EF2 lea.l $86a0e(pc), a0 */
    push_long(m, r, 0x00086EFAu);                                  /* 0x086EF6 jsr $87492(pc) */
    if (Kk_087492(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) {
        return 0;
    }

    r->d[0] = 0x0E40001Fu;                                         /* 0x086EFA move.l #$e40001f, d0 */
    r->a[0] = 0x00086A0Eu;                                         /* 0x086F00 lea.l $86a0e(pc), a0 */
    push_long(m, r, 0x00086F08u);                                  /* 0x086F04 jsr $87492(pc) */
    if (Kk_087492(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) {
        return 0;
    }

    r->d[0] = 0x0E20001Fu;                                         /* 0x086F08 move.l #$e20001f, d0 */
    r->a[0] = 0x00086A0Eu;                                         /* 0x086F0E lea.l $86a0e(pc), a0 */
    push_long(m, r, 0x00086F16u);                                  /* 0x086F12 jsr $87492(pc) */
    if (Kk_087492(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) {
        return 0;
    }

    push_word(m, r, 0x0001u);                                      /* 0x086F16 move.w #$1, -(a7) */
    push_long(m, r, 0x00086F1Eu);                                  /* 0x086F1A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
