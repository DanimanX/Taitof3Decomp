/* ROM 0x005462, 0x005470: title sprite task: sprite 0x1382 or 0x1387 for 90 frames, fading in and, in the last 16, out; then end of the task. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_005462(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x005470u: goto L_005470;          /* the other sprite */
    case 0x0054B6u: goto L_0054B6;
    default: break;
    }
    r->d[0] = set_word(r->d[0], 0x1382u);                            /* 0x005462 move.w #$1382, d0 */
    r->d[6] = set_word(r->d[6], 0xFFFFu);                            /* 0x005466 move.w #$ffff, d6 */
    r->d[7] = set_word(r->d[7], 0x59u);                              /* 0x00546A move.w #$59, d7 */
    goto L_00547C;                                                   /* 0x00546E bra.b $547c */
L_005470:
    r->d[0] = set_word(r->d[0], 0x1387u);                            /* 0x005470 move.w #$1387, d0 */
    r->d[6] = set_word(r->d[6], 0xFFFFu);                            /* 0x005474 move.w #$ffff, d6 */
    r->d[7] = set_word(r->d[7], 0x59u);                              /* 0x005478 move.w #$59, d7 */
L_00547C:
    if ((int16_t)r->d[7] <= 0xF) goto L_00548C;                      /* 0x00547C cmpi.w #$f, d7 ; 0x005480 ble.b $548c */
    if ((uint16_t)r->d[6] == 0u) goto L_005496;                      /* 0x005482 tst.w d6 ; 0x005484 beq.b $5496 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 0x1111u));      /* 0x005486 subi.w #$1111, d6 */
    goto L_005496;                                                   /* 0x00548A bra.b $5496 */
L_00548C:
    if ((uint16_t)r->d[6] == 0xFFFFu) goto L_005496;                 /* 0x00548C cmpi.w #$ffff, d6 ; 0x005490 beq.b $5496 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 0x1111u));      /* 0x005492 addi.w #$1111, d6 */
L_005496:
    r->d[2] = set_word(r->d[2], 0xA0u);                              /* 0x005496 move.w #$a0, d2 */
    r->d[3] = set_word(r->d[3], 0x88u);                              /* 0x00549A move.w #$88, d3 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[6]);                  /* 0x00549E move.w d6, d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                     /* 0x0054A0 swap d4 */
    r->d[4] = set_word(r->d[4], 0x7Fu);                              /* 0x0054A2 move.w #$7f, d4 */
    r->d[5] = set_word(r->d[5], 0x348u);                             /* 0x0054A6 move.w #$348, d5 */
    CALL(Kk_003E3C, 0x003E3Cu, 0x0054AEu);                           /* 0x0054AA jsr $3e3c.w */
    push_word(m, r, 1u);                                             /* 0x0054AE move.w #$1, -(a7) */
    push_long(m, r, 0x0054B6u);                                      /* 0x0054B2 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_0054B6:
    r->a[7] += 2u;                                                   /* 0x0054B6 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x0054B8 dbra d7, $547c */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00547C;
    push_long(m, r, 0x0054C0u);                                      /* 0x0054BC jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
