/* ROM 0x09B272: draw screen wipe sprites when 0x30FE(A5)==0, count down 0x28(A4), and start character transition anim on expiry. */
#include "pb_auto.h"

/* Helper matching Pb_09C780's sub_09A806 (not in pb_auto.h; already claimed in pb_09C780.c). */
static int helper_09A806(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int32_t idx = (int32_t)(int16_t)r->d[0];
    uint32_t ptr;
    uint16_t d2w, x, y;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->a[0]);

    ptr = rd32(m, (uint32_t)(0x0009A8E8 + idx * 4));
    d2w = (uint16_t)rd8(m, ptr);
    d2w = (uint16_t)((d2w << 1) + (uint16_t)idx);
    d2w = rd16(m, (uint32_t)(0x0009A8F4 + (int32_t)(int16_t)d2w * 2));
    y = rd16(m, (uint32_t)(0x0009A8E0 + idx * 4 + 2));
    x = (uint16_t)(rd16(m, (uint32_t)(0x0009A8E0 + idx * 4)) + d2w);
    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);

    r->d[2] = rd32(m, save_sp + 0u);
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_09B272(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t cnt;
    uint16_t d1w;
    int rc;

    if (rd8(m, a5 + 0x30FEu) == 0u) {              /* 0x09B272..0x09B276 tst.b $30fe(a5) ; bne.b $9b2a4 */
        push_long(m, r, 0x0009B27Cu);               /* 0x09B278 bsr.w $9b37c */
        if ((rc = Pb_09B37C(m, r)) < 0) {
            return rc;
        }
        push_word(m, r, 0x0004u);                   /* 0x09B27C move.w #$4, -(a7) */
        push_word(m, r, 0x01A4u);                   /* 0x09B280 move.w #$1a4, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09B284 move.w #$0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09B288 move.w #$0, -(a7) */
        push_word(m, r, 0x0030u);                   /* 0x09B28C move.w #$30, -(a7) */
        push_word(m, r, 0x0010u);                   /* 0x09B290 move.w #$10, -(a7) */
        push_long(m, r, 0x000202FCu);               /* 0x09B294 move.l #$202fc, -(a7) */
        push_long(m, r, 0x0009B2A0u);               /* 0x09B29A jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x09B2A0 lea.l $10(a7), a7 */
    }

    cnt = (uint16_t)(rd16(m, a4 + 0x28u) - 1u);     /* 0x09B2A4 subq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, cnt);
    if ((int16_t)cnt >= 0) {                        /* 0x09B2A8 bpl.b $9b26a */
        r->pc = 0x0009B26Au;
        return 0;
    }

    wr8(m, a5 - 0x03EEu, 0u);                       /* 0x09B2AA clr.b -$3ee(a5) */
    wr16(m, a5 - 0x03F6u, 2u);                      /* 0x09B2AE move.w #$2, -$3f6(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09B2B4 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009B2BEu);                   /* 0x09B2B8 jsr $9a806.l */
    if ((rc = helper_09A806(m, r)) < 0) {
        return rc;
    }
    wr16(m, a4 + 8u, (uint16_t)r->d[0]);            /* 0x09B2BE move.w d0, $8(a4) */
    d1w = (uint16_t)((uint16_t)r->d[1] + 0x0050u);  /* 0x09B2C2 addi.w #$50, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a4 + 0x0Cu, d1w);                       /* 0x09B2C6 move.w d1, $c(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09B2CA move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009B2D4u);                   /* 0x09B2CE jsr $9a83e.l */
    if ((rc = Pb_09A83E(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, a4);                            /* 0x09B2D4 move.l a4, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x09B2D6 move.l d0, -(a7) */
    push_long(m, r, 0x0009B2DEu);                   /* 0x09B2D8 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09B2DE addq.w #$8, a7 */
    wr32(m, r->a[6], 0x0009B2E8u);                  /* 0x09B2E0 move.l #$9b2e8, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x09B2E6 rts */
    r->a[7] += 4u;
    return 0;
}
