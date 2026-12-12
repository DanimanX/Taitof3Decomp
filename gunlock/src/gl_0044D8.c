/* ROM 0x0044D8: check the service switch, initialize the start screen and yield. */
#include "gl_auto.h"

/* 0x001D58 (no capture reaches it yet, not counted) */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                  /* 0x001D58 movea.l (a7), a1 */

    for (;;) {
        uint8_t ch = rd8(m, a1++);                  /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u)                               /* 0x001D5C beq.b $1d66 */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);        /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                           /* 0x001D60..0x001D64 */
    }
    r->d[0] = (a1 + 1u) & ~1u;                      /* 0x001D66..0x001D6A */
    r->a[1] = a1;
    wr32(m, r->a[7], r->d[0]);                      /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                  /* 0x001D70 rts */
}

/* Record the missing target when a resumed path needs an untranslated call. */
static int pending_call(f3regs_t *r, uint32_t target)
{
    r->pc = target;
    return -1;
}

int Gl_0044D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    wr16(m, a5 - 0x5CEC, 0); /* 0x0044D8 */
    push_long(m, r, 0x44E2); /* 0x0044DC */
    if (Gl_007E46(m, r)) return -1;
    if (r->pc == 0x14F2) return Gl_0014F2(m, r);
    if (r->pc != 0x44E2) return 0;
    if (!(rd8(m, a5 - 0x5D54) & 0x80)) { /* 0x0044E2..0x0044E6 */
        wr8(m, a5 - 0x5D1C, 1); /* 0x0044E8 */
        wr8(m, a5 - 0x5CF7, 0); /* 0x0044EE */
    }
    push_long(m, r, 0x44F6); /* 0x0044F2 */
    push_word(m, r, 1); /* 0x005996 */
    push_long(m, r, 0x59A0); /* 0x00599A */
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x59A0) return 0;

    /* Resumed task (no capture reaches it yet, not counted). */
    if (Gl_0059A0(m, r)) return -1;
    if (r->pc != 0x44F6) return 0;
    wr8(m, a5 - 0x7FF2, 0xFF); /* 0x0044F6 */
    if (rd8(m, a5 - 0x5D54) & 0x80) { /* 0x0044FA..0x0044FE */
        wr8(m, a5 - 0x7FF2, 0); /* 0x004500 */
        return pending_call(r, 0x5B1E); /* 0x004504 */
    }
    /* 0x00450A */ push_word(m, r, 0x1);
    /* 0x00450E */ push_long(m, r, 0x4514);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x4514) return 0;
    /* 0x004514 */ r->a[7] += 2u;
    /* 0x004516 */ wr32(m, a5 - 0x5D06, 0x1000000);
    /* 0x00451E */ push_long(m, r, 0x4524);
    if (Gl_0A445C(m, r)) return -1;
    /* 0x004524 */ push_long(m, r, 0x452A);
    if (Gl_0016DE(m, r)) return -1;
    /* 0x00452A */ wr8(m, a5 - 0x5D1C, 0x1);
    /* 0x004530 */ wr8(m, a5 - 0x5CF7, 0x0);
    /* 0x004534 */ push_long(m, r, 0x4538);
    if (pending_call(r, 0x276A)) return -1;
    /* 0x004538 */ wr8(m, a5 - 0x7FF4, 0x0);
    /* 0x00453C */ wr8(m, a5 - 0x5CCD, 0x0);
    /* 0x004540 */ wr16(m, a5 - 0x5D1A, 0x0);
    /* 0x004544 */ wr16(m, a5 - 0x5D18, 0x0);
    /* 0x004548 */ wr16(m, a5 - 0x5CFA, 0x0);
    /* 0x00454C */ wr8(m, a5 - 0x5CF6, 0x0);
    /* 0x004550 */ push_word(m, r, 0x3);
    /* 0x004554 */ push_long(m, r, 0x455A);
    if (pending_call(r, 0x162E)) return -1;
    /* 0x00455A */ r->a[7] += 2u;
    /* 0x00455C */ wr16(m, a5 - 0x473A, 0x0);
    /* 0x004560 */ goto poll_credit;
wait_credit:
    /* 0x004562 */ push_word(m, r, 0x1);
    /* 0x004566 */ push_long(m, r, 0x456C);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x456C) return 0;
    /* 0x00456C */ r->a[7] += 2u;
poll_credit:
    /* 0x00456E */ wr16(m, a5 - 0x473A, rd16(m, a5 - 0x473A) + 1u);
    /* 0x004572 */ if ((int16_t)rd16(m, a5 - 0x473A) < 0)
    /* 0x004574 */ wr16(m, a5 - 0x473A, 0x7FFF);
    /* 0x00457A..0x00457E */ if (rd16(m, a5 - 0x5D9C)) goto ready;
    /* 0x004580..0x004588 */ if (rd16(m, 0xFFFFE) != 2) goto wait_credit;
    /* 0x00458A..0x00458E */ if (!rd16(m, a5 - 0x5D78)) goto wait_credit;
