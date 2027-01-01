/* ROM 0x0AE492: update character voice/SFX and draw character animation frame and sub-effects for object A0 with palette/sprite index D2.w. */
#include "pb_auto.h"

static int call_0AE004(const f3mem_t *m, f3regs_t *r, uint32_t ret_addr)
{
    push_long(m, r, ret_addr);                      /* bsr.w $ae004 */
    push_long(m, r, 0x000AE008u);                   /* 0x0AE004 bsr.w $adf38 */
    if (Pb_0ADF38(m, r) < 0) {
        return -1;
    }
    return Pb_0AE008(m, r);                         /* 0x0AE008..0x0AE034 rts */
}

/* ROM 0x0AF15E: compute character base sprite coords (D0.w, D1.w), palette/tile (D2.w), and flip (D3.b) from character table 0x0AF594. */
static int pb_0AF15E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0 + 0x3Fu);                /* 0x0AF15E..0x0AF160 moveq #0,d3 ; move.b $3f(a0),d3 */
    uint32_t a2 = rd32(m, 0x000AF594u + (uint32_t)(uint16_t)ch * 4u); /* 0x0AF164 movea.l ($af594,pc,d3.w*4),a2 ; 0x0AF16A nop */
    uint16_t d0w, d1w, d2w;
    uint8_t d3b;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AF16C btst #$7,$41f83e ; 0x0AF174 bne.w $af19a */
        d3b = 1u;                                   /* 0x0AF178 move.b #$1, d3 */
        d2w = rd16(m, a2 + 4u);                     /* 0x0AF17C move.w $4(a2), d2 */
        d1w = rd16(m, a2 + 8u);                     /* 0x0AF180 move.w $8(a2), d1 */
        d0w = rd16(m, a2 + 0xAu);                   /* 0x0AF184 move.w $a(a2), d0 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AF188 cmpi.w #1,$41f76e ; 0x0AF190 bne.w $af202 */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AF194 addi.w #$48, d0 */
        }                                           /* 0x0AF198 bra.b $af202 */
    } else {
        int use_alt_pal = 0;
        d3b = 0u;                                   /* 0x0AF19A clr.b d3 */
        d2w = rd16(m, a2 + 6u);                     /* 0x0AF19C move.w $6(a2), d2 */
        if (rd8(m, 0x0040AFE5u) == 2u && rd8(m, 0x0040796Au) == 0u) { /* 0x0AF1A0..0x0AF1B0 */
            use_alt_pal = 1;
        } else if (rd16(m, 0x0041F76Cu) == 3u) {    /* 0x0AF1B2..0x0AF1BA */
            uint16_t st = rd16(m, 0x0041F772u);
            if (st == 0x1Au || st == 0x0Au) {       /* 0x0AF1BC..0x0AF1CE */
                if (rd8(m, 0x0041F87Cu) == 1u) {    /* 0x0AF1D0..0x0AF1D8 */
                    use_alt_pal = 1;
                }                                   /* 0x0AF1DA bra.b $af1ea */
            } else if (rd8(m, 0x0041F85Eu) == 1u) { /* 0x0AF1DC..0x0AF1E4 */
                use_alt_pal = 1;
            }
        }
        if (use_alt_pal) {
            d2w = rd16(m, a2 + 4u);                 /* 0x0AF1E6 move.w $4(a2), d2 */
        }
        d1w = rd16(m, a2 + 8u);                     /* 0x0AF1EA move.w $8(a2), d1 */
        d0w = rd16(m, a2 + 0xCu);                   /* 0x0AF1EE move.w $c(a2), d0 */
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0AF1F2..0x0AF1FA */
            d0w = (uint16_t)(d0w + 0x48u);          /* 0x0AF1FE addi.w #$48, d0 */
        }
    }

    if (ch == 8u) {                                 /* 0x0AF202 btst #7,$41f83e ; 0x0AF20A beq $af230 ; 0x0AF20E/0x0AF230 cmpi.b #8,$3f(a0) ; 0x0AF214/0x0AF236 bne $af2c2 */
        uint8_t s56 = rd8(m, a0 + 0x56u);
        uint8_t c6 = rd8(m, a0 + 6u);
        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {  /* 0x0AF202..0x0AF20A */
            if (s56 == 0x0Au && c6 >= 0x15u) {      /* 0x0AF218..0x0AF2BC */
                d2w = 0x014Au;                      /* 0x0AF2AC move.w #$14a, d2 */
            }
        } else {
            if (s56 == 9u) {                        /* 0x0AF23A..0x0AF240, 0x0AF29A..0x0AF2A2 */
                if (c6 >= 0x0Du) {
                    d0w = (uint16_t)(d0w + 0x20u);  /* 0x0AF2BE addi.w #$20, d0 */
                }
            } else if (s56 == 0x0Au) {              /* 0x0AF242..0x0AF248, 0x0AF2A4..0x0AF2B0 */
                if (c6 < 0x15u) {
                    d0w = (uint16_t)(d0w + 0x20u);  /* 0x0AF2BE addi.w #$20, d0 */
                } else {
                    d2w = 0x014Au;                  /* 0x0AF2AC move.w #$14a, d2 */
                }
            } else if (s56 == 3u) {                 /* 0x0AF24A..0x0AF250, 0x0AF286..0x0AF28E */
                if (c6 == 5u) {
                    d0w = (uint16_t)(d0w + 0x20u);  /* 0x0AF2BE */
                }
            } else if (s56 == 4u) {                 /* 0x0AF252..0x0AF258, 0x0AF290..0x0AF298 */
                if (c6 == 0x0Cu) {
                    d0w = (uint16_t)(d0w + 0x20u);  /* 0x0AF2BE */
                }
            } else if (s56 == 5u) {                 /* 0x0AF25A..0x0AF260, 0x0AF274..0x0AF284 */
                if (c6 == 4u || c6 == 9u) {
                    d0w = (uint16_t)(d0w + 0x20u);  /* 0x0AF2BE */
                }
            } else if (s56 == 8u) {                 /* 0x0AF262..0x0AF272 */
                if (c6 >= 2u) {
                    d0w = (uint16_t)(d0w + 0x20u);  /* 0x0AF2BE */
                }
            }
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = (uint32_t)d3b;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0AF2C2 rts */
    return 0;
}

/* Step the per-mode animation sequence table at *a1_io (shift 1 for 0x80/0x90, 2 for 0xA0..0xD0, 3 for 0xE0/0xF0). */
static int advance_anim_seq(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                            uint32_t *a1_io, uint32_t shift, uint8_t mode_tag,
                            uint32_t *entry_out)
{
    uint32_t base_a1 = *a1_io;
    uint32_t save_a1;

    for (;;) {
        uint16_t d1w;
        uint32_t p;
        uint8_t b;

        push_long(m, r, base_a1);                   /* 0x0AE65E/0x0AE738/0x0AE856/0x0AE950/0x0AEAA8/0x0AEB9A/0x0AECEA/0x0AEEA2 movem.l a1,-(a7) */
        save_a1 = r->a[7];
        d1w = (uint16_t)((uint16_t)rd8(m, a0 + 6u) << shift); /* 0x0AE662/0x0AE664/0x0AE668, 0x0AE73C..0x0AE742, 0x0AE85A..0x0AE860, 0x0AE954..0x0AE95A, 0x0AEAAC..0x0AEAB2, 0x0AEB9E..0x0AEBA4, 0x0AECEE..0x0AECF4, 0x0AEEA6..0x0AEEAC */
        p = base_a1 + (uint32_t)d1w;                /* 0x0AE66A/0x0AE744/0x0AE862/0x0AE95C/0x0AEAB4/0x0AEBA6/0x0AECF6/0x0AEEAE adda.w d1, a1 */
        b = rd8(m, p);

        if (b == 0xFFu) {                           /* 0x0AE66C/0x0AE670/0x0AE6EA, 0x0AE746..0x0AE7CC, 0x0AE864..0x0AE8EA, 0x0AE95E..0x0AE9E4, 0x0AEAB6..0x0AEB3C, 0x0AEBA8..0x0AEC2E, 0x0AECF8..0x0AEDCC, 0x0AEEB0..0x0AEF36 */
            wr8(m, a0, rd8(m, a0) | 0x04u);         /* 0x0AE6EA bset #2, (a0) */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE6EE clr.b $7(a0) */
            wr8(m, a0 + 6u, 0u);                    /* 0x0AE6F2 clr.b $6(a0) */
            if (mode_tag == 0x80u && rd8(m, a0 + 0x3Fu) == 7u && rd8(m, a0 + 0x56u) == 6u) {
                wr8(m, a0 + 6u, 5u);                /* 0x0AE6F6..0x0AE706 */
            } else if (mode_tag == 0xF0u && rd8(m, a0 + 0x3Fu) == 4u && rd8(m, a0 + 0x56u) == 6u) {
                wr8(m, a0 + 6u, 0x13u);             /* 0x0AEF3A..0x0AEF4A */
            }
            base_a1 = rd32(m, save_a1);             /* 0x0AE70C/0x0AE7D0/0x0AE8EE/0x0AE9E8/0x0AEB40/0x0AEC32/0x0AEDD0/0x0AEF50 movem.l (a7)+, a1 */
            r->a[7] += 4u;
            d1w = (uint16_t)((uint16_t)rd8(m, a0 + 6u) << shift); /* 0x0AE710..0x0AE716, 0x0AE7D4..0x0AE7DA, 0x0AE8F2..0x0AE8F8, 0x0AE9EC..0x0AE9F2, 0x0AEB44..0x0AEB4A, 0x0AEC36..0x0AEC3C, 0x0AEDD4..0x0AEDDA, 0x0AEF54..0x0AEF5A */
            r->d[1] = (uint32_t)d1w;
            *entry_out = base_a1 + r->d[1];         /* 0x0AE718/0x0AE7DC/0x0AE8FA/0x0AE9F4/0x0AEB4C/0x0AEC3E/0x0AEDDC/0x0AEF5C adda.w d1, a1 */
            *a1_io = base_a1;
            return 0;
        } else if (b == 0xFEu) {                    /* 0x0AE674/0x0AE678/0x0AE6B2..0x0AE6B6, 0x0AE74E..0x0AE790, 0x0AE86C..0x0AE8AE, 0x0AE966..0x0AE9A8, 0x0AEABE..0x0AEB00, 0x0AEBB0..0x0AEBF2, 0x0AED00..0x0AED44, 0x0AEEB8..0x0AEEFA */
            wr8(m, a0, rd8(m, a0) | 0x04u);         /* 0x0AE6B2 bset #2, (a0); leaves save_a1 on stack -> 0x0AE582 */
            r->d[1] = (uint32_t)d1w;
            r->a[1] = p;
            return 1;
        } else if (b == 0xFDu) {                    /* 0x0AE67C/0x0AE680/0x0AE6BA..0x0AE6D0, 0x0AE756..0x0AE7AA, 0x0AE874..0x0AE8C8, 0x0AE96E..0x0AE9C2, 0x0AEAC6..0x0AEB1A, 0x0AEBB8..0x0AEC0C, 0x0AED08..0x0AED5E, 0x0AEEC0..0x0AEF14 */
            base_a1 = rd32(m, save_a1);             /* 0x0AE6BA movem.l (a7)+, a1 */
            r->a[7] += 4u;
            d1w = (uint16_t)(rd8(m, a0 + 6u) - 1u); /* 0x0AE6BE..0x0AE6C4 */
            d1w = (uint16_t)(d1w << shift);         /* 0x0AE6C8 lsl.w #shift, d1 */
            wr8(m, a0, rd8(m, a0) | 0x04u);         /* 0x0AE6CC bset #2, (a0) */
            r->d[1] = (uint32_t)d1w;
            *entry_out = base_a1 + (uint32_t)(int32_t)(int16_t)d1w; /* 0x0AE6CA adda.w d1, a1 */
            *a1_io = base_a1;
            return 2;
        } else if (b >= 0x80u) {                    /* 0x0AE684/0x0AE688/0x0AE6A0..0x0AE6AE, 0x0AE75E..0x0AE788, 0x0AE87C..0x0AE8A6, 0x0AE976..0x0AE9A0, 0x0AEACE..0x0AEAF8, 0x0AEBC0..0x0AEBEA, 0x0AED10..0x0AED3C, 0x0AEEC8..0x0AEEF2 */
            wr8(m, a0, rd8(m, a0) | 0x04u);         /* 0x0AE6A0 bset #2, (a0) */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) - (b & 0x0Fu))); /* 0x0AE6A4..0x0AE6AA */
            base_a1 = rd32(m, save_a1);             /* 0x0AE6DE movem.l (a7)+, a1 */
            r->a[7] += 4u;
        } else {                                    /* 0x0AE68C..0x0AE69E / 0x0AE766..0x0AE778 / 0x0AE884..0x0AE896 / 0x0AE97E..0x0AE990 / 0x0AEAD6..0x0AEAE8 / 0x0AEBC8..0x0AEBDA / 0x0AED18..0x0AED2A / 0x0AEED0..0x0AEEE2 */
            uint8_t dur = rd8(m, p + 1u);           /* 0x0AE68C move.b $1(a1), d1 */
            uint8_t cur7 = rd8(m, a0 + 7u);
            if (dur <= cur7) {                      /* 0x0AE690 cmp.b $7(a0),d1 ; 0x0AE694 beq $ae6d4 ; 0x0AE696 bcs $ae6d4 */
                uint8_t next6 = (uint8_t)(rd8(m, a0 + 6u) + 1u);
                wr8(m, a0 + 7u, 0u);                /* 0x0AE6D4 clr.b $7(a0) */
                wr8(m, a0 + 6u, next6);             /* 0x0AE6D8 addi.b #1, $6(a0) */
                if (mode_tag == 0xE0u &&
                    rd8(m, a0 + 0x3Fu) == 5u &&
                    (rd8(m, 0x0041F841u) & 0x01u) == 0u &&
                    next6 < 2u &&
                    rd8(m, a0 + 0x56u) >= 2u &&
                    rd8(m, a0 + 0x56u) < 5u) {     /* 0x0AED6C..0x0AEDB4 */
                    wr8(m, 0x0041F86Bu, (uint8_t)(rd8(m, a0 + 0x56u) - 2u));
                    wr8(m, 0x0041F841u, rd8(m, 0x0041F841u) | 0x01u);
                    wr8(m, a0 + 0xC8u, 0u);
                    wr8(m, a0 + 0xC9u, 0u);
                    wr8(m, a0 + 0xCAu, 0u);
                }
                base_a1 = rd32(m, save_a1);         /* 0x0AE6DE movem.l (a7)+, a1 ; 0x0AE6E2 movem.l a1,-(a7) ; 0x0AE6E6 bra $ae662 */
                r->a[7] += 4u;
            } else {
                wr8(m, a0 + 7u, (uint8_t)(cur7 + 1u)); /* 0x0AE698 addi.b #1, $7(a0) ; 0x0AE69E bra $ae70c */
                base_a1 = rd32(m, save_a1);         /* 0x0AE70C movem.l (a7)+, a1 */
                r->a[7] += 4u;
                d1w = (uint16_t)((uint16_t)rd8(m, a0 + 6u) << shift); /* 0x0AE710 moveq #0,d1 ; 0x0AE712 move.b $6(a0),d1 ; 0x0AE716 lsl.w #shift,d1 */
                r->d[1] = (uint32_t)d1w;
                *entry_out = base_a1 + r->d[1];     /* 0x0AE718 adda.w d1, a1 */
                *a1_io = base_a1;
                return 0;
            }
        }
    }
}

