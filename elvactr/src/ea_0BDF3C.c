/* ROM 0x0BDF3C: service and compact the two work-RAM object lists whose
 * count/slot arrays live at 0x41B818/0x41B81C and 0x41D920/0x41D924.
 * Four passes: run each list-A object's own hook (*(object)), drop the dead
 * list-A slots, compact list A, run each list-B object's update entry
 * (*(object+4)) from the highest slot down, then rebuild list B from the
 * survivors.
 *
 * Object layout used here: +0x00 long hook / live flag, +0x04 long update
 * entry, +0x16 word flag (bit7 = skip the pre-call bookkeeping).
 * The byte array at A5-0x84E (0x4077B2) is the slot bitmap; this routine
 * clears bit {d1:1} (before calling an active object's update) and sets bit
 * {d0:1} (when clearing a dead slot), counting from the MSB of each byte. */
#include "ea_auto.h"

/* 0x0BDF5C jsr ([a4]) / 0x0BDFE0 jsr (d0.l): the object supplies its own
 * entry point, so dispatch on the value. -1 when it is not translated. */
static int call_target(const f3mem_t *m, f3regs_t *r, uint32_t target, uint32_t ret)
{
    int rc;

    push_long(m, r, ret);
    switch (target) {
    case 0x0CDA24u: rc = Ea_0CDA24(m, r); break;
    case 0x0CDED2u: rc = Ea_0CDED2(m, r); break;
    case 0x0CFB96u: rc = Ea_0CFB96(m, r); break;
    case 0x0CFE4Eu: rc = Ea_0CFE4E(m, r); break;
    case 0x13869Cu: rc = Ea_13869C(m, r); break;
    default:        rc = -1; break;             /* entry not translated */
    }
    return rc;
}

int Ea_0BDF3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint8_t bm;
    uint16_t w;
    int16_t cnt;

    /* 0x0BDF3C..0x0BDF44: D1 = -1; D7 = signed list-A count. A negative
     * count means "list empty" and skips passes 1 and 2. */
    r->d[1] = 0xFFFFFFFFu;
    cnt = (int16_t)rd16(m, 0x41B818u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)cnt;
    if (cnt < 0)
        goto l_bdf9a;

    /* ---- pass 1, 0x0BDF46..0x0BDF6A: call each list-A object's hook ---- */
    r->a[4] = 0x41B81Cu;
l_bdf4c:
    r->d[0] = rd32(m, r->a[4]);                    /* 0x0BDF4C move.l (a4)+,d0 */
    r->a[4] += 4u;
    if ((int32_t)r->d[0] <= 0)                     /* 0x0BDF4E ble */
        goto l_bdf6a;
    if ((int32_t)rd32(m, r->d[0]) <= 0) {          /* 0x0BDF50 tst.l (d0) ; ble */
        wr32(m, r->a[4] - 4u, 0u);                 /* 0x0BDF66 clr.l -4(a4) */
        goto l_bdf6a;
    }
    r->a[7] -= 8u;                                 /* 0x0BDF56 movem.l d7/a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[4]);
    r->a[4] = r->d[0];                             /* 0x0BDF5A movea.l d0,a4 */
    if (call_target(m, r, rd32(m, r->a[4]), 0x0BDF60u) < 0)
        return -1;                                 /* hook not decompiled */
    r->d[7] = rd32(m, r->a[7] + 0u);               /* 0x0BDF60 movem.l (a7)+,d7/a4 */
    r->a[4] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
l_bdf6a:
    r->d[7] = (r->d[7] & 0xFFFF0000u) | ((r->d[7] - 1u) & 0xFFFFu);
    if ((r->d[7] & 0xFFFFu) != 0xFFFFu)            /* 0x0BDF6A dbra d7 */
        goto l_bdf4c;

    /* ---- pass 2, 0x0BDF6E..0x0BDF96: compact list A in place ---- */
    cnt = (int16_t)rd16(m, 0x41B818u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)cnt;
    r->a[4] = 0x41B81Cu;
    r->a[3] = r->a[4];                             /* 0x0BDF7A lea (a4),a3 */
    r->d[1] = 0xFFFFFFFFu;                         /* 0x0BDF7C moveq #-1,d1 */
l_bdf7e:
    r->d[0] = rd32(m, r->a[4]);                    /* 0x0BDF7E move.l (a4)+,d0 */
    r->a[4] += 4u;
    if ((int32_t)r->d[0] <= 0)                     /* 0x0BDF80 ble */
        goto l_bdf8c;
    if ((int32_t)rd32(m, r->d[0]) > 0) {           /* 0x0BDF82 tst.l (d0) ; bgt */
        wr32(m, r->a[3], r->d[0]);                 /* 0x0BDF92 move.l d0,(a3)+ */
        r->a[3] += 4u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) |
                  ((r->d[1] + 1u) & 0xFFFFu);      /* 0x0BDF94 addq.w #1,d1 */
        goto l_bdf96;
    }
    wr32(m, r->d[0], 0u);                          /* 0x0BDF88 clr.l (d0) */
l_bdf8c:
    wr32(m, r->a[4] - 4u, 0u);                     /* 0x0BDF8C clr.l -4(a4) */
l_bdf96:
    r->d[7] = (r->d[7] & 0xFFFF0000u) | ((r->d[7] - 1u) & 0xFFFFu);
    if ((r->d[7] & 0xFFFFu) != 0xFFFFu)            /* 0x0BDF96 dbra d7 */
        goto l_bdf7e;

