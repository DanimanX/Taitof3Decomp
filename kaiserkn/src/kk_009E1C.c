/* ROM 0x009E1C: palette viewer of the test menu: copy the selected palette row to the shown one (0x440300) and its values to A5+0x2802. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_009E1C(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x440000u;                                             /* 0x009E1C lea.l $440000.l, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F4u));         /* 0x009E22 move.w $27f4(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 6));           /* 0x009E26 lsl.w #$6, d0 */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0];         /* 0x009E28 lea.l (a1, d0.w), a1 */
    r->a[2] = 0x440300u;                                             /* 0x009E2C lea.l $440300.l, a2 */
    r->a[3] = r->a[5] + 0x2802u;                                     /* 0x009E32 lea.l $2802(a5), a3 */
    r->d[3] = set_word(r->d[3], 0x1Fu);                              /* 0x009E36 move.w #$1f, d3 */
L_009E3A:
    r->d[0] = rd32(m, r->a[1]);                                      /* 0x009E3A move.l (a1)+, d0 */
    r->a[1] += 4u;
    wr32(m, r->a[2], r->d[0]);                                       /* 0x009E3C move.l d0, (a2)+ */
    r->a[2] += 4u;
    CALL(Kk_00A04C, 0x00A04Cu, 0x009E42u);                           /* 0x009E3E jsr $a04c(pc) */
    wr16(m, r->a[3], (uint16_t)r->d[0]);                             /* 0x009E42 move.w d0, (a3)+ */
    r->a[3] += 2u;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));           /* 0x009E44 dbra d3, $9e3a */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_009E3A;
    wr32(m, r->a[2] + 0xCu, rd32(m, r->a[1] - 0x40u));               /* 0x009E48 move.l -$40(a1), $c(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009E4E rts */
    r->a[7] += 4u;
    return 0;
}