/* Check facing/player-side alternate palette condition (0x0AF040..0x0AF084, 0x0AF0D2..0x0AF11E). */
static int check_char_alt_cond(const f3mem_t *m)
{
    if (rd16(m, 0x0041F76Cu) != 3u) {               /* 0x0AF040/0x0AF0D2 */
        return 1;
    }
    {
        uint16_t st = rd16(m, 0x0041F772u);
        if (st == 0x1Au || st == 0x0Au) {           /* 0x0AF04A..0x0AF05C / 0x0AF0DC..0x0AF0EE */
            return (rd8(m, 0x0041F87Cu) == 1u) ? 0 : 1; /* 0x0AF05E..0x0AF068 */
        }
    }
    if (rd8(m, 0x0040AFE5u) == 2u) {                /* 0x0AF06A/0x0AF0FC */
        if (rd8(m, 0x0040796Au) == 0u) {            /* 0x0AF074/0x0AF106 */
            return 0;
        }
    }
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0AF07C/0x0AF10E */
        return 0;
    }
    return 1;
}

/* 0x0AE7FC..0x0AE852, 0x0AEA52..0x0AEAA0, 0x0AEC98..0x0AECE6, 0x0AF010..0x0AF15A */
static int draw_multipart_loop(const f3mem_t *m, f3regs_t *r, uint32_t a0,
                               uint32_t a2, uint16_t d4w, uint8_t mode_tag,
                               uint32_t ret_004, int seg_entry)
{
    uint16_t d5w = (seg_entry != 0) ? (uint16_t)r->d[5] : 0u; /* 0x0AE7FC/0x0AEA52/0x0AEC98/0x0AF010 clr.w d5 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint8_t d3b = (uint8_t)r->d[3];
    uint32_t a1 = r->a[1];

    if (seg_entry == 1) {
        goto L_d5_check;
    }
    if (seg_entry == 2) {
        goto L_f7d4_check;
    }

    if (mode_tag == 0xF0u &&
        rd8(m, a0 + 0x3Fu) == 4u &&
        rd8(m, a0 + 0x56u) == 6u &&
        rd8(m, a0 + 6u) >= 0x13u) {                 /* 0x0AF012..0x0AF08E */
        wr16(m, 0x0041F7D4u, 0x0138u);              /* 0x0AF02A */
        d2w = 0x013Bu;                              /* 0x0AF032 */
        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u && check_char_alt_cond(m)) { /* 0x0AF036..0x0AF084 */
            wr16(m, 0x0041F7D4u, 0x0139u);          /* 0x0AF086 */
            d2w = 0x013Cu;                          /* 0x0AF08E */
        }
    }

    for (;;) {
        uint32_t sp_save = r->a[7] - 24u;           /* 0x0AE806/0x0AEA54/0x0AEC9A/0x0AF092 movem.l d0-d4/a2,-(a7) */

        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        r->a[1] = a1;
        r->a[2] = a2;

        r->a[7] = sp_save;
        wr32(m, sp_save + 0u, r->d[0]);
        wr32(m, sp_save + 4u, r->d[1]);
        wr32(m, sp_save + 8u, r->d[2]);
        wr32(m, sp_save + 12u, r->d[3]);
        wr32(m, sp_save + 16u, r->d[4]);
        wr32(m, sp_save + 20u, a2);

        if (0) {
L_d5_check:
            sp_save = r->a[7];
        }
        if ((uint8_t)d5w >= 2u) {                   /* 0x0AE80A..0x0AE810, 0x0AEA58..0x0AEA60, 0x0AEC9E..0x0AECA6, 0x0AF096..0x0AF09E */
            r->d[3] &= 0xFFFFFF00u;                 /* clr.b d3 */
        } else if (mode_tag == 0xF0u) {             /* 0x0AF0A0..0x0AF0A2 eor.b d5,d3 ; andi.b #1,d3 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] ^ (uint8_t)d5w) & 1u);
        } else {                                    /* 0x0AE814/0x0AEA62/0x0AECA8 add.b d5,d3 ; andi.b #1,d3 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] + (uint8_t)d5w) & 1u);
        }

        if (call_0AE004(m, r, ret_004) < 0) {       /* 0x0AE81A/0x0AEA68/0x0AECAE/0x0AF0A6 bsr.w $ae004 */
            return -1;
        }

        r->d[0] = rd32(m, sp_save + 0u);            /* 0x0AE81E/0x0AEA6C/0x0AECB2/0x0AF0AA movem.l (a7)+,d0-d4/a2 */
        r->d[1] = rd32(m, sp_save + 4u);
        r->d[2] = rd32(m, sp_save + 8u);
        r->d[3] = rd32(m, sp_save + 12u);
        r->d[4] = rd32(m, sp_save + 16u);
        a2 = rd32(m, sp_save + 20u);
        r->a[7] = sp_save + 24u;
        d0w = (uint16_t)r->d[0];
        d1w = (uint16_t)r->d[1];
        d2w = (uint16_t)r->d[2];
        d3b = (uint8_t)r->d[3];

        if (d4w == 0u) {                            /* 0x0AE822..0x0AE824/0x0AEA70..0x0AEA72/0x0AECB6..0x0AECB8/0x0AF0AE..0x0AF0B0 tst.w d4 ; beq.w $ae586 */
            break;
        }
        d4w = (uint16_t)(d4w - 1u);                 /* 0x0AE828/0x0AEA76/0x0AECBC/0x0AF0B4 subi.w #1, d4 */

        if (mode_tag == 0xF0u &&
            rd8(m, a0 + 0x3Fu) == 6u &&
            rd8(m, a0 + 0x56u) == 9u &&
            (rd8(m, 0x0041F83Eu) & 0x80u) != 0u) { /* 0x0AF0B8..0x0AF122 */
            d2w = check_char_alt_cond(m) ? 0x0135u : 0x0133u; /* 0x0AF118/0x0AF11E */
        }

        if (d3b != 0u) {                            /* 0x0AE82C..0x0AE83A/0x0AEA7A..0x0AEA88/0x0AECC0..0x0AECCE/0x0AF132..0x0AF140 */
            a2 += 2u;
            d0w = (uint16_t)(d0w + rd16(m, a2));
            a2 += 2u;
        } else {
            d0w = (uint16_t)(d0w + rd16(m, a2));
            a2 += 4u;
        }

L_f7d4_check:
        if (rd16(m, 0x0041F7D4u) != 0u) {           /* 0x0AE83E/0x0AEA8C/0x0AECD2/0x0AF122 */
            d2w = rd16(m, 0x0041F7D4u);             /* 0x0AE846/0x0AEA94/0x0AECDA/0x0AF12C */
        }
        d1w = (uint16_t)(d1w + rd16(m, a2));        /* 0x0AE84C/0x0AEA9A/0x0AECE0/0x0AF144 add.w (a2)+, d1 */
        a2 += 2u;
        d5w = rd16(m, a2);                          /* 0x0AE84E/0x0AEA9C/0x0AECE2/0x0AF146 move.w (a2)+, d5 */
        a2 += 2u;

        if (mode_tag == 0xF0u && d5w >= 0x10u) {    /* 0x0AF148..0x0AF156 */
            wr16(m, 0x0041F7D4u, d5w);              /* 0x0AF14E move.w d5, $41f7d4.l */
            d2w = d5w;                              /* 0x0AF154 move.w d5, d2 */
            d5w = 0u;                               /* 0x0AF156 clr.w d5 */
        }
        a1 = rd32(m, a2);                           /* 0x0AE850/0x0AEA9E/0x0AECE4/0x0AF158 movea.l (a2)+, a1 */
        a2 += 4u;                                   /* 0x0AE852/0x0AEAA0/0x0AECE6/0x0AF15A bra */
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[1] = a1;
    r->a[2] = a2;
    return 0;
}

