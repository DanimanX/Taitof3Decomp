/* ROM 0x0486CC: add +4(A2).w to D2.w and tail-call 0x04DBB6 (cull & enqueue sprite). */
#include "kk_auto.h"

/* ROM 0x04DBB6: cull sprite against [0, 0x140) screen X bounds and enqueue via Kk_003E3C. */
static int sKk_04DBB6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1;
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t a0 = 0x000A3FC4u;                        /* 0x04DBB8 lea.l $a3fc4.l, a0 */
    uint32_t entry;
    uint32_t ptr;
    int32_t idx = (int32_t)(int16_t)d0;

    push_word(m, r, d0);                              /* 0x04DBB6 move.w d0, -(a7) */
    r->a[0] = a0;

    entry = a0 + (uint32_t)(idx * 8);
    d1 = rd16(m, entry + 4u);                         /* 0x04DBBE move.w $4(a0, d0.w * 8), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    ptr = rd32(m, entry);                             /* 0x04DBC2 move.b ([a0, d0.w * 8]), d0 */
    d0 = (uint16_t)(int16_t)(int8_t)rd8(m, ptr);      /* 0x04DBC6 ext.w d0 */
    d0 = (uint16_t)(d0 + 1u);                         /* 0x04DBC8 addq.w #$1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                                   /* 0x04DBCA beq.b $4dc02 */
        goto out_pop;
    }

    if ((r->d[5] & 0x0100u) != 0u) {                  /* 0x04DBCC..0x04DBD0 btst #$8, d5 ; beq.b $4dbec */
        d0 = (uint16_t)(d0 << 4);                     /* 0x04DBD2 lsl.w #$4, d0 */
        d0 = (uint16_t)(d0 + d1);                     /* 0x04DBD4 add.w d1, d0 */
        d0 = (uint16_t)(-d0);                         /* 0x04DBD6 neg.w d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if ((int16_t)d2 <= (int16_t)d0) {             /* 0x04DBD8..0x04DBDA */
            goto out_pop;
        }
        d1 = (uint16_t)(-d1);                         /* 0x04DBDC neg.w d1 */
        d1 = (uint16_t)(d1 + 0x0140u);                /* 0x04DBDE addi.w #$140, d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if ((int16_t)d2 >= (int16_t)d1) {             /* 0x04DBE2..0x04DBE4 */
            goto out_pop;
        }
    } else {
        /* 0x04DBEC..0x04DBFA (not run in this copy, not counted here: validated in another file) */
        if ((int16_t)d2 <= (int16_t)d1) {
            goto out_pop;
        }
        d0 = (uint16_t)(d0 << 4);
        d0 = (uint16_t)(d0 + d1);
        d0 = (uint16_t)(d0 + 0x0140u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if ((int16_t)d2 >= (int16_t)d0) {
            goto out_pop;
        }
    }

    d0 = rd16(m, r->a[7]);                            /* 0x04DBE6 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    return Kk_003E3C(m, r);                           /* 0x04DBE8 jmp $3e3c.w */

out_pop:
    /* 0x04DC02..0x04DC04 (not run in this copy, not counted here: validated in another file) */
    d0 = rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;
    return 0;
}

int Kk_0486CC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 4u)); /* 0x0486CC add.w $4(a2), d2 */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    return sKk_04DBB6(m, r);                          /* 0x0486D0 jmp $4dbb6.l */
}
