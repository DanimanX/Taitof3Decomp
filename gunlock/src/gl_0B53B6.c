/* ROM 0x0B53B6: enqueue 0xE2, stack byte arg at SP+4, and 0xFF into the A5-0x7F02 ring buffer via sGl_0B54F2, then drain via Gl_0B545E. */
#include "gl_auto.h"

/* ROM 0x0B54F2: append byte SP+4 to ring buffer A5-0x7F02 at write cursor A5-0x7E80 (mod 0x80) unless full against A5-0x7E7E. */
static int sGl_0B54F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w = rd16(m, a5 - 0x7E80u);          /* 0x0B54F6 move.w -$7e80(a5), d0 */

    r->a[0] = a5 - 0x7F02u;                     /* 0x0B54F2 lea.l -$7f02(a5), a0 */
    wr8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)w,
        rd8(m, r->a[7] + 4u));                  /* 0x0B54FA move.b $4(a7), (a0, d0.w) */

    w = (uint16_t)(w + 1u);                     /* 0x0B5500 addq.w #$1, d0 */
    if (w == 0x0080u) {                         /* 0x0B5502..0x0B5506 cmpi.w #$80, d0; bne.b */
        w = 0u;                                 /* 0x0B5508 moveq #0, d0 */
    }
    if (w == rd16(m, a5 - 0x7E7Eu)) {           /* 0x0B550A..0x0B550E cmp.w -$7e7e(a5), d0; bne.b */
        r->d[0] = 0u;                           /* 0x0B5510 moveq #0, d0 (no capture reaches it yet, not counted) */
    } else {
        wr16(m, a5 - 0x7E80u, w);               /* 0x0B5514 move.w d0, -$7e80(a5) */
        r->d[0] = 1u;                           /* 0x0B5518 moveq #1, d0 */
    }

    r->a[7] += 4u;                              /* 0x0B551A rts */
    return 0;
}

int Gl_0B53B6(const f3mem_t *m, f3regs_t *r)
{
    uint8_t arg = rd8(m, r->a[7] + 4u);

    r->a[7] -= 2u;                              /* 0x0B53B6 move.b #$e2, -(a7) */
    wr8(m, r->a[7], 0xE2u);
    push_long(m, r, 0x000B53BEu);               /* 0x0B53BA bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                              /* 0x0B53BE addq.l #$2, a7 */

    r->a[7] -= 2u;                              /* 0x0B53C0 move.b $4(a7), -(a7) */
    wr8(m, r->a[7], arg);
    push_long(m, r, 0x000B53C8u);               /* 0x0B53C4 bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                              /* 0x0B53C8 addq.l #$2, a7 */

    r->a[7] -= 2u;                              /* 0x0B53CA move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000B53D2u);               /* 0x0B53CE bsr.w $b54f2 */
    sGl_0B54F2(m, r);
    r->a[7] += 2u;                              /* 0x0B53D2 addq.l #$2, a7 */

    do {                                        /* 0x0B53D4..0x0B53DA bsr.w $b545e; tst.l d0; bne.b */
        push_long(m, r, 0x000B53D8u);
        Gl_0B545E(m, r);
    } while (r->d[0] != 0u);

    r->a[7] += 4u;                              /* 0x0B53DC rts */
    return 0;
}
