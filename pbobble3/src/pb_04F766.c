/* ROM 0x04F766: (0x04F766 is mid-instruction of 0x04F764 move.w #$19e, -(a7) in routine 0x04F75C..0x04F7E8): queue fade-out-to-white slots for A4+0x00..0x08 via 0x003090 and four 4-slot groups at A4+0x0C..0x18 via Pb_04F7EA. */
#include "pb_auto.h"

/* partial 0x003090: mid-function entry of 0x003078; set target to white table 0x32FA, shift D0.w, call Pb_002F00, and unwind A6 frame. */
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

int Pb_04F766(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint8_t a4_off;
        uint16_t slot_id;
        uint32_t ret_pc;
    } singles[3] = {
        { 0x00u, 0x019Eu, 0x0004F770u },            /* 0x04F75C..0x04F770 (0x04F766 is the #$19e word of 0x04F764) */
        { 0x04u, 0x019Fu, 0x0004F78Au },            /* 0x04F774..0x04F78A */
        { 0x08u, 0x01A0u, 0x0004F7A4u }             /* 0x04F78E..0x04F7A4 */
    };
    static const struct {
        uint8_t a4_off;
        uint16_t d1_val;
        uint32_t ret_pc;
    } groups[4] = {
        { 0x0Cu, 0x0020u, 0x0004F7B8u },            /* 0x04F7A8..0x04F7B4 */
        { 0x10u, 0x0024u, 0x0004F7C8u },            /* 0x04F7B8..0x04F7C4 */
        { 0x14u, 0x0028u, 0x0004F7D8u },            /* 0x04F7C8..0x04F7D4 */
        { 0x18u, 0x002Cu, 0x0004F7E8u }             /* 0x04F7D8..0x04F7E4 */
    };
    uint32_t a4 = r->a[4];
    int i;
    int rc;

    for (i = 0; i < 3; i++) {
        push_word(m, r, 0x0010u);                   /* 0x04F75C / 0x04F774 / 0x04F78E move.w #$10, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x04F760 / 0x04F778 / 0x04F792 move.w #$6, -(a7) */
        push_word(m, r, singles[i].slot_id);        /* 0x04F764 / 0x04F77C / 0x04F796 move.w #slot_id, -(a7) (0x04F766 is the #$19e word) */
        push_long(m, r, rd32(m, a4 + singles[i].a4_off)); /* 0x04F768 / 0x04F780 / 0x04F79A move.l off(a4), -(a7) */
        push_long(m, r, singles[i].ret_pc);         /* 0x04F76A / 0x04F784 / 0x04F79E jsr $3090.l */
        if ((rc = sub_003090(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x04F770 / 0x04F78A / 0x04F7A4 lea.l $a(a7), a7 */
    }

    for (i = 0; i < 4; i++) {
        r->a[0] = rd32(m, a4 + groups[i].a4_off);   /* 0x04F7A8 / 0x04F7B8 / 0x04F7C8 / 0x04F7D8 movea.l off(a4), a0 */
        r->d[1] = set_word(r->d[1], groups[i].d1_val); /* 0x04F7AC / 0x04F7BC / 0x04F7CC / 0x04F7DC move.w #d1, d1 */
        r->d[2] = set_word(r->d[2], 0x0006u);       /* 0x04F7B0 / 0x04F7C0 / 0x04F7D0 / 0x04F7E0 move.w #$6, d2 */
        push_long(m, r, groups[i].ret_pc);          /* 0x04F7B4 / 0x04F7C4 / 0x04F7D4 / 0x04F7E4 bsr.w $4f7ea */
        if ((rc = Pb_04F7EA(m, r)) < 0) {
            return rc;
        }
    }

    r->a[7] += 4u;                                  /* 0x04F7E8 rts */
    return 0;
}
