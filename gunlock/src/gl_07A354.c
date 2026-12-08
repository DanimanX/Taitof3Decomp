/* ROM 0x07A354: if the object at A4 is not "dead" ($62(A4) >= 0) copy the two
 * longs at $8(A0) (A0 = $30(A4)) into $80/$84(A4), else if A0's object is dead
 * mark A4 dead by storing -1 into $62(A4). */
#include "gl_auto.h"

int Gl_07A354(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int8_t b;
    uint32_t a0, d0, d1;

    /* 0x07A354  tst.b $62(a4) */
    b = (int8_t)rd8(m, a4 + 0x62u);
    if (b < 0) {                                   /* 0x07A358 bmi.b $7a376 */
        r->a[7] = sp + 4u;                         /* 0x07A376 rts */
        return 0;
    }

    a0 = rd32(m, a4 + 0x30u);                      /* 0x07A35A movea.l $30(a4),a0 */
    r->a[0] = a0;

    b = (int8_t)rd8(m, a0 + 0x62u);                /* 0x07A35E tst.b $62(a0) */
    if (b < 0) {                                   /* 0x07A362 bpl.b $7a36a not taken */
        wr8(m, a4 + 0x62u, 0xFFu);                 /* 0x07A364 st.b $62(a4) */
        r->a[7] = sp + 4u;                         /* 0x07A368 rts */
        return 0;
    }

    d0 = rd32(m, a0 + 0x08u);                      /* 0x07A36A movem.l $8(a0),d0-d1 */
    d1 = rd32(m, a0 + 0x0Cu);
    r->d[0] = d0;
    r->d[1] = d1;

    wr32(m, a4 + 0x80u, d0);                       /* 0x07A370 movem.l d0-d1,$80(a4) */
    wr32(m, a4 + 0x84u, d1);

    r->a[7] = sp + 4u;                             /* 0x07A376 rts */
    return 0;
}
