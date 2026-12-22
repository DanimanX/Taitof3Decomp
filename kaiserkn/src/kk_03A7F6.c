/* ROM 0x03A7F6: input-to-action mapping: translates a button/state query into a
 * result code (D0=0 success / -1 fail, D1=action code) based on D2 (button mask)
 * and fields at A3+0x5C (state) and A3+0x58 (sub-state). */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03A7F6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x03A9A4u);                                        /* 0x03A7F6 pea.l $3a9a4(pc) */
    if (rd16(m, r->a[2] + 0x11Eu) == 0u) {                             /* 0x03A7FA tst.w $11e(a2); 0x03A7FE bne.w $3a950 */
        if (rd16(m, r->a[3] + 0x5Cu) == 1u) {                          /* 0x03A802 cmpi.w #$1, $5c(a3); 0x03A808 bne.w $3a81c */
            if (rd16(m, r->a[3] + 0x62u) < 0x28u) {                    /* 0x03A80C cmpi.w #$28, $62(a3); 0x03A812 bcc.w $3a81c */
                r->d[1] = 0u;                                          /* 0x03A816 moveq #$0, d1 */
                r->d[0] = 0u;                                          /* 0x03A818 moveq #$0, d0 */
                return rts(m, r);                                      /* 0x03A81A rts */
            }
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 6u) {                          /* 0x03A81C cmpi.w #$6, $5c(a3); 0x03A822 bne.b $3a82a */
            r->d[1] = 0xFFFFFFF7u;                                     /* 0x03A824 moveq #$f7, d1 */
            r->d[0] = 0u;                                              /* 0x03A826 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03A828 rts */
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 7u) {                          /* 0x03A82A cmpi.w #$7, $5c(a3); 0x03A830 bne.b $3a838 */
            r->d[1] = 0xFFFFFFF7u;                                     /* 0x03A832 moveq #$f7, d1 */
            r->d[0] = 0u;                                              /* 0x03A834 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03A836 rts */
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 8u) {                          /* 0x03A838 cmpi.w #$8, $5c(a3); 0x03A83E bne.b $3a84c */
            if ((uint16_t)r->d[2] <= 0x68u) {                          /* 0x03A840 cmpi.w #$68, d2; 0x03A844 bhi.b $3a84c */
                r->d[1] = 0xFFFFFFF7u;                                 /* 0x03A846 moveq #$f7, d1 */
                r->d[0] = 0u;                                          /* 0x03A848 moveq #$0, d0 */
                return rts(m, r);                                      /* 0x03A84A rts */
            }
        }
        if ((uint16_t)r->d[2] <= 0xA0u) {                              /* 0x03A84C cmpi.w #$a0, d2; 0x03A850 bhi.b $3a860 */
            if (rd16(m, r->a[3] + 0x5Cu) == 3u) {                      /* 0x03A852 cmpi.w #$3, $5c(a3); 0x03A858 bne.b $3a860 */
                r->d[1] = 0xFFFFFFFCu;                                 /* 0x03A85A moveq #$fc, d1 */
                r->d[0] = 0u;                                          /* 0x03A85C moveq #$0, d0 */
                return rts(m, r);                                      /* 0x03A85E rts */
            }
        }
        if ((uint16_t)r->d[2] <= 0xA0u) {                              /* 0x03A860 cmpi.w #$a0, d2; 0x03A864 bhi.b $3a87c */
            if ((int16_t)rd16(m, r->a[3] + 0x58u) >= 0x1C) {           /* 0x03A866 cmpi.w #$1c, $58(a3); 0x03A86C blt.b $3a87c */
                if ((int16_t)rd16(m, r->a[3] + 0x58u) <= 0x1F) {       /* 0x03A86E cmpi.w #$1f, $58(a3); 0x03A874 bgt.b $3a87c */
                    r->d[1] = 0xFFFFFFFBu;                             /* 0x03A876 moveq #$fb, d1 */
                    r->d[0] = 0u;                                      /* 0x03A878 moveq #$0, d0 */
                    return rts(m, r);                                  /* 0x03A87A rts */
                }
            }
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 4u) {                          /* 0x03A87C cmpi.w #$4, $5c(a3); 0x03A882 bne.b $3a892 */
            if (rd16(m, r->a[3] + 0x5Cu) == 4u) {                      /* 0x03A884 cmpi.w #$4, $5c(a3); 0x03A88A bne.b $3a892 */
                r->d[1] = 0xFFFFFFFAu;                                 /* 0x03A88C moveq #$fa, d1 */
                r->d[0] = 0u;                                          /* 0x03A88E moveq #$0, d0 */
                return rts(m, r);                                      /* 0x03A890 rts */
            }
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 9u) {                          /* 0x03A892 cmpi.w #$9, $5c(a3); 0x03A898 bne.b $3a8ac */
            if ((uint16_t)r->d[2] <= 0xC8u) {                          /* 0x03A89A cmpi.w #$c8, d2; 0x03A89E bhi.b $3a8ac */
                if ((uint16_t)r->d[2] >= 0x50u) {                      /* 0x03A8A0 cmpi.w #$50, d2; 0x03A8A4 bcs.b $3a8ac */
                    r->d[1] = 0xFFFFFFF6u;                             /* 0x03A8A6 moveq #$f6, d1 */
                    r->d[0] = 0u;                                      /* 0x03A8A8 moveq #$0, d0 */
                    return rts(m, r);                                  /* 0x03A8AA rts */
                }
            }
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 0xAu) {                        /* 0x03A8AC cmpi.w #$a, $5c(a3); 0x03A8B2 bne.b $3a8c6 */
            if ((uint16_t)r->d[2] <= 0x9Cu) {                          /* 0x03A8B4 cmpi.w #$9c, d2; 0x03A8B8 bhi.b $3a8c6 */
                if ((uint16_t)r->d[2] >= 0x46u) {                      /* 0x03A8BA cmpi.w #$46, d2; 0x03A8BE bcs.b $3a8c6 */
                    r->d[1] = 0xFFFFFFF5u;                             /* 0x03A8C0 moveq #$f5, d1 */
                    r->d[0] = 0u;                                      /* 0x03A8C2 moveq #$0, d0 */
                    return rts(m, r);                                  /* 0x03A8C4 rts */
                }
            }
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 0xCu) {                        /* 0x03A8C6 cmpi.w #$c, $5c(a3); 0x03A8CC bne.b $3a8e0 */
            if ((uint16_t)r->d[2] <= 0xC8u) {                          /* 0x03A8CE cmpi.w #$c8, d2; 0x03A8D2 bhi.b $3a8e0 */
                if ((uint16_t)r->d[2] >= 0x50u) {                      /* 0x03A8D4 cmpi.w #$50, d2; 0x03A8D8 bcs.b $3a8e0 */
                    r->d[1] = 0xFFFFFFF6u;                             /* 0x03A8DA moveq #$f6, d1 */
                    r->d[0] = 0u;                                      /* 0x03A8DC moveq #$0, d0 */
                    return rts(m, r);                                  /* 0x03A8DE rts */
                }
            }
        }
        if ((uint16_t)r->d[2] <= 0x80u) {                              /* 0x03A8E0 cmpi.w #$80, d2; 0x03A8E4 bhi.b $3a8f6 */
            if (rd16(m, r->a[3] + 0x5Cu) == 0xDu) {                    /* 0x03A8E6 cmpi.w #$d, $5c(a3); 0x03A8EC bne.b $3a8f6 */
                r->d[1] = set_word(r->d[1], 0xFFF2u);                  /* 0x03A8EE move.w #$fff2, d1 */
                r->d[0] = 0u;                                          /* 0x03A8F2 moveq #$0, d0 */
                return rts(m, r);                                      /* 0x03A8F4 rts */
            }
        }
        if ((int16_t)r->d[2] >= 0) {                                   /* 0x03A8F6 tst.w d2; 0x03A8F8 bmi.b $3a908 */
            if ((uint16_t)r->d[2] <= 0x44u) {                          /* 0x03A8FA cmpi.w #$44, d2; 0x03A8FE bhi.b $3a908 */
                r->d[1] = set_word(r->d[1], 0xFFF4u);                  /* 0x03A900 move.w #$fff4, d1 */
                r->d[0] = 0u;                                          /* 0x03A904 moveq #$0, d0 */
                return rts(m, r);                                      /* 0x03A906 rts */
            }
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 0xEu) {                        /* 0x03A908 cmpi.w #$e, $5c(a3); 0x03A90E bne.b $3a918 */
            r->d[1] = set_word(r->d[1], 0xFFF1u);                      /* 0x03A910 move.w #$fff1, d1 */
            r->d[0] = 0u;                                              /* 0x03A914 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03A916 rts */
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 0xFu) {                        /* 0x03A918 cmpi.w #$f, $5c(a3); 0x03A91E bne.b $3a92e */
            if ((uint16_t)r->d[2] <= 0xB0u) {                          /* 0x03A920 cmpi.w #$b0, d2; 0x03A924 bhi.b $3a92e */
                r->d[1] = set_word(r->d[1], 0xFFF0u);                  /* 0x03A926 move.w #$fff0, d1 */
                r->d[0] = 0u;                                          /* 0x03A92A moveq #$0, d0 */
                return rts(m, r);                                      /* 0x03A92C rts */
            }
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 2u) {                          /* 0x03A92E cmpi.w #$2, $5c(a3); 0x03A934 bne.b $3a942 */
            if ((uint16_t)r->d[2] <= 0xA0u) {                          /* 0x03A936 cmpi.w #$a0, d2; 0x03A93A bhi.b $3a942 */
                r->d[1] = 0xFFFFFFFEu;                                 /* 0x03A93C moveq #$fe, d1 */
                r->d[0] = 0u;                                          /* 0x03A93E moveq #$0, d0 */
                return rts(m, r);                                      /* 0x03A940 rts */
            }
        }
        if (rd16(m, r->a[3] + 0x5Cu) == 5u) {                          /* 0x03A942 cmpi.w #$5, $5c(a3); 0x03A948 bne.b $3a950 */
            r->d[1] = 0xFFFFFFF9u;                                     /* 0x03A94A moveq #$f9, d1 */
            r->d[0] = 0u;                                              /* 0x03A94C moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03A94E rts */
        }
    }
    push_long(m, r, r->d[1]);                                          /* 0x03A950 move.l d1, -(a7) */
    push_long(m, r, 0x03A958u);                                        /* 0x03A952 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                        /* 0x03A958 move.l (a7)+, d1 */
    r->a[7] += 4u;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x03A95A tst.w d0; 0x03A95C bmi.b $3a96c */
        if ((int16_t)r->d[0] <= 0xA0) {                                /* 0x03A95E cmpi.w #$a0, d0; 0x03A962 bgt.w $3a96c */
            r->d[1] = 0xFFFFFFFFu;                                     /* 0x03A966 moveq #$ff, d1 */
            r->d[0] = 0u;                                              /* 0x03A968 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03A96A rts */
        }
    }
    if ((r->d[6] & 0x4000000u) == 0u) {                                /* 0x03A96C btst.b #$1a, d6; 0x03A970 bne.b $3a99a */
        if ((r->d[6] & 0x80000000u) != 0u) {                           /* 0x03A972 btst.b #$1f, d6; 0x03A976 beq.b $3a99a */
            if (rd32(m, r->a[3] + 0x34u) != 0u) {                      /* 0x03A978 tst.l $34(a3); 0x03A97C beq.b $3a98e */
                if (rd16(m, r->a[3] + 0x58u) != 6u) {                  /* 0x03A97E cmpi.w #$6, $58(a3); 0x03A984 beq.b $3a98e */
                    if ((uint16_t)r->d[2] > 0x98u) goto L_03A99A;      /* 0x03A986 cmpi.w #$98, d2; 0x03A98A bhi.b $3a99a */
                    goto L_03A994;                                     /* 0x03A98C bra.b $3a994 */
                }
            }
            if ((uint16_t)r->d[2] > 0x68u) goto L_03A99A;              /* 0x03A98E cmpi.w #$68, d2; 0x03A992 bhi.b $3a99a */
L_03A994:
            r->d[1] = 0xFFFFFFFDu;                                     /* 0x03A994 moveq #$fd, d1 */
            r->d[0] = 0u;                                              /* 0x03A996 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x03A998 rts */
        }
    }
L_03A99A:
    r->a[7] += 4u;                                                     /* 0x03A99A addq.l #$4, a7 */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x03A99C moveq #$ff, d0 */
    return rts(m, r);                                                  /* 0x03A99E rts */
}