int Pb_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t save_d01;
    uint16_t d2w;
    uint32_t a1, a2;
    uint8_t d0b, d1b;
    uint32_t shift = 0u;
    int is_multi = 0;
    uint32_t entry = 0u;
    int seg_exit = 0;

    /* Mid-routine entries for branches the game never reaches (dead/impossible paths tested via MODE=seg). */
    switch (r->pc) {
    case 0x000AE4E4u:
        seg_exit = 1;
        a1 = r->a[1];
        a2 = r->a[2];
        d2w = 0xFFFFu;
        goto L_0AE4E4;
    case 0x000AE4EEu:
        seg_exit = 1;
        a1 = r->a[1];
        a2 = r->a[2];
        goto L_0AE4EE;
    case 0x000AE6B2u:
    case 0x000AE78Cu:
    case 0x000AE8AAu:
    case 0x000AE9A4u:
    case 0x000AEAFCu:
    case 0x000AEBEEu:
    case 0x000AED40u:
    case 0x000AEEF6u:
        seg_exit = 1;
        wr8(m, a0, rd8(m, a0) | 0x04u);             /* 0x0AE6B2/0x0AE78C/0x0AE8AA/0x0AE9A4/0x0AEAFC/0x0AEBEE/0x0AED40/0x0AEEF6 bset #2, (a0) */
        r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0AE582 move.w #$ffff, d2 */
        goto finish_overlay;
    case 0x000AE80Au:
        seg_exit = 1;
        if (draw_multipart_loop(m, r, a0, r->a[2], (uint16_t)r->d[4], 0x90u, 0x000AE81Eu, 1) < 0) return -1;
        goto finish_overlay;
    case 0x000AE83Eu:
        seg_exit = 1;
        if (draw_multipart_loop(m, r, a0, r->a[2], (uint16_t)r->d[4], 0x90u, 0x000AE81Eu, 2) < 0) return -1;
        goto finish_overlay;
    case 0x000AEA58u:
        seg_exit = 1;
        if (draw_multipart_loop(m, r, a0, r->a[2], (uint16_t)r->d[4], 0xB0u, 0x000AEA6Cu, 1) < 0) return -1;
        goto finish_overlay;
    case 0x000AEA8Cu:
        seg_exit = 1;
        if (draw_multipart_loop(m, r, a0, r->a[2], (uint16_t)r->d[4], 0xB0u, 0x000AEA6Cu, 2) < 0) return -1;
        goto finish_overlay;
    case 0x000AEB4Eu:
        seg_exit = 1;
        d1b = 0xC0u;
        is_multi = 0;
        entry = r->a[1];
        a2 = r->a[2];
        goto L_post_seq_flags;
    case 0x000AEC40u:
        seg_exit = 1;
        d1b = 0xD0u;
        is_multi = 1;
        entry = r->a[1];
        a2 = r->a[2];
        goto L_post_seq_flags;
    case 0x000AEDDEu:
        seg_exit = 1;
        d1b = 0xE0u;
        is_multi = 0;
        entry = r->a[1];
        a2 = r->a[2];
        goto L_post_seq_flags;
    case 0x000AEF5Eu:
        seg_exit = 1;
        d1b = 0xF0u;
        is_multi = 1;
        entry = r->a[1];
        a2 = r->a[2];
        goto L_post_seq_flags;
    case 0x000AEEA2u:
        seg_exit = 1;
        d1b = 0xF0u;
        shift = 3u;
        is_multi = 1;
        a1 = r->a[1];
        a2 = r->a[2];
        goto L_advance_seq;
    default:
        break;
    }

    r->a[7] -= 16u;                                 /* 0x0AE492 movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    push_long(m, r, 0x000AE49Au);                   /* 0x0AE496 bsr.w $ae15c */
    if (Pb_0AE15C(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE49A movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    a0 = rd32(m, r->a[7] + 12u);
    r->a[0] = a0;
    r->a[7] += 16u;

    r->a[7] -= 8u;                                  /* 0x0AE49E movem.l d0-d1, -(a7) */
    save_d01 = r->a[7];
    wr32(m, save_d01 + 0u, r->d[0]);
    wr32(m, save_d01 + 4u, r->d[1]);

    d2w = (uint16_t)r->d[2];
    for (;;) {                                      /* 0x0AE4A2..0x0AE4D0 */
        uint8_t idx;
        wr8(m, a0, rd8(m, a0) & ~0x04u);            /* 0x0AE4A2 bclr.b #$2, (a0) */
        idx = rd8(m, a0 + 0x3Fu);                   /* 0x0AE4A6 moveq #0, d3 ; 0x0AE4A8 move.b $3f(a0), d3 */
        a2 = rd32(m, 0x000AF594u + (uint32_t)idx * 4u); /* 0x0AE4AC movea.l ($af594,pc,d3.w*4), a2 ; 0x0AE4B2 nop */
        a2 = rd32(m, a2);                           /* 0x0AE4B4 movea.l (a2), a2 */
        r->d[3] = (uint32_t)rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0AE4B6 moveq #0, d3 ; 0x0AE4B8 move.b (a2,d2.w),d3 */
        if (r->d[3] != 0xFFu) {                     /* 0x0AE4BC cmpi.b #$ff,d3 ; 0x0AE4C0 bne $ae4d2 */
            break;
        }
        wr8(m, a0 + 0x56u, 0u);                     /* 0x0AE4C2 clr.b $56(a0) */
        d2w = 0u;                                   /* 0x0AE4C6 clr.w d2 */
        wr8(m, a0 + 7u, 0u);                        /* 0x0AE4C8 clr.b $7(a0) */
        wr8(m, a0 + 6u, 0u);                        /* 0x0AE4CC clr.b $6(a0) ; 0x0AE4D0 bra.b $ae4a2 */
    }

    a1 = rd32(m, 0x000C80DCu + (uint32_t)(uint16_t)r->d[3] * 4u); /* 0x0AE4D2 lea $c80dc,a1 ; 0x0AE4D8 movea.l (a1,d3.w*4),a1 */
    d2w = rd16(m, a1);                              /* 0x0AE4DC move.w (a1)+, d2 */
    a1 += 2u;
L_0AE4E4:
    if (d2w == 0xFFFFu) {                           /* 0x0AE4DE cmpi.w #$ffff, d2 ; 0x0AE4E2 bne.b $ae4ee */
        d2w = (uint16_t)(rd8(m, a0 + 2u) - 1u);     /* 0x0AE4E4..0x0AE4EA */
        r->d[2] = (uint32_t)d2w;
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

L_0AE4EE:
    d0b = rd8(m, a1++);                             /* 0x0AE4EE move.b (a1)+, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->a[1] = a1;
    r->a[2] = a2;

    if (d0b == 0u) {                                /* 0x0AE4F0 beq.w $ae582 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0AE582 move.w #$ffff, d2 */
        goto finish_overlay;
    }

    d1b = rd8(m, a1++);                             /* 0x0AE4F4 move.b (a1)+, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->a[1] = a1;

    if (d1b == 0x80u || d1b == 0x90u || d1b == 0xA0u || d1b == 0xB0u ||
        d1b == 0xC0u || d1b == 0xD0u || d1b == 0xE0u || d1b == 0xF0u) { /* 0x0AE4F6 beq.b $ae548 ; 0x0AE4F8/0x0AE4FC cmpi.b #$80,d1/beq $ae590 ; 0x0AE500..0x0AE534 */
        int rc;
        shift = (d1b <= 0x90u) ? 1u : (d1b <= 0xD0u) ? 2u : 3u;
        is_multi = (d1b == 0x90u || d1b == 0xB0u || d1b == 0xD0u || d1b == 0xF0u);
        entry = 0u;

        if (d1b == 0x80u &&                         /* 0x0AE590 cmpi.b #$7,$3f(a0) ; 0x0AE596 bne $ae65c */
            rd8(m, a0 + 0x3Fu) == 7u &&
            rd8(m, a0 + 0x56u) >= 2u &&             /* 0x0AE59A..0x0AE5A0 */
            rd8(m, a0 + 0x56u) < 5u &&              /* 0x0AE5A4..0x0AE5AA */
            rd8(m, a0 + 6u) >= 7u) {                /* 0x0AE5AE..0x0AE658 */
            uint32_t sp_ext = r->a[7] - 20u;        /* 0x0AE5B8 movem.l d0-d3/a1, -(a7) */
            uint32_t ca = rd32(m, 0x000AF594u + 7u * 4u); /* 0x0AE5C0..0x0AE5CC */
            uint16_t ex_d1 = (uint16_t)(rd16(m, ca + 8u) - 0x0010u); /* 0x0AE5D0, 0x0AE5E6 */
            uint16_t ex_d0 = (uint16_t)(((rd8(m, 0x0041F83Eu) & 0x80u) ? rd16(m, ca + 0xCu) : rd16(m, ca + 0xAu)) - 0x0018u); /* 0x0AE5D4..0x0AE5EA */
            uint32_t ex_a1 = ((rd8(m, a0 + 6u) & 1u) != 0u) ? 0x0002082Cu : 0x00020852u; /* 0x0AE5EE..0x0AE5FC */
            uint32_t sp_sub;

            if (rd16(m, 0x0041F76Eu) == 1u) {       /* 0x0AE602..0x0AE60C */
                ex_d0 = (uint16_t)(ex_d0 + 0x0048u);
            }
            r->a[7] = sp_ext;
            wr32(m, sp_ext + 0u, r->d[0]);
            wr32(m, sp_ext + 4u, r->d[1]);
            wr32(m, sp_ext + 8u, r->d[2]);
            wr32(m, sp_ext + 12u, r->d[3]);
            wr32(m, sp_ext + 16u, a1);

            r->d[0] = (uint32_t)ex_d0;              /* 0x0AE5C6 moveq #0,d0 + 0x0AE5D4..0x0AE60C */
            r->d[1] = set_word(r->d[1], ex_d1);
            r->d[2] = set_word(r->d[2], 0x0142u);   /* 0x0AE5BC */
            r->d[3] = r->d[3] & 0xFFFFFF00u;        /* 0x0AE610 move.b #0, d3 */
            r->a[1] = ex_a1;

            sp_sub = r->a[7] - 12u;                 /* 0x0AE614 movem.l d0-d2, -(a7) */
            r->a[7] = sp_sub;
            wr32(m, sp_sub + 0u, r->d[0]);
            wr32(m, sp_sub + 4u, r->d[1]);
            wr32(m, sp_sub + 8u, r->d[2]);
            if (call_0AE004(m, r, 0x000AE61Cu) < 0) return -1; /* 0x0AE618 bsr.w $ae004 */
            r->d[0] = rd32(m, sp_sub + 0u);         /* 0x0AE61C movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, sp_sub + 4u);
            r->d[2] = rd32(m, sp_sub + 8u);
            r->a[7] = sp_sub + 12u;

            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x30u)); /* 0x0AE620 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | 1u; /* 0x0AE624 */
            sp_sub = r->a[7] - 12u;                 /* 0x0AE628 movem.l d0-d2, -(a7) */
            r->a[7] = sp_sub;
            wr32(m, sp_sub + 0u, r->d[0]);
            wr32(m, sp_sub + 4u, r->d[1]);
            wr32(m, sp_sub + 8u, r->d[2]);
            if (call_0AE004(m, r, 0x000AE630u) < 0) return -1; /* 0x0AE62C bsr.w $ae004 */
            r->d[0] = rd32(m, sp_sub + 0u);         /* 0x0AE630 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, sp_sub + 4u);
            r->d[2] = rd32(m, sp_sub + 8u);
            r->a[7] = sp_sub + 12u;

            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x30u)); /* 0x0AE634 */
            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x30u)); /* 0x0AE638 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | 2u; /* 0x0AE63C */
            sp_sub = r->a[7] - 12u;                 /* 0x0AE640 movem.l d0-d2, -(a7) */
            r->a[7] = sp_sub;
            wr32(m, sp_sub + 0u, r->d[0]);
            wr32(m, sp_sub + 4u, r->d[1]);
            wr32(m, sp_sub + 8u, r->d[2]);
            if (call_0AE004(m, r, 0x000AE648u) < 0) return -1; /* 0x0AE644 bsr.w $ae004 */
            r->d[0] = rd32(m, sp_sub + 0u);         /* 0x0AE648 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, sp_sub + 4u);
            r->d[2] = rd32(m, sp_sub + 8u);
            r->a[7] = sp_sub + 12u;

            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x30u)); /* 0x0AE64C */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | 3u; /* 0x0AE650 */
            if (call_0AE004(m, r, 0x000AE658u) < 0) return -1; /* 0x0AE654 bsr.w $ae004 */

            r->d[0] = rd32(m, sp_ext + 0u);         /* 0x0AE658 movem.l (a7)+, d0-d3/a1 */
            r->d[1] = rd32(m, sp_ext + 4u);
            r->d[2] = rd32(m, sp_ext + 8u);
            r->d[3] = rd32(m, sp_ext + 12u);
            a1 = rd32(m, sp_ext + 16u);
            r->a[7] = sp_ext + 20u;
        }

        if (d1b == 0xC0u) {                         /* 0x0AEAA2 bsr.w $af2c4 */
            push_long(m, r, 0x000AEAA6u);
            if (Pb_0AF2C4(m, r) < 0) {
                return -1;
            }
        }

        a2 = rd32(m, a1);                           /* 0x0AE65C/0x0AE736/0x0AE854/0x0AE94E/0x0AEAA6/0x0AEB98/0x0AECE8/0x0AEEA0 movea.l (a1)+, a2 */
        a1 += 4u;
        r->a[1] = a1;
        r->a[2] = a2;