ready:
    /* 0x004590 */ wr8(m, a5 - 0x5CF7, 0x0);
    /* 0x004594..0x004598 */ if (rd8(m, a5 - 0x7F5C) & 0x80) goto reset_tasks;
    /* 0x00459A */ push_long(m, r, 0x45A0);
    if (Gl_0B5890(m, r)) return -1;
reset_tasks:
    /* 0x0045A0 */ push_long(m, r, 0x45A4);
    if (Gl_0056AA(m, r)) return -1;
    /* 0x0045A4 */ push_long(m, r, 0x45AA);
    if (Gl_0016DE(m, r)) return -1;
    /* 0x0045AA */ wr8(m, a5 - 0x5D1C, 0xFF);
    /* 0x0045B0 */ wr8(m, a5 - 0x7FF4, 0x0);
    /* 0x0045B4 */ wr8(m, a5 - 0x5CCD, 0x0);
    /* 0x0045B8 */ wr8(m, a5 - 0x5CF8, 0x0);
    /* 0x0045BC */ wr16(m, a5 - 0x5CEA, 0x0);
    /* 0x0045C0 */ wr16(m, a5 - 0x5CE8, 0x0);
    /* 0x0045C4 */ wr16(m, a5 - 0x5D1A, 0x0);
    /* 0x0045C8 */ wr16(m, a5 - 0x5D18, 0x0);
    /* 0x0045CC */ wr32(m, a5 - 0x5D16, 0x0);
    /* 0x0045D0 */ wr32(m, a5 - 0x5D12, 0x0);
    /* 0x0045D4 */ wr32(m, a5 - 0x5D0E, 0x0);
    /* 0x0045D8 */ wr32(m, a5 - 0x5D0A, 0x0);
    /* 0x0045DC */ wr16(m, a5 - 0x5CFE, 0x0);
    /* 0x0045E0 */ wr16(m, a5 - 0x5CFC, 0x0);
    /* 0x0045E4 */ wr16(m, a5 - 0x5D02, 0x0);
    /* 0x0045E8 */ wr16(m, a5 - 0x5D00, 0x0);
    /* 0x0045EC */ push_long(m, r, 0x45F0);
    if (Gl_0028AE(m, r)) return -1;
    /* 0x0045F0 */ push_word(m, r, 0x1);
    /* 0x0045F4 */ push_long(m, r, 0x45FA);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x45FA) return 0;
    /* 0x0045FA */ r->a[7] += 2u;
    /* 0x0045FC */ push_long(m, r, 0x4600);
    if (pending_call(r, 0x275C)) return -1;
    /* 0x004600 */ push_long(m, r, 0x4604);
    if (pending_call(r, 0x2678)) return -1;
    /* 0x004604 */ push_word(m, r, 0x1);
    /* 0x004608 */ push_long(m, r, 0x460E);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x460E) return 0;
    /* 0x00460E */ r->a[7] += 2u;
    /* 0x004610 */ push_long(m, r, 0x4614);
    if (Gl_0008D6(m, r)) return -1;
    /* 0x004614 */ push_long(m, r, 0x4618);
    if (Gl_00288C(m, r)) return -1;
    /* 0x004618 */ wr8(m, a5 - 0x7F13, 0x0);
wait_ready:
    /* 0x00461C */ push_word(m, r, 0x1);
    /* 0x004620 */ push_long(m, r, 0x4626);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x4626) return 0;
    /* 0x004626 */ r->a[7] += 2u;
    /* 0x004628..0x00462C */ if (rd8(m, a5 - 0x7F5C) & 0x80) goto wait_ready;
    /* 0x00462E */ push_word(m, r, 0x1);
    /* 0x004632 */ push_long(m, r, 0x4638);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x4638) return 0;
    /* 0x004638 */ r->a[7] += 2u;
    /* 0x00463A */ push_word(m, r, 0x5D);
    /* 0x00463E */ push_long(m, r, 0x4644);
    if (pending_call(r, 0xB562A)) return -1;
    /* 0x004644 */ r->a[7] += 2u;
    /* 0x004646 */ push_long(m, r, 0x55E2);
    /* 0x00464C */ push_word(m, r, 0x1);
    /* 0x004650 */ push_long(m, r, 0x4656);
    if (Gl_001638(m, r)) return -1;
    /* 0x004656 */ r->a[7] += 6u;
    /* 0x004658 */ push_word(m, r, 0x1);
    /* 0x00465C */ push_long(m, r, 0x4662);
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x4662) return 0;
    /* 0x004662 */ r->a[7] += 2u;
    r->d[1] = set_word(r->d[1], 0x4400); /* 0x004664 */
    r->a[0] = 0x61C602; /* 0x004668 */
    push_long(m, r, 0x4674); /* 0x00466E */
    sGl_001D58(m, r);
    /* DATA 0x004674-0x004679: inline glyphs, NUL and alignment */
    /* 0x00467A..0x0046A4: credit count and two-player prompt.
     * DATA 0x0046AA-0x0046C3: inline PUSH 1 OR 2 PLAYER BUTTON string.
     * 0x0046C4..0x0046D2: branch or print one-player prompt. */
    return Gl_00467A(m, r);
}
