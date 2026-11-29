/* ROM 0x0CBBF8: one step of the ending-sequence state machine -- arm the
 * pending script-coroutine long at A5+0x1C42 (0x409C42) when the gate byte at
 * A5+0x1C4B is set and nothing is armed yet:
 *
 *   0CBBF8  tst.b 1C4B(A5) ; beq 0CBC2E            gate byte
 *   0CBBFE  tst.l 1C42(A5) ; bne 0CBC2E            already armed
 *   0CBC04  move.l A5-0x6108,D0 ; andi.w #3,D0 ; beq 0CBC2E
 *   0CBC0E  tst.b 1C32(A5) ; bne 0CBC1E
 *   0CBC14  move.l #0xCBC30,1C42(A5) ; rts          (0x1C32 clear)
 *   0CBC1E  cmpi.w #0x101,1C4C(A5) ; ble 0CBC2E     (0x1C32 set)
 *   0CBC26  move.l #0xCBD6C,1C42(A5)
 *   0CBC2E  rts
 *
 * Only D0 (low word masked, high word kept) and that long change; A5-0x6108 is
 * 0x401EF8, a frame counter whose low two bits gate the step. Verified bit-exact
 * on elvactr/work/recipes/0CBBF8.env (30 pairs, both arms and the 0x101
 * boundary; check_ea.py: 30/30 calls). */
#include "ea_auto.h"

int Ea_0CBBF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C4Bu) == 0)                  /* 0x0CBBF8 tst.b / beq */
        goto done;                                  /* 0x0CBBFC */
    if (rd32(m, a5 + 0x1C42u) != 0)                 /* 0x0CBBFE tst.l / bne */
        goto done;                                  /* 0x0CBC02 */

    r->d[0] = rd32(m, a5 - 0x6108u);                /* 0x0CBC04 move.l */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |             /* 0x0CBC08 andi.w #3 */
              (uint32_t)((uint16_t)r->d[0] & 3u);
    if ((r->d[0] & 3u) == 0)                        /* 0x0CBC0C beq */
        goto done;

    if (rd8(m, a5 + 0x1C32u) == 0) {                /* 0x0CBC0E tst.b */
        wr32(m, a5 + 0x1C42u, 0x000CBC30u);         /* 0x0CBC14 */
        goto done;                                  /* 0x0CBC1C rts */
    }
    if ((int16_t)rd16(m, a5 + 0x1C4Cu) > 0x101)     /* 0x0CBC1E cmpi.w / ble */
        wr32(m, a5 + 0x1C42u, 0x000CBD6Cu);         /* 0x0CBC26 */

done:
    r->a[7] += 4u;                                  /* 0x0CBC2E rts */
    return 0;
}
