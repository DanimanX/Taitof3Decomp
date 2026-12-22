/* ROM 0x068CBE: task that starts sparks for ever: three tasks of type 0x2B at once (0x068D44, 0x068D64, 0x068D92), then every
 * 8 frames one more, picked at random from the 8 start addresses of the table at 0x068D24.
 * Every call ends the run: return address pushed, r->pc = callee; the task goes on at that return address. */
#include "kk_auto.h"

static int start_task(const f3mem_t *m, f3regs_t *r, uint32_t entry, uint32_t ret)
{
    push_long(m, r, entry);
    push_word(m, r, 0x002Bu);
    push_long(m, r, ret);
    r->pc = 0x000C56u;
    return 0;
}

int Kk_068CBE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x068CCCu: goto L_068CCC;
    case 0x068CDCu: goto L_068CDC;
    case 0x068CECu: goto L_068CEC;
    case 0x068CF6u: goto L_068CF6;
    case 0x068D00u: goto L_068D00;
    case 0x068D08u: goto L_068D08;
    case 0x068D1Cu: goto L_068D1C;
    default: break;
    }
    return start_task(m, r, 0x068D44u, 0x068CCCu);                     /* 0x068CBE..0x068CC8 move.l #$68d44, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w */
L_068CCC:
    r->a[7] += 6u;                                                     /* 0x068CCC addq.l #$6, a7 */
    return start_task(m, r, 0x068D64u, 0x068CDCu);                     /* 0x068CCE..0x068CD8 the same with $68d64 */
L_068CDC:
    r->a[7] += 6u;                                                     /* 0x068CDC addq.l #$6, a7 */
    return start_task(m, r, 0x068D92u, 0x068CECu);                     /* 0x068CDE..0x068CE8 the same with $68d92 */
L_068CEC:
    r->a[7] += 6u;                                                     /* 0x068CEC addq.l #$6, a7 */
    push_word(m, r, 1u);                                               /* 0x068CEE move.w #$1, -(a7) */
    push_long(m, r, 0x068CF6u);                                        /* 0x068CF2 jsr $a86.w (1 frame) */
    r->pc = 0x000A86u;
    return 0;
L_068CF6:
    r->a[7] += 2u;                                                     /* 0x068CF6 addq.l #$2, a7 */
L_068CF8:
    push_word(m, r, 8u);                                               /* 0x068CF8 move.w #$8, -(a7) */
    push_long(m, r, 0x068D00u);                                        /* 0x068CFC jsr $a86.w (8 frames) */
    r->pc = 0x000A86u;
    return 0;
L_068D00:
    r->a[7] += 2u;                                                     /* 0x068D00 addq.l #$2, a7 */
    push_long(m, r, 0x068D08u);                                        /* 0x068D02 jsr $1ff4.l (random long in D0) */
    r->pc = 0x001FF4u;
    return 0;
L_068D08:
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 7u) << 2));      /* 0x068D08..0x068D0C andi.w #$7, d0 ; lsl.w #$2, d0 */
    r->a[0] = rd32(m, 0x068D24u + (r->d[0] & 0xFFFFu));                /* 0x068D0E movea.l $68d24(pc, d0.w), a0 ; DATA 0x068D24-0x068D43: 8 start addresses */
    return start_task(m, r, r->a[0], 0x068D1Cu);                       /* 0x068D12..0x068D18 move.l a0, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w */
L_068D1C:
    r->a[7] += 6u;                                                     /* 0x068D1C addq.l #$6, a7 */
    goto L_068CF8;                                                     /* 0x068D1E bra.b $68cf8 */
}
