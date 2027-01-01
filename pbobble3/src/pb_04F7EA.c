/* ROM 0x04F7EA: start 4 sequential palette-fade slots via mid-entry 0x003090, advancing A0 by $40 and D1.w by 1 between calls. */
#include "pb_auto.h"

/* ROM 0x003090: mid-function entry of 0x003078; set target to white table 0x32FA, shift D0.w, call Pb_002F00, and unwind A6 frame. */
static int sub_003090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] << 6);

    r->a[1] = 0x000032FAu;                          /* 0x003090 lea.l $32fa(pc), a1 */
    r->d[0] = set_word(r->d[0], d0w);               /* 0x003094 lsl.w #$6, d0 */
    push_long(m, r, 0x0000309Au);                   /* 0x003096 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) {
        return -1;
    }

    r->d[0] = r->a[0];                              /* 0x00309A move.l a0, d0 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x00309C movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    r->a[7] = a6;                                   /* 0x0030A0 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0030A2 rts */
    return 0;
}

int Pb_04F7EA(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_pcs[4] = {
        0x0004F7FAu, 0x0004F814u, 0x0004F82Eu, 0x0004F848u
    };
    uint32_t i;
    int rc;

    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x0010u);                   /* 0x04F7EA / 0x04F804 / 0x04F81E / 0x04F838 move.w #$10, -(a7) */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x04F7EE / 0x04F808 / 0x04F822 / 0x04F83C move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x04F7F0 / 0x04F80A / 0x04F824 / 0x04F83E move.w d1, -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x04F7F2 / 0x04F80C / 0x04F826 / 0x04F840 move.l a0, -(a7) */
        push_long(m, r, ret_pcs[i]);                /* 0x04F7F4 / 0x04F80E / 0x04F828 / 0x04F842 jsr $3090.l */
        if ((rc = sub_003090(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x04F7FA / 0x04F814 / 0x04F82E / 0x04F848 lea.l $a(a7), a7 */
        if (i < 3u) {
            r->a[0] += 0x40u;                       /* 0x04F7FE / 0x04F818 / 0x04F832 adda.w #$40, a0 */
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x04F802 / 0x04F81C / 0x04F836 addq.w #$1, d1 */
        }
    }

    r->a[7] += 4u;                                  /* 0x04F84C rts */
    return 0;
}
