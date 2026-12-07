/* ROM 0x0C0036: object gate.  If the word at A4+0xB2 is 1 and the word at
 * A4+0xB4 is positive, ask 0x0C2922 whether the word at A4+0x32 is negative
 * (it returns 0xFFFF or 0); when it answers "not negative" the same sign test
 * is tail-jumped to 0x0C2A16 for the word at A4+0x38.  Every path ends at the
 * shared exit 0x0C0056 with D0 = 0.
 *
 *   0C0036  cmpi.w #$1,A4+0xB2 ; bne 0C0056
 *   0C003E  tst.w  A4+0xB4     ; ble 0C0056
 *   0C0044  jsr    0C2922      ; beq 0C0056
 *   0C004C  jmp    0C2A16
 *   0C0052  moveq #-1,D0 ; rts      (unreached from 0C0036)
 *   0C0056  moveq #0,D0  ; rts
 *
 * Only D0 and the stack (rts) change; A4 is read as a plain object pointer. */
#include "ea_auto.h"

/* 0x0C2922: tst.w A4+0x32 ; spl.b D0 ; ext.w D0 ; rts
 * D0 low word = 0xFFFF when the word is negative, else 0; bits 31..16 of D0
 * are untouched (spl.b only writes the low byte, ext.w the low word). */
static int ea_0C2922(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t v = rd16(m, r->a[4] + 0x0032u);

    /* 0x0C2922 tst.w sets N from bit 15; 0x0C2926 spl.b D0 (0xFF/0x00);
     * 0x0C2928 ext.w D0 sign-extends that byte to the whole low word. */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((v & 0x8000u) ? 0x0000u : 0xFFFFu) /* spl: 0xFF when plus */;
    r->a[7] = sp + 4u;                             /* 0x0C292A rts */
    return (r->d[0] & 0xFFFFu) != 0u;              /* Z flag of ext.w */
}

/* 0x0C2A16: tst.w A4+0x38 ; spl.b D0 ; ext.w D0 ; rts
 * Reached by jmp, so its rts returns directly to Ea_0C0036's caller. */
static void ea_0C2A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t v = rd16(m, r->a[4] + 0x0038u);

    /* 0x0C2A16..0x0C2A1C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((v & 0x8000u) ? 0x0000u : 0xFFFFu) /* spl: 0xFF when plus */;
    r->a[7] = sp + 4u;                             /* 0x0C2A1E rts */
}

int Ea_0C0036(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x0C0036 cmpi.w #1,A4+0xB2 ; 0x0C003C bne 0C0056 */
    if ((uint16_t)rd16(m, a4 + 0x00B2u) != 1u)
        goto exit0;

    /* 0x0C003E tst.w A4+0xB4 ; 0x0C0042 ble 0C0056 (signed) */
    if ((int16_t)rd16(m, a4 + 0x00B4u) <= 0)
        goto exit0;

    /* 0x0C0044 jsr 0C2922 ; 0x0C004A beq 0C0056 */
    push_long(m, r, 0x000C004Au);
    if (ea_0C2922(m, r) == 0)
        goto exit0;

    /* 0x0C004C jmp 0C2A16 - tail call, the callee's rts returns to our caller */
    ea_0C2A16(m, r);
    return 0;

exit0:
    /* 0x0C0056 moveq #0,D0 ; 0x0C0058 rts */
    r->d[0] = 0u;
    r->a[7] = sp + 4u;
    return 0;
}
