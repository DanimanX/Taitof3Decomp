/* ROM 0x0A3F78: sound-request dispatch for the object state word at A5-0x842:
 * reads the word at A0+0x4E, maps it through the word table at ROM 0x0A3FA0
 * (index * 2) and jumps to 0x0A3FA0 plus the word it found. Every reachable
 * table entry lands on a small handler that pushes a sound id and calls the
 * 0x002F3A queue routine (0x10 -> id 0x46, 0x20 -> id 0x89, 0x30 -> id 0x9A);
 * the handler's rts returns straight to this routine's caller, so the caller's
 * return address is never consumed here.
 *
 *   0A3F78  a0 = A5-0x842 ; d4.w = word 0x4e(a0)
 *   0A3F80  d4.w = word 0x0A3FA0(PC,d4.w*2)
 *   0A3F84  nop ; nop
 *   0A3F88  jmp 0x0A3FA0(PC,d4.w)      (scale 1: the table word is a byte
 *                                       offset from 0x0A3FA0)
 *   0A3FB0  push.w #0x46 ; jsr 0x2F3A ; lea 2(a7),a7 ; rts
 *   0A3FC0  push.w #0x89 ; jsr 0x2F3A ; lea 2(a7),a7 ; rts
 *   0A3FD0  push.w #0x9A ; jsr 0x2F3A ; lea 2(a7),a7 ; rts
 *
 * Table (words at ROM 0x0A3FA0): 0x30 0x20 0x10 0x30 | 0x58 0x48 0x38 0x58.
 * The second half belongs to the sibling dispatcher 0x0A3F8C (its table base
 * is 0x0A3FA8), so indices 4..7 here would land mid-instruction and are not
 * decoded: that path returns "undecompiled".
 *
 * Only A0, D4.w and the 0x002F3A side effects (DPRAM ring + its Work RAM
 * shadow) change; D0-D2/A0-A2 are restored by 0x002F3A's movem.l. */
#include "ea_auto.h"

int Ea_0A3F78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x842u;                     /* 0x0A3F78 lea.l -$842(a5),a0 */
    uint16_t idx, word, id;
    uint32_t tgt, ret;
    int rc;

    r->a[0] = a0;
    idx = rd16(m, a0 + 0x4Eu);                     /* 0x0A3F7C move.w $4e(a0),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | idx;

    /* 0x0A3F80: table of words at ROM 0x0A3FA0, brief extension word 0x421E
     * (D4.w, scale 2, disp 0x1E from PC 0x0A3F82). */
    word = rd16(m, 0x000A3FA0u + (uint32_t)((int32_t)(int16_t)idx * 2));
    r->d[4] = (r->d[4] & 0xFFFF0000u) | word;
    /* 0x0A3F84 nop ; 0x0A3F86 nop */

    /* 0x0A3F88 jmp 0x0A3FA0(PC,d4.w): brief extension word 0x4016 (D4.w,
     * scale 1, disp 0x16 from PC 0x0A3F8A), i.e. target = 0x0A3FA0 + word. */
    tgt = 0x000A3FA0u + (uint32_t)word;
    switch (tgt) {
    case 0x000A3FB0u:                              /* 0x0A3FB0 move.w #$46,-(a7) */
        id = 0x0046u;
        ret = 0x0A3FB8u;                           /* 0x0A3FB4 jsr $2f3a */
        break;
    case 0x000A3FC0u:                              /* 0x0A3FC0 move.w #$89,-(a7) */
        id = 0x0089u;
        ret = 0x0A3FC8u;                           /* 0x0A3FC4 jsr $2f3a */
        break;
    case 0x000A3FD0u:                              /* 0x0A3FD0 move.w #$9a,-(a7) */
        id = 0x009Au;
        ret = 0x0A3FD8u;                           /* 0x0A3FD4 jsr $2f3a */
        break;
    default:
        return -1;                                 /* not a decoded handler */
    }

    push_word(m, r, id);                           /* the handler's push */
    push_long(m, r, ret);
    rc = Ea_002F3A(m, r);                          /* queues the DPRAM command */
    if (rc < 0)
        return -1;
    r->a[7] += 2u;                                 /* lea.l 2(a7),a7 */
    r->a[7] = sp + 4u;                             /* the handler's rts */
    return 0;
}
