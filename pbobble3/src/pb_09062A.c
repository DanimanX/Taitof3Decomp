/* ROM 0x09062A: load background/stage object A4 from *(A5+0x2FF2), call its init handler A4+0x1C, and advance A5+0x2FEE to 0x090640. */
#include "pb_auto.h"

/* Helper 0x090CE8 (reached by pair 0): draw RLE block 0x248FA to 0x612000 and call Pb_0907E4. */
static int sub_090CE8(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0u);                            /* 0x090CE8 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090CEA clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090CEC clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x090CEE move.w #$20, -(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x090CF2 pea.l $612000.l */
    push_long(m, r, 0x000248FAu);                   /* 0x090CF8 move.l #$248fa, -(a7) */
    push_long(m, r, 0x00090D04u);                   /* 0x090CFE jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) {
        return -1;
    }
    r->a[7] += 16u;                                 /* 0x090D04 lea.l $10(a7), a7 */

    push_long(m, r, 0x00090D0Cu);                   /* 0x090D08 bsr.w $907e4 */
    if (Pb_0907E4(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x090D0C rts */
    return 0;
}

/* Helper 0x090E24 (reached by pair 3): draw RLE blocks 0x255D0 and 0x25644 to 0x613000 and 0x613500. */
static int sub_090E24(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0u);                            /* 0x090E24 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090E26 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090E28 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x090E2A move.w #$20, -(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x090E2E pea.l $613000.l */
    push_long(m, r, 0x000255D0u);                   /* 0x090E34 move.l #$255d0, -(a7) */
    push_long(m, r, 0x00090E40u);                   /* 0x090E3A jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) {
        return -1;
    }
    r->a[7] += 16u;                                 /* 0x090E40 lea.l $10(a7), a7 */

    push_word(m, r, 0u);                            /* 0x090E44 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090E46 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090E48 clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* 0x090E4A move.w #$24, -(a7) */
    push_long(m, r, 0x00613500u);                   /* 0x090E4E pea.l $613500.l */
    push_long(m, r, 0x00025644u);                   /* 0x090E54 move.l #$25644, -(a7) */
    push_long(m, r, 0x00090E60u);                   /* 0x090E5A jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) {
        return -1;
    }
    r->a[7] += 16u;                                 /* 0x090E60 lea.l $10(a7), a7 */

    r->a[7] += 4u;                                  /* 0x090E64 rts */
    return 0;
}

int Pb_09062A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = rd32(m, a5 + 0x2FF2u);            /* 0x09062A movea.l $2ff2(a5), a4 */
    uint32_t a0;

    a4 = rd32(m, a4);                               /* 0x09062E movea.l (a4), a4 */
    a0 = rd32(m, a4 + 0x1Cu);                       /* 0x090630 movea.l $1c(a4), a0 */
    r->a[4] = a4;
    r->a[0] = a0;

    push_long(m, r, 0x00090636u);                   /* 0x090634 jsr (a0) */
    switch (a0) {
    case 0x00090CE8u:
        if (sub_090CE8(m, r) < 0) {
            return -1;
        }
        break;
    case 0x00090D50u:
        if (Pb_090D50(m, r) < 0) {
            return -1;
        }
        break;
    case 0x00090D76u:
        if (Pb_090D76(m, r) < 0) {
            return -1;
        }
        break;
    case 0x00090E24u:
        if (sub_090E24(m, r) < 0) {
            return -1;
        }
        break;
    default:
        /* (no capture reaches it yet, not counted) */
        return -1;
    }

    wr32(m, a5 + 0x2FEEu, 0x00090640u);             /* 0x090636 move.l #$90640, $2fee(a5) */
    r->a[7] += 4u;                                  /* 0x09063E rts */
    return 0;
}
