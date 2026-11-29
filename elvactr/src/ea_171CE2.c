/* ROM 0x171CE2: test a flag byte of the object at (8,A6) against a mask from
 * (0x10,A6) and route a text pointer to 0x0069F4: "HI " with count 2 when any
 * masked bit is set, "LOW" with count 5 otherwise.
 *
 *   171CE2  link.w A6,#0
 *   171CE6  A0 = (8,A6) ; D0 = zero-extended byte (A0)
 *   171CEE  D1 = sign-extended word (0x10,A6) ; D0 &= D1
 *   171CF6  beq 0x171D08
 *   171CF8  push.w #2 ; push.l (0xC,A6) ; pea 0x174835 ("HI ")  ; bra 0x171D16
 *   171D08  push.w #5 ; push.l (0xC,A6) ; pea 0x174839 ("LOW")
 *   171D16  jsr 0x0069F4 ; lea 0xA(A7),A7 ; unlk A6 ; rts
 *
 * 0x0069F4 expands each source byte into a (count,byte) pair at the destination
 * and returns the end pointer in D0. */
#include "ea_auto.h"

int Ea_171CE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;                 /* link.w a6,#0 */
    uint32_t a6_in = r->a[6];
    uint32_t a0;
    uint32_t d0, d1;

    wr32(m, a6, a6_in);                    /* 0x171CE2 */
    r->a[7] = a6;

    a0 = rd32(m, a6 + 0x0008u);            /* 0x171CE6 movea.l $8(a6),a0 */
    d0 = (uint32_t)rd8(m, a0);             /* 0x171CEA..0x171CEC moveq #0 + move.b */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x0010u);  /* 0x171CEE..0x171CF2 */
    r->d[1] = d1;
    d0 &= d1;                              /* 0x171CF4 and.l d1,d0 */
    r->d[0] = d0;

    if (d0 != 0u) {                        /* 0x171CF6 beq 0x171D08 */
        push_word(m, r, 0x0002u);          /* 0x171CF8 move.w #2,-(a7) */
        push_long(m, r, rd32(m, a6 + 0x000Cu));  /* 0x171CFC */
        push_long(m, r, 0x00174835u);      /* 0x171D00 pea.l $174835.l */
    } else {
        push_word(m, r, 0x0005u);          /* 0x171D08 move.w #5,-(a7) */
        push_long(m, r, rd32(m, a6 + 0x000Cu));  /* 0x171D0C */
        push_long(m, r, 0x00174839u);      /* 0x171D10 pea.l $174839.l */
    }
    push_long(m, r, 0x00171D1Cu);          /* 0x171D16 jsr $69f4.l */
    Ea_0069F4(m, r);
    r->a[0] = a0;                          /* 0x0069F4 leaves A0 at its source
                                            * argument; every captured call exits
                                            * with A0 = (8,A6) */

    r->a[7] = a6;                          /* 0x171D1C lea.l $a(a7),a7 */
    r->a[6] = a6_in;                       /* 0x171D20 unlk a6 */
    r->a[7] = a6 + 4u;
    r->a[7] += 4u;                         /* 0x171D22 rts */
    return 0;
}
