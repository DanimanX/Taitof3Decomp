/* ROM 0x09C414: cycle palette frame A4+0x2A (0..30) every 3 ticks from 0x09C54C via Pb_09C456 until A5-0x3F6 >= 2, then clear task slot (A6). */
#include "pb_auto.h"

int Pb_09C414(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t t28;
    int rc;

    t28 = (uint16_t)(rd16(m, a4 + 0x28u) - 1u);     /* 0x09C414 subq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, t28);
    if ((int16_t)t28 < 0) {                         /* 0x09C418 bpl.b $9c44a */
        uint16_t t2a;

        wr16(m, a4 + 0x28u, 0x0002u);               /* 0x09C41A move.w #$2, $28(a4) */
        t2a = (uint16_t)(rd16(m, a4 + 0x2Au) + 1u); /* 0x09C420 addq.w #$1, $2a(a4) */
        wr16(m, a4 + 0x2Au, t2a);
        if ((int16_t)t2a >= 0x001F) {               /* 0x09C424..0x09C42A cmpi.w #$1f, $2a(a4) ; blt.b $9c430 */
            wr16(m, a4 + 0x2Au, 0u);                /* 0x09C42C clr.w $2a(a4) */
        }

        r->a[0] = 0x0009C54Cu;                      /* 0x09C430 lea.l $9c54c.l, a0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x2Au)); /* 0x09C436 move.w $2a(a4), d0 */
        r->d[1] = set_word(r->d[1], 0x001Fu);       /* 0x09C43A move.w #$1f, d1 */
        r->d[2] = set_word(r->d[2], 0x0020u);       /* 0x09C43E move.w #$20, d2 */
        r->d[3] = set_word(r->d[3], 0x0001u);       /* 0x09C442 move.w #$1, d3 */
        push_long(m, r, 0x0009C44Au);               /* 0x09C446 bsr.w $9c456 */
        if ((rc = Pb_09C456(m, r)) < 0) {
            return rc;
        }
    }

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0x0002) {  /* 0x09C44A..0x09C450 cmpi.w #$2, -$3f6(a5) ; blt.b $9c40c */
        wr32(m, r->a[6], 0x0009C414u);              /* $9c40c: keep state at $9c414 and return */
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, r->a[6], 0u);                           /* 0x09C452 clr.l (a6) */
    r->a[7] += 4u;                                  /* 0x09C454 rts */
    return 0;
}
