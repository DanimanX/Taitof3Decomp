/* ROM 0x04F700: queue fade-out-to-white slots for A4+0x08 via 0x003090 and four 4-slot groups at A4+0x0C..0x18 via Pb_04F7EA. */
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

int Pb_04F700(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint8_t a4_off;
        uint16_t d1_val;
        uint32_t ret_pc;
    } groups[4] = {
        { 0x0Cu, 0x0020u, 0x0004F72Au },            /* 0x04F71A..0x04F726 */
        { 0x10u, 0x0024u, 0x0004F73Au },            /* 0x04F72A..0x04F736 */
        { 0x14u, 0x0028u, 0x0004F74Au },            /* 0x04F73A..0x04F746 */
        { 0x18u, 0x002Cu, 0x0004F75Au }             /* 0x04F74A..0x04F756 */
    };
    uint32_t a4 = r->a[4];
    int i;
    int rc;

    push_word(m, r, 0x0010u);                       /* 0x04F700 move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x04F704 move.w #$5, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x04F708 move.w #$1a0, -(a7) */
    push_long(m, r, rd32(m, a4 + 8u));              /* 0x04F70C move.l $8(a4), -(a7) */
    push_long(m, r, 0x0004F716u);                   /* 0x04F710 jsr $3090.l */
    if ((rc = sub_003090(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 10u;                                 /* 0x04F716 lea.l $a(a7), a7 */

    for (i = 0; i < 4; i++) {
        r->a[0] = rd32(m, a4 + groups[i].a4_off);   /* 0x04F71A/2A/3A/4A movea.l off(a4), a0 */
        r->d[1] = set_word(r->d[1], groups[i].d1_val); /* 0x04F71E/2E/3E/4E move.w #d1, d1 */
        r->d[2] = set_word(r->d[2], 0x0005u);       /* 0x04F722/32/42/52 move.w #$5, d2 */
        push_long(m, r, groups[i].ret_pc);          /* 0x04F726/36/46/56 bsr.w $4f7ea */
        if ((rc = Pb_04F7EA(m, r)) < 0) {
            return rc;
        }
    }

    r->a[7] += 4u;                                  /* 0x04F75A rts */
    return 0;
}