l_bdf9a:
    wr16(m, 0x41B818u, (uint16_t)r->d[1]);         /* 0x0BDF9A move.w d1,$41b818 */

    /* ---- pass 3, 0x0BDFA0..0x0BE000: list B, highest slot down ---- */
    r->d[1] = 0xFFFFFFFFu;                         /* 0x0BDFA0 moveq #-1,d1 */
    cnt = (int16_t)rd16(m, 0x41D920u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)cnt;
    if (cnt < 0)                                   /* 0x0BDFA8 bmi.w */
        goto l_be02c;
    r->a[4] = 0x41D924u + 4u;
    r->a[4] += (uint32_t)((int32_t)cnt * 4);       /* 0x0BDFB2 lea 4(a4,d7.w*4),a4 */
l_bdfb6:
    r->a[4] -= 4u;                                 /* 0x0BDFB6 move.l -(a4),d0 */
    r->d[0] = rd32(m, r->a[4]);
    if ((int32_t)r->d[0] <= 0)                     /* 0x0BDFB8 ble */
        goto l_be000;
    if (rd8(m, r->d[0]) == 0u)                     /* 0x0BDFBA tst.b (d0) ; beq */
        goto l_bdfee;
    r->a[7] -= 8u;                                 /* 0x0BDFC0 movem.l d7/a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[4]);
    r->a[4] = r->d[0];                             /* 0x0BDFC4 movea.l d0,a4 */
    r->d[0] = rd32(m, r->a[4] + 4u);               /* 0x0BDFC6 move.l 4(a4),d0 */
    if ((int32_t)r->d[0] <= 0)                     /* 0x0BDFCA ble.w */
        goto l_bdfea;
    if ((rd8(m, r->a[4] + 0x16u) & 0x80u) != 0u)   /* 0x0BDFCE tst.b 0x16(a4) ; bmi */
        goto l_bdfe0;
    r->d[1] = 0u;                                  /* 0x0BDFD4 moveq #0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)rd16(m, r->a[4] + 0x16u);  /* 0x0BDFD6 move.w 0x16(a4),d1 */
    {                                              /* 0x0BDFDA bfclr -$84e(a5){d1:1} */
        uint32_t bit = r->d[1];
        uint32_t addr = (r->a[5] - 0x084Eu) + (bit >> 3);
        bm = (uint8_t)(rd8(m, addr) & ~(0x80u >> (bit & 7u)));
        wr8(m, addr, bm);
    }
l_bdfe0:
    if (call_target(m, r, r->d[0], 0x0BDFE4u) < 0)
        return -1;                                 /* update entry not decompiled */
    r->d[7] = rd32(m, r->a[7] + 0u);               /* 0x0BDFE4 movem.l (a7)+,d7/a4 */
    r->a[4] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto l_be000;
l_bdfea:
    r->d[7] = rd32(m, r->a[7] + 0u);               /* 0x0BDFEA movem.l (a7)+,d7/a4 */
    r->a[4] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
l_bdfee:
    wr32(m, r->a[4], 0u);                          /* 0x0BDFEE clr.l (a4) */
    w = rd16(m, r->d[0] + 0x16u);                  /* 0x0BDFF0 move.w 0x16(d0.l),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w >= 0) {                         /* 0x0BDFF6 bmi */
        r->d[0] = (uint32_t)(int32_t)(int16_t)w;   /* 0x0BDFF8 ext.l d0 */
        {                                          /* 0x0BDFFA bfset -$84e(a5){d0:1} */
            uint32_t bit = r->d[0];
            uint32_t addr = (r->a[5] - 0x084Eu) + (bit >> 3);
            bm = (uint8_t)(rd8(m, addr) | (0x80u >> (bit & 7u)));
            wr8(m, addr, bm);
        }
    }
l_be000:
    r->d[7] = (r->d[7] & 0xFFFF0000u) | ((r->d[7] - 1u) & 0xFFFFu);
    if ((r->d[7] & 0xFFFFu) != 0xFFFFu)            /* 0x0BE000 dbra d7 */
        goto l_bdfb6;

    /* ---- pass 4, 0x0BE004..0x0BE028: rebuild list B ---- */
    cnt = (int16_t)rd16(m, 0x41D920u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)cnt;
    r->a[4] = 0x41D924u;
    r->a[3] = r->a[4];                             /* 0x0BE010 lea (a4),a3 */
    r->d[1] = 0xFFFFFFFFu;                         /* 0x0BE012 moveq #-1,d1 */
l_be014:
    r->d[0] = rd32(m, r->a[4]);                    /* 0x0BE014 move.l (a4)+,d0 */
    r->a[4] += 4u;
    if ((int32_t)r->d[0] > 0) {                    /* 0x0BE016 ble */
        if (rd8(m, r->d[0]) != 0u) {               /* 0x0BE018 tst.b (d0) ; bne */
            wr32(m, r->a[3], r->d[0]);             /* 0x0BE024 move.l d0,(a3)+ */
            r->a[3] += 4u;
            r->d[1] = (r->d[1] & 0xFFFF0000u) |
                      ((r->d[1] + 1u) & 0xFFFFu);  /* 0x0BE026 addq.w #1,d1 */
            goto l_be028;
        }
    }
    wr32(m, r->a[4] - 4u, 0u);                     /* 0x0BE01E clr.l -4(a4) */
l_be028:
    r->d[7] = (r->d[7] & 0xFFFF0000u) | ((r->d[7] - 1u) & 0xFFFFu);
    if ((r->d[7] & 0xFFFFu) != 0xFFFFu)            /* 0x0BE028 dbra d7 */
        goto l_be014;

l_be02c:
    wr16(m, 0x41D920u, (uint16_t)r->d[1]);         /* 0x0BE02C move.w d1,$41d920 */
    r->a[7] = sp + 4u;                             /* rts pops the caller's PC */
    return 0;
}
