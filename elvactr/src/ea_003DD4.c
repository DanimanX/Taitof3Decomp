/* ROM 0x003DD4: first activation of the stage object-list task. It clears the
 * 96-record entity table at A5-0x1568 (0x406A98), rebuilds its free-index list
 * at A5-0xC68 (0x407398), clears the 0x800-word object pool at 0x401F90 and
 * builds the 16-entry block-pointer table at 0x401F50, then yields:
 *
 *   003DD4  jsr $a68ea.l      clear 0x900 bytes at A5-0x1568, then 0xa693a
 *                            (96 longs at A5-0xC68 = A5-0x1568+0x18*i, and
 *                             long[A5-0xAE8] = A5-0xC68)
 *   003DDA  bsr $3e1e         clear 0x800 words at 0x401F90 + the A5-0x60xx
 *                            counters/heads; leaves D0.W = 0xFFFF
 *   003DDE  bsr $3e72         16 longs at 0x401F50 = 0x401F90+0x100*i;
 *                            long[A5-0x60D2] = 0x401F50
 *   003DE2  jsr $16b00e       word[A5+0x4DFC] = word[A5+0x4E02] = 0
 *   003DE8  trap #5           yield this task for the frame
 *   003DEA  ...               next activation: 0x4226 spawn counter, walk the
 *                            list at A5-0x60BE, 0x3F36 unlink; not reached by
 *                            this capture (it stops at the trap).
 *
 * The A5-relative cursor at 0xA693A is moveq, so D0's high word is cleared
 * there; 0x3E1E/0x3E72 only touch D0.W and leave 0x0000FFFF. */
#include "ea_auto.h"

/* 0x0A68EA: clear 0x900 bytes at A5-0x1568 and (via 0x0A693A) seed the
 * 96-long table at A5-0xC68 with the record addresses A5-0x1568+0x18*i. */
static void s_0a68ea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                    /* 0x0A68EA lea.l */
    uint32_t a1;
    uint32_t i;

    /* 0x0A68EE move.w #$8ff,d0 (only the low half changes) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x08FFu;
    for (i = 0; i < 0x900u; i++) {                 /* 0x0A68F2 clr.b (a0)+ */
        wr8(m, a0, 0u);
        a0 += 1u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;   /* dbra leaves 0xFFFF */
    r->a[0] = a0;                                  /* 0x406A98 + 0x900 */

    a1 = a5 - 0x0C68u;                             /* 0x0A693E lea.l -$c68(a5),a1 */
    a0 = a5 - 0x1568u;                             /* 0x0A693A lea.l -$1568(a5),a0 */
    wr32(m, a5 - 0x0AE8u, a1);                     /* 0x0A6942 move.l a1,-$ae8(a5) */
    r->d[0] = 0x0000005Fu;                         /* 0x0A6946 moveq #$5f,d0 */
    for (i = 0; i < 96u; i++) {                    /* 0x0A6948/0x0A694A/0x0A694E */
        wr32(m, a1, a0);
        a1 += 4u;
        a0 += 0x18u;
    }
    r->d[0] = 0x0000FFFFu;                         /* dbra ends at -1 */
    r->a[0] = a0;
    r->a[1] = a1;

    r->a[7] += 4u;                                 /* 0x0A68FC rts */
}

/* 0x16B00E: clear the two sound/command words at A5+0x4DFC and A5+0x4E02. */
static void s_16b00e(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x4DFCu, 0u);                /* 0x16B00E clr.w */
    wr16(m, r->a[5] + 0x4E02u, 0u);                /* 0x16B012 clr.w */
    r->a[7] += 4u;                                 /* 0x16B016 rts */
}

int Ea_003DD4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x003DDAu);                    /* 0x003DD4 jsr $a68ea.l */
    s_0a68ea(m, r);

    push_long(m, r, 0x003DDEu);                    /* 0x003DDA bsr.w $3e1e */
    Ea_003E1E(m, r);

    push_long(m, r, 0x003DE2u);                    /* 0x003DDE bsr.w $3e72 */
    Ea_003E72(m, r);

    push_long(m, r, 0x003DE8u);                    /* 0x003DE2 jsr $16b00e.l */
    s_16b00e(m, r);

    /* 0x003DE8 trap #5: the task yields. The capture's post state is taken at
     * this PC, so the activation ends here; the object walk after the trap is
     * the task's next activation and starts from the saved PC 0x003DEA. */
    return 0;
}
