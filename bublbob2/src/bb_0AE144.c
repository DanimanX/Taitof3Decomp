/* ROM 0x0AE144: step byte timer A4+0x26; on underflow reload 4 and stream
 * ROM string pointers from 0x0AE19C[A4+0x27] into *(A4+0x2C) advancing by
 * 0x0A until a negative sentinel (-1) switches to state 0x4C. */
#include "bb_auto.h"

int Bb_0AE144(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t t = rd8(m, a4 + 0x26u);
    uint16_t idx;
    int32_t d1;

    wr8(m, a4 + 0x26u, (uint8_t)(t - 1u));      /* 0x0AE144 subq.b #1,$26(a4) */
    if (t != 0u) {                              /* 0x0AE148 bcs.b $ae14c */
        r->a[7] += 4u;                          /* 0x0AE14A rts */
        return 0;
    }
    wr8(m, a4 + 0x26u, 4u);                     /* 0x0AE14C move.b #4,$26(a4) */
    idx = rd8(m, a4 + 0x27u);                   /* 0x0AE152-0x0AE156 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
    d1 = (int32_t)rd32(m, 0x000AE19Cu + (uint32_t)idx * 4u); /* 0x0AE15A */
    r->d[1] = (uint32_t)d1;
    if (d1 < 0) {                               /* 0x0AE164 bmi.b $ae17a */
        uint32_t a1 = a5 - 0x0E3Eu;             /* 0x0AE180-0x0AE184 lea -$107a(a5),a1 ; adda #$23c */

        wr16(m, a4 + 0x26u, 0x1400u);           /* 0x0AE17A */
        r->a[1] = a1;
        wr32(m, a4 + 0x2Cu, a1);                /* 0x0AE188 */
        wr32(m, a4 + 0x28u, 0u);                /* 0x0AE18C */
        wr8(m, a4 + 0x24u, 0x4Cu);              /* 0x0AE190 */
        r->a[7] += 4u;                          /* 0x0AE196 rts */
        return 0;
    }
    if (d1 != 0) {                              /* 0x0AE160-0x0AE162 tst.l ; beq */
        uint32_t a1 = rd32(m, a4 + 0x2Cu);      /* 0x0AE166 */

        r->a[1] = a1;
        wr32(m, a1, (uint32_t)d1);              /* 0x0AE16A */
        wr32(m, a4 + 0x2Cu, a1 + 0x0Au);        /* 0x0AE16C */
    }
    wr8(m, a4 + 0x27u, (uint8_t)(idx + 1u));    /* 0x0AE174 addq.b #1,$27(a4) */
    r->a[7] += 4u;                              /* 0x0AE178 rts */
    return 0;
}
