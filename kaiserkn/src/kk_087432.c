/* ROM 0x087432: compute clamped inverse sine value from angle D7.w via 0x02A182 into D0.w and D2.w. */
#include "kk_auto.h"

/* ROM 0x02A182: 1024-step sine lookup in D0.w (quarter-wave sine table at 0x02A1F8..0x02A3F8), sign-extended to D0.l. */
static int sKk_02A182(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0x03FFu);                  /* 0x02A182 andi.w #$3ff,d0 */
    uint16_t idx;
    uint32_t a0;
    int16_t val;

    if (d0w >= 0x0300u) {                                          /* 0x02A186..0x02A18A cmpi.w #$300,d0 ; bcc.b $2a1cc */
        idx = (uint16_t)(-(int16_t)(d0w & 0x00FFu));               /* 0x02A1CC..0x02A1D4 andi.w #$ff,d0 ; neg.w d0 */
        a0 = 0x0002A3F8u;                                          /* 0x02A1D0 lea.l $2a3f8(pc),a0 */
        val = (int16_t)(-rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x02A1D6..0x02A1DA move.w (a0,d0.w*2),d0 ; neg.w d0 */
    } else if (d0w >= 0x0200u) {                                   /* 0x02A18C..0x02A190 cmpi.w #$200,d0 ; bcc.b $2a1ba */
        idx = (uint16_t)(d0w & 0x00FFu);                           /* 0x02A1BA andi.w #$ff,d0 */
        a0 = 0x0002A1F8u;                                          /* 0x02A1BE lea.l $2a1f8(pc),a0 */
        val = (int16_t)(-rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x02A1C2..0x02A1C6 move.w (a0,d0.w*2),d0 ; neg.w d0 */
    } else if (d0w >= 0x0100u) {                                   /* 0x02A192..0x02A196 cmpi.w #$100,d0 ; bcc.b $2a1a8 */
        idx = (uint16_t)(-(int16_t)(d0w & 0x00FFu));               /* 0x02A1A8..0x02A1B0 andi.w #$ff,d0 ; neg.w d0 */
        a0 = 0x0002A3F8u;                                          /* 0x02A1AC lea.l $2a3f8(pc),a0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2)); /* 0x02A1B2 move.w (a0,d0.w*2),d0 */
    } else {
        idx = (uint16_t)(d0w & 0x00FFu);                           /* 0x02A198 andi.w #$ff,d0 */
        a0 = 0x0002A1F8u;                                          /* 0x02A19C lea.l $2a1f8(pc),a0 */
        val = (int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 2)); /* 0x02A1A0 move.w (a0,d0.w*2),d0 */
    }

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)val;                              /* 0x02A1A4/B6/C8/DC ext.l d0 */
    r->a[7] += 4u;                                                 /* 0x02A1A6/B8/CA/DE rts */
    return 0;
}

int Kk_087432(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                /* 0x087432 move.w d7,d0 */
    push_long(m, r, 0x0008743Au);                                  /* 0x087434 jsr $2a182.l */
    sKk_02A182(m, r);

    d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    d0w >>= 6;                                                     /* 0x08743A lsr.w #$6,d0 */
    d0w = (uint16_t)(-(int16_t)d0w);                               /* 0x08743C neg.w d0 */
    d0w = (uint16_t)(d0w + 0x0100u);                               /* 0x08743E addi.w #$100,d0 */
    if (d0w > 0x00FFu) {                                           /* 0x087442..0x087446 cmpi.w #$ff,d0 ; bls.b $8744c */
        d0w = 0x00FFu;                                             /* 0x087448 move.w #$ff,d0 */
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d0w);                              /* 0x08744C move.w d0,d2 */
    r->a[7] += 4u;                                                 /* 0x08744E rts */
    return 0;
}
