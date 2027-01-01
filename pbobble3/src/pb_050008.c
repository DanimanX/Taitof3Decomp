/* ROM 0x050008: draw 20 consecutive 0x24-row RLE tilemap strips (routine starts at 0x04FEFC..0x05017C; 0x050008 falls inside 0x050006 pea.l $613020.l) into 0x613000..0x61304C via Pb_005430. */
#include "pb_auto.h"

int Pb_050008(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint32_t dst;
        uint32_t src;
        uint32_t ret_pc;
    } k_strips[20] = {
        { 0x00613000u, 0x0016BE36u, 0x0004FF18u }, /* 0x04FEFC..0x04FF1B */
        { 0x00613004u, 0x0016BE3Eu, 0x0004FF38u }, /* 0x04FF1C..0x04FF3B */
        { 0x00613008u, 0x0016BE58u, 0x0004FF58u }, /* 0x04FF3C..0x04FF5B */
        { 0x0061300Cu, 0x0016BE72u, 0x0004FF78u }, /* 0x04FF5C..0x04FF7B */
        { 0x00613010u, 0x0016BE9Eu, 0x0004FF98u }, /* 0x04FF7C..0x04FF9B */
        { 0x00613014u, 0x0016BECAu, 0x0004FFB8u }, /* 0x04FF9C..0x04FFBB */
        { 0x00613018u, 0x0016BEF6u, 0x0004FFD8u }, /* 0x04FFBC..0x04FFDB */
        { 0x0061301Cu, 0x0016BF22u, 0x0004FFF8u }, /* 0x04FFDC..0x04FFFB */
        { 0x00613020u, 0x0016BF48u, 0x00050018u }, /* 0x04FFFC..0x05001B (0x050008 inside 0x050006 pea.l) */
        { 0x00613024u, 0x0016BF7Au, 0x00050038u }, /* 0x05001C..0x05003B */
        { 0x00613028u, 0x0016BFA6u, 0x00050058u }, /* 0x05003C..0x05005B */
        { 0x0061302Cu, 0x0016BFCCu, 0x00050078u }, /* 0x05005C..0x05007B */
        { 0x00613030u, 0x0016BFF2u, 0x00050098u }, /* 0x05007C..0x05009B */
        { 0x00613034u, 0x0016C018u, 0x000500B8u }, /* 0x05009C..0x0500BB */
        { 0x00613038u, 0x0016C038u, 0x000500D8u }, /* 0x0500BC..0x0500DB */
        { 0x0061303Cu, 0x0016C058u, 0x000500F8u }, /* 0x0500DC..0x0500FB */
        { 0x00613040u, 0x0016C078u, 0x00050118u }, /* 0x0500FC..0x05011B */
        { 0x00613044u, 0x0016C098u, 0x00050138u }, /* 0x05011C..0x05013B */
        { 0x00613048u, 0x0016C0BEu, 0x00050158u }, /* 0x05013C..0x05015B */
        { 0x0061304Cu, 0x0016C0D8u, 0x00050178u }  /* 0x05015C..0x05017B */
    };
    uint32_t i;
    int rc;

    for (i = 0u; i < sizeof(k_strips) / sizeof(k_strips[0]); i++) {
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0u);                        /* clr.w -(a7) */
        push_word(m, r, 0x0024u);                   /* move.w #$24, -(a7) */
        push_long(m, r, k_strips[i].dst);           /* pea.l dst.l */
        push_long(m, r, k_strips[i].src);           /* move.l #src, -(a7) */
        push_long(m, r, k_strips[i].ret_pc);        /* jsr $5430.l */
        if ((rc = Pb_005430(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x05017C rts */
    return 0;
}
