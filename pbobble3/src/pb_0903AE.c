/* ROM 0x0903AE: (0x0903AE is mid-instruction of 0x0903AC move.w #$1a0, -(a7) in routine 0x0903A4..0x090430): queue fade-out-to-white slots for A4+0x00..0x08 via Pb_003078 and four 4-slot groups at A4+0x0C..0x18 via 0x090432. */
#include "pb_auto.h"

/* ROM 0x090432: start 4 sequential palette-fade slots via Pb_003078, advancing A0 by $40 and D1.w by 1 between calls. */
static int sub_090432(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_pcs[4] = {
        0x00090442u, 0x0009045Cu, 0x00090476u, 0x00090490u
    };
    uint32_t i;
    int rc;

    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x0010u);                   /* 0x090432 / 0x09044C / 0x090466 / 0x090480 move.w #$10, -(a7) */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x090436 / 0x090450 / 0x09046A / 0x090484 move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x090438 / 0x090452 / 0x09046C / 0x090486 move.w d1, -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x09043A / 0x090454 / 0x09046E / 0x090488 move.l a0, -(a7) */
        push_long(m, r, ret_pcs[i]);                /* 0x09043C / 0x090456 / 0x090470 / 0x09048A jsr $3078.l */
        if ((rc = Pb_003078(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x090442 / 0x09045C / 0x090476 / 0x090490 lea.l $a(a7), a7 */
        if (i < 3u) {
            r->a[0] += 0x40u;                       /* 0x090446 / 0x090460 / 0x09047A adda.w #$40, a0 */
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x09044A / 0x090464 / 0x09047E addq.w #$1, d1 */
        }
    }

    r->a[7] += 4u;                                  /* 0x090494 rts */
    return 0;
}

int Pb_0903AE(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint8_t a4_off;
        uint16_t slot_id;
        uint32_t ret_pc;
    } singles[3] = {
        { 0x00u, 0x01A0u, 0x000903B8u },            /* 0x0903A4..0x0903B8 (0x0903AE is the #$1a0 word of 0x0903AC) */
        { 0x04u, 0x01A1u, 0x000903D2u },            /* 0x0903BC..0x0903D2 */
        { 0x08u, 0x01A2u, 0x000903ECu }             /* 0x0903D6..0x0903EC */
    };
    static const struct {
        uint8_t a4_off;
        uint16_t d1_val;
        uint32_t ret_pc;
    } groups[4] = {
        { 0x0Cu, 0x0020u, 0x00090400u },            /* 0x0903F0..0x0903FC */
        { 0x10u, 0x0024u, 0x00090410u },            /* 0x090400..0x09040C */
        { 0x14u, 0x0028u, 0x00090420u },            /* 0x090410..0x09041C */
        { 0x18u, 0x002Cu, 0x00090430u }             /* 0x090420..0x09042C */
    };
    uint32_t a4 = r->a[4];
    int i;
    int rc;

    for (i = 0; i < 3; i++) {
        push_word(m, r, 0x0010u);                   /* 0x0903A4 / 0x0903BC / 0x0903D6 move.w #$10, -(a7) */
        push_word(m, r, 0x0007u);                   /* 0x0903A8 / 0x0903C0 / 0x0903DA move.w #$7, -(a7) */
        push_word(m, r, singles[i].slot_id);        /* 0x0903AC / 0x0903C4 / 0x0903DE move.w #slot_id, -(a7) (0x0903AE is the #$1a0 word) */
        push_long(m, r, rd32(m, a4 + singles[i].a4_off)); /* 0x0903B0 / 0x0903C8 / 0x0903E2 move.l off(a4), -(a7) */
        push_long(m, r, singles[i].ret_pc);         /* 0x0903B2 / 0x0903CC / 0x0903E6 jsr $3078.l */
        if ((rc = Pb_003078(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x0903B8 / 0x0903D2 / 0x0903EC lea.l $a(a7), a7 */
    }

    for (i = 0; i < 4; i++) {
        r->a[0] = rd32(m, a4 + groups[i].a4_off);   /* 0x0903F0 / 0x090400 / 0x090410 / 0x090420 movea.l off(a4), a0 */
        r->d[1] = set_word(r->d[1], groups[i].d1_val); /* 0x0903F4 / 0x090404 / 0x090414 / 0x090424 move.w #d1, d1 */
        r->d[2] = set_word(r->d[2], 0x0007u);       /* 0x0903F8 / 0x090408 / 0x090418 / 0x090428 move.w #$7, d2 */
        push_long(m, r, groups[i].ret_pc);          /* 0x0903FC / 0x09040C / 0x09041C / 0x09042C bsr.w $90432 */
        if ((rc = sub_090432(m, r)) < 0) {
            return rc;
        }
    }

    r->a[7] += 4u;                                  /* 0x090430 rts */
    return 0;
}
