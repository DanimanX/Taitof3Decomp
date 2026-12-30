/* ROM 0x05580A: start 3 palette fade-in-from-white slots for descriptors at A5+0x3008 via mid-entry 0x003064. */
#include "pb_auto.h"

/* ROM 0x003064: mid-function entry of Pb_00304C; set source to white table 0x32FA, shift D0.w, call Pb_002F00, and unwind A6 frame. */
static int sub_003064(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] << 6);

    r->a[0] = 0x000032FAu;                          /* 0x003064 lea.l $32fa(pc), a0 */
    r->d[0] = set_word(r->d[0], d0w);               /* 0x003068 lsl.w #$6, d0 */
    push_long(m, r, 0x0000306Eu);                   /* 0x00306A jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) {
        return -1;
    }

    r->d[0] = r->a[0];                              /* 0x00306E move.l a0, d0 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x003070 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = a6;                                   /* 0x003074 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x003076 rts */
    return 0;
}

int Pb_05580A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a4 = r->a[5] + 0x3008u;
    int16_t d7w = 2;
    uint16_t d1w = (uint16_t)r->d[0];
    int rc;

    r->a[7] = save_sp;                              /* 0x05580A movem.l d0-d1/d7/a0/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[7]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[4]);

    r->d[1] = set_word(r->d[1], d1w);               /* 0x05580E move.w d0, d1 */
    r->a[4] = a4;                                   /* 0x055810 lea.l $3008(a5), a4 */

    do {
        uint16_t d0w = rd16(m, a4 + 6u);            /* 0x055818 move.w $6(a4), d0 */
        uint32_t a0 = rd32(m, a4 + 0x0Au);          /* 0x05581C movea.l $a(a4), a0 */

        r->d[7] = set_word(r->d[7], (uint16_t)d7w); /* 0x055814 / 0x05583E */
        r->d[0] = set_word(r->d[0], d0w);
        a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x055820 movea.l (a0, d0.w * 4), a0 */
        r->a[0] = a0;

        push_word(m, r, 0x0010u);                   /* 0x055824 move.w #$10, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x055828 move.w d1, -(a7) */
        push_word(m, r, rd16(m, a4 + 8u));          /* 0x05582A move.w $8(a4), -(a7) */
        push_long(m, r, a0);                        /* 0x05582E move.l a0, -(a7) */
        push_long(m, r, 0x00055836u);               /* 0x055830 jsr $3064.l */
        if ((rc = sub_003064(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x055836 lea.l $a(a7), a7 */
        a4 += 0x0Eu;                                /* 0x05583A lea.l $e(a4), a4 */
        r->a[4] = a4;
        d7w--;                                      /* 0x05583E dbra d7, $55818 */
    } while (d7w >= 0);

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x055842 movem.l (a7)+, d0-d1/d7/a0/a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[7] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x055846 rts */
    return 0;
}