L_advance_seq:
        rc = advance_anim_seq(m, r, a0, &a1, shift, d1b, &entry);
        if (rc == 1) {                              /* 0xFE -> 0x0AE582 */
            r->d[2] = set_word(r->d[2], 0xFFFFu);
            goto finish_overlay;
        }

L_post_seq_flags:
        if (d1b == 0xA0u || d1b == 0xB0u) {         /* 0x0AE8FC..0x0AE90E / 0x0AE9F6..0x0AEA08 */
            wr16(m, 0x0041F7CAu, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 2u));
            wr16(m, 0x0041F7CCu, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 3u));
        } else if (d1b == 0xC0u || d1b == 0xD0u) {  /* 0x0AEB4E..0x0AEB68 / 0x0AEC40..0x0AEC5A */
            uint8_t fl = 0u;
            if (rd8(m, entry + 2u) != 0u) fl = (uint8_t)(fl + 1u);
            if (rd8(m, entry + 3u) != 0u) fl = (uint8_t)(fl + 2u);
            wr8(m, 0x0041F7CEu, fl);
        } else if (d1b == 0xE0u || d1b == 0xF0u) {  /* 0x0AEDDE..0x0AEE2A / 0x0AEF5E..0x0AEFAA */
            uint8_t fl = 0u;
            wr16(m, 0x0041F7CAu, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 2u));
            wr16(m, 0x0041F7CCu, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 3u));
            if (rd8(m, entry + 4u) != 0u) fl = (uint8_t)(fl + 1u);
            if (rd8(m, entry + 5u) != 0u) fl = (uint8_t)(fl + 2u);
            wr8(m, 0x0041F7CEu, fl);
            wr16(m, 0x0041F7D0u, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 6u));
            wr16(m, 0x0041F7D2u, (uint16_t)(int16_t)(int8_t)rd8(m, entry + 7u));
        }

        if (!is_multi) {
            uint32_t sp_idx = (uint32_t)rd8(m, entry); /* 0x0AE71A moveq #0,d0 ; 0x0AE71C move.b (a1),d0 (also 0x0AE914..0x0AE916/0x0AEB70..0x0AEB72/0x0AEE30..0x0AEE32) */
            uint32_t ret_15e = (d1b == 0x80u) ? 0x000AE726u
                             : (d1b == 0xA0u) ? 0x000AE920u
                             : (d1b == 0xC0u) ? 0x000AEB7Cu
                                              : 0x000AEE3Cu;
            uint32_t ret_004 = (d1b == 0x80u) ? 0x000AE732u
                             : (d1b == 0xA0u) ? 0x000AE94Au
                             : (d1b == 0xC0u) ? 0x000AEB90u
                                              : 0x000AEE9Cu;
            r->a[1] = rd32(m, a2 + sp_idx * 4u);    /* 0x0AE71E/0x0AE918/0x0AEB74/0x0AEE34 movea.l (a2,d0.w*4), a1 */
            r->d[0] = sp_idx;
            push_long(m, r, ret_15e);               /* 0x0AE722/0x0AE91C/0x0AEB78/0x0AEE38 bsr.w $af15e */
            if (pb_0AF15E(m, r) < 0) return -1;

            if (d1b == 0xA0u || d1b == 0xE0u) {     /* 0x0AE920..0x0AE93E / 0x0AEE3C..0x0AEE8E */
                uint16_t dx = rd16(m, 0x0041F7CAu);
                uint16_t dy = rd16(m, 0x0041F7CCu);
                uint16_t nx = (rd8(m, 0x0041F83Eu) & 0x80u) ? (uint16_t)(r->d[0] + dx) : (uint16_t)(r->d[0] - dx);
                uint16_t ny = (uint16_t)(r->d[1] + dy);
                if (d1b == 0xE0u) {                 /* 0x0AEE5A..0x0AEE8E */
                    uint16_t ox = rd16(m, 0x0041F7D0u);
                    nx = (uint16_t)(nx + ox);
                    ny = (uint16_t)(ny + rd16(m, 0x0041F7D2u));
                    wr8(m, 0x0041F841u, rd8(m, 0x0041F841u) & ~0x10u); /* 0x0AEE66 */
                    if (rd8(m, a0 + 0x3Fu) == 5u && ox == 0xFFF8u) {    /* 0x0AEE6E..0x0AEE80 */
                        wr8(m, 0x0041F841u, rd8(m, 0x0041F841u) | 0x10u);
                    }
                    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] ^ rd8(m, 0x0041F7CEu)) & 0xFFu); /* 0x0AEE88..0x0AEE8E */
                    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x0041F7CEu);
                }
                r->d[0] = set_word(r->d[0], nx);
                r->d[1] = set_word(r->d[1], ny);
            } else if (d1b == 0xC0u) {              /* 0x0AEB7C..0x0AEB82 */
                uint8_t fl = rd8(m, 0x0041F7CEu);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | fl;
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] ^ fl) & 0xFFu);
            }

            wr16(m, a0 + 0xC0u, (uint16_t)r->d[0]);  /* 0x0AE726/0x0AE93E/0x0AEB84/0x0AEE90 move.w d0, $c0(a0) */
            wr16(m, a0 + 0xC2u, (uint16_t)r->d[1]);  /* 0x0AE72A/0x0AE942/0x0AEB88/0x0AEE94 move.w d1, $c2(a0) */
            if (call_0AE004(m, r, ret_004) < 0) return -1; /* 0x0AE72E/0x0AE946/0x0AEB8C/0x0AEE98 bsr.w $ae004 ; 0x0AE732/0x0AE94A/0x0AEE9C bra.w $ae586 */

            if (d1b == 0xC0u) {                     /* 0x0AEB90 bsr.w $af3c8 ; 0x0AEB94 bra.w $ae586 */
                push_long(m, r, 0x000AEB94u);
                if (Pb_0AF3C8(m, r) < 0) return -1;
            }
        } else {                                    /* 0x0AE7DE..0x0AE852 / 0x0AEA0E..0x0AEAA0 / 0x0AEC62..0x0AECE6 / 0x0AEFB0..0x0AF15A */
            uint32_t sp_idx = (uint32_t)rd8(m, entry);
            uint32_t tbl = rd32(m, a2 + sp_idx * 4u);
            uint16_t d4w = rd16(m, tbl);            /* move.w (a2)+, d4 */
            uint32_t ret_15e = (d1b == 0x90u) ? 0x000AE7F8u
                             : (d1b == 0xB0u) ? 0x000AEA28u
                             : (d1b == 0xD0u) ? 0x000AEC7Cu
                                              : 0x000AEFCAu;
            uint32_t ret_004 = (d1b == 0x90u) ? 0x000AE81Eu
                             : (d1b == 0xB0u) ? 0x000AEA6Cu
                             : (d1b == 0xD0u) ? 0x000AECB2u
                                              : 0x000AF0AAu;
            wr16(m, 0x0041F7D4u, rd16(m, tbl + 2u)); /* move.w (a2)+, $41f7d4.l */
            a1 = rd32(m, tbl + 4u);                 /* movea.l (a2)+, a1 */
            a2 = tbl + 8u;

            push_long(m, r, a2);                    /* movem.l a2, -(a7) */
            r->d[0] = sp_idx;
            r->d[4] = set_word(r->d[4], d4w);
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, ret_15e);               /* bsr.w $af15e */
            if (pb_0AF15E(m, r) < 0) return -1;
            a2 = rd32(m, r->a[7]);                  /* movem.l (a7)+, a2 */
            r->a[7] += 4u;

            if (d1b == 0xB0u || d1b == 0xF0u) {     /* 0x0AEA2C..0x0AEA4A / 0x0AEFCE..0x0AEFF2 */
                uint16_t dx = rd16(m, 0x0041F7CAu);
                uint16_t dy = rd16(m, 0x0041F7CCu);
                uint16_t nx = (rd8(m, 0x0041F83Eu) & 0x80u) ? (uint16_t)(r->d[0] + dx) : (uint16_t)(r->d[0] - dx);
                uint16_t ny = (uint16_t)(r->d[1] + dy);
                if (d1b == 0xF0u) {                 /* 0x0AEFEC..0x0AEFF2 */
                    nx = (uint16_t)(nx + rd16(m, 0x0041F7D0u));
                    ny = (uint16_t)(ny + rd16(m, 0x0041F7D2u));
                }
                r->d[0] = set_word(r->d[0], nx);
                r->d[1] = set_word(r->d[1], ny);
            }
            if (d1b == 0xD0u || d1b == 0xF0u) {     /* 0x0AEC80..0x0AEC8C / 0x0AEFF8..0x0AF004 */
                push_long(m, r, r->d[4]);
                r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x0041F7CEu);
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | (((uint8_t)r->d[3] ^ (uint8_t)r->d[4]) & 0xFFu);
                r->d[4] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }

            wr16(m, a0 + 0xC0u, (uint16_t)r->d[0]);  /* move.w d0, $c0(a0) */
            wr16(m, a0 + 0xC2u, (uint16_t)r->d[1]);  /* move.w d1, $c2(a0) */
            if (draw_multipart_loop(m, r, a0, a2, d4w, d1b, ret_004, 0) < 0) {
                return -1;
            }
        }
    } else {
        /* 0x0AE4F6..0x0AE580 default frame mode */
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {  /* 0x0AE4F6, 0x0AE538..0x0AE53E */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE548 clr.b $7(a0) */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AE54C addi.b #1, $6(a0) */
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE540 addi.b #1, $7(a0) ; 0x0AE546 bra.b $ae552 */
        }
        if (rd8(m, a0 + 6u) >= d0b) {               /* 0x0AE552..0x0AE558 cmp.b $6(a0),d0 ; beq/bcc */
            wr8(m, a0, rd8(m, a0) | 0x04u);         /* 0x0AE55A bset #2, (a0) */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE55E clr.b $7(a0) */
            wr8(m, a0 + 6u, 0u);                    /* 0x0AE562 clr.b $6(a0) */
        }

        r->d[0] = (uint32_t)rd8(m, a0 + 6u);        /* 0x0AE566..0x0AE568 */
        r->a[1] = rd32(m, a1 + r->d[0] * 4u);       /* 0x0AE56C movea.l (a1,d0.w*4), a1 */
        push_long(m, r, 0x000AE574u);               /* 0x0AE570 bsr.w $af15e */
        if (pb_0AF15E(m, r) < 0) return -1;

        {
            uint32_t sp_d03 = r->a[7] - 16u;        /* 0x0AE574 movem.l d0-d3, -(a7) */
            r->a[7] = sp_d03;
            wr32(m, sp_d03 + 0u, r->d[0]);
            wr32(m, sp_d03 + 4u, r->d[1]);
            wr32(m, sp_d03 + 8u, r->d[2]);
            wr32(m, sp_d03 + 12u, r->d[3]);
            if (call_0AE004(m, r, 0x000AE57Cu) < 0) { /* 0x0AE578 bsr.w $ae004 */
                return -1;
            }
            r->d[0] = rd32(m, sp_d03 + 0u);         /* 0x0AE57C movem.l (a7)+, d0-d3 */
            r->d[1] = rd32(m, sp_d03 + 4u);
            r->d[2] = rd32(m, sp_d03 + 8u);
            r->d[3] = rd32(m, sp_d03 + 12u);
            r->a[7] = sp_d03 + 16u;                 /* 0x0AE580 bra.b $ae586 */
        }
    }

finish_overlay:
    push_long(m, r, 0x000AE58Au);                   /* 0x0AE586 bsr.w $af6d4 */
    if (Pb_0AF6D4(m, r) < 0) {
        return -1;
    }
    if (seg_exit) {
        r->pc = 0x000AE58Au;
        return 0;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE58A movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE58E rts */
    return 0;
}
