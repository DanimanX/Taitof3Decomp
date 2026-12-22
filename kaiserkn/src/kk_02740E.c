/* ROM 0x02740E: task body; fade palette entries in a loop via 0x027476 and 0x029FEE, yielding twice per step via jsr $A86. */
#include "kk_auto.h"

int Kk_02740E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    switch (r->pc) {
    case 0x0002740Eu:
        goto L_02740E;
    case 0x00027446u:
        goto L_027446;
    case 0x00027462u:
        goto L_027462;
    default:
        return -1;
    }

L_02740E:
    /* 0x02740E  link.w a6, #$ff00 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 0x100u;
    /* 0x027412  move.w #$e8, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x00E8u;

L_027416:
    /* 0x027416  jsr $27476(pc) */
    push_long(m, r, 0x0002741Au);
    Kk_027476(m, r);
    /* 0x02741A  move.w #$4880, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4880u;
    /* 0x02741E  lea.l $29082(pc), a0 */
    r->a[0] = 0x00029082u;
    /* 0x027422  moveq #$1f, d1 */
    r->d[1] = 0x1Fu;
    /* 0x027424  lea.l -$100(a6), a1 */
    r->a[1] = r->a[6] - 0x100u;
    /* 0x027428  jsr $29fee(pc) */
    push_long(m, r, 0x0002742Cu);
    Kk_029FEE(m, r);
    /* 0x02742C  move.w #$3a80, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x3A80u;
    /* 0x027430  lea.l $28d82(pc), a0 */
    r->a[0] = 0x00028D82u;
    /* 0x027434  moveq #$1f, d1 */
    r->d[1] = 0x1Fu;
    /* 0x027436  lea.l -$80(a6), a1 */
    r->a[1] = r->a[6] - 0x80u;
    /* 0x02743A  jsr $29fee(pc) */
    push_long(m, r, 0x0002743Eu);
    Kk_029FEE(m, r);
    /* 0x02743E  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x027442  jsr $a86.w */
    push_long(m, r, 0x00027446u);
    r->pc = 0x000A86u;
    return 0;

L_027446:
    /* 0x027446  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x027448  move.w #$3a00, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x3A00u;
    /* 0x02744C  lea.l $28d02(pc), a0 */
    r->a[0] = 0x00028D02u;
    /* 0x027450  moveq #$1f, d1 */
    r->d[1] = 0x1Fu;
    /* 0x027452  lea.l -$80(a6), a1 */
    r->a[1] = r->a[6] - 0x80u;
    /* 0x027456  jsr $29fee(pc) */
    push_long(m, r, 0x0002745Au);
    Kk_029FEE(m, r);
    /* 0x02745A  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x02745E  jsr $a86.w */
    push_long(m, r, 0x00027462u);
    r->pc = 0x000A86u;
    return 0;

L_027462:
    /* 0x027462  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x027464  tst.w d7 ; 0x027466  beq.b $27472 */
    d7w = (uint16_t)(r->d[7] & 0xFFFFu);
    if (d7w == 0u) {
        push_long(m, r, 0x00027476u);                    /* 0x027472 jsr $cfe.w (task ends) */
        r->pc = 0x00000CFEu;
        return 0;
    }
    /* 0x027468  subi.w #$18, d7 */
    d7w = (uint16_t)(d7w - 0x0018u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x02746C  bpl.b $27416 */
    if ((d7w & 0x8000u) == 0u)
        goto L_027416;
    /* 0x02746E  moveq #$0, d7 */
    r->d[7] = 0u;
    /* 0x027470  bra.b $27416 */
    goto L_027416;
}
