/* ROM 0x0B5398: queue two bytes into the A5 ring buffer and wait for 0x0B545E to return zero. */
#include "gl_auto.h"

/* ROM 0x0B54F2: ring-buffer push helper.
 *
 *   0B54F2  lea.l  -$7f02(a5),a0      ; a0 = 0x408000-0x7F02 = 0x4000FE
 *   0B54F6  move.w -$7e80(a5),d0      ; d0 = index word at 0x400180
 *   0B54FA  move.b  $4(a7),(a0,d0.w)  ; store the byte the caller pushed
 *   0B5500  addq.w  #1,d0
 *   0B5502  cmpi.w  #$80,d0 ; bne ; moveq #0,d0   (wrap at 0x80)
 *   0B550A  cmp.w   -$7e7e(a5),d0     ; compare with word at 0x400182
 *   0B550E  bne.b   $b5514
 *   0B5510  moveq   #0,d0 ; bra.b $b551a
 *   0B5514  move.w  d0,-$7e80(a5) ; moveq #1,d0
 *   0B551A  rts
 *
 * The caller pushed a one-byte argument before the bsr, so at entry
 * (a7)+4 is that byte.  D0 = 1 when the index was advanced and stored,
 * 0 when it collided with the word at 0x400182. */
static void sGl_0B54F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x7F02u;                 /* 0x0B54F2 */
    uint32_t idx = rd16(m, a5 - 0x7E80u);       /* 0x0B54F6 */
    uint32_t arg = rd8(m, r->a[7] + 4u);        /* 0x0B54FA */

    wr8(m, a0 + idx, arg);                      /* 0x0B54FA */

    idx = (idx + 1u) & 0xFFFFu;                 /* 0x0B5500 */
    if (idx == 0x0080u) idx = 0u;               /* 0x0B5502..0x0B5508 */

    if (idx == rd16(m, a5 - 0x7E7Eu)) {         /* 0x0B550A */
        r->d[0] = 0u;                           /* 0x0B5510 */
    } else {
        wr16(m, a5 - 0x7E80u, idx);             /* 0x0B5514 */
        r->d[0] = 1u;                           /* 0x0B5518 */
    }

    r->a[7] += 4u;                              /* 0x0B551A rts */
}

int Gl_0B5398(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 1u;                          /* 0x0B5398 move.b #$e1,-(a7) */
    wr8(m, r->a[7], 0xE1u);

    push_long(m, r, 0x0B53A0u);                 /* 0x0B539C bsr.w $b54f2 */
    sGl_0B54F2(m, r);

    r->a[7] += 1u;                              /* 0x0B53A0 addq.l #1,a7 */

    r->a[7] -= 1u;                              /* 0x0B53A2 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);

    push_long(m, r, 0x0B53AAu);                 /* 0x0B53A6 bsr.w $b54f2 */
    sGl_0B54F2(m, r);

    r->a[7] += 1u;                              /* 0x0B53AA addq.l #1,a7 */

    for (;;) {                                  /* 0x0B53AC */
        push_long(m, r, 0x0B53B0u);             /* 0x0B53AC bsr.w $b545e */
        Gl_0B545E(m, r);
        if (r->d[0] != 0u) continue;            /* 0x0B53B0 tst.l d0 / bne */
        break;
    }

    r->a[7] = sp + 4u;                          /* 0x0B53B4 rts */
    return 0;
}
