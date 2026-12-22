/* ROM 0x036D42: CPU fighter reaction selector: pick action code D1 (D0=0) from opponent A3 state and distance D2.w, else continue at 0x036EBE. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_036D42(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) return Kk_036EBE(m, r);       /* 0x036D42 tst.w $11e(a2); 0x036D46 bne.w $36ebe */
    if ((r->d[7] & 0x20000000u) == 0u) {                               /* 0x036D4A btst.b #$1d, d7; 0x036D4E bne.b $36d60 */
        if (rd16(m, r->a[3] + 0x5Cu) == 1u) {                          /* 0x036D50 cmpi.w #$1, $5c(a3); 0x036D56 bne.w $36d60 */
            r->d[1] = 0u;                                              /* 0x036D5A moveq #$0, d1 */
            r->d[0] = 0u;                                              /* 0x036D5C moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036D5E rts */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) {                              /* 0x036D60 cmpi.w #$6, $5c(a3); 0x036D66 bne.b $36d6e */
        r->d[1] = 0xFFFFFFF7u;                                         /* 0x036D68 moveq #$f7, d1 */
        r->d[0] = 0u;                                                  /* 0x036D6A moveq #$0, d0 */
        return rts(m, r);                                              /* 0x036D6C rts */
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 7u) {                              /* 0x036D6E cmpi.w #$7, $5c(a3); 0x036D74 bne.b $36d7c */
        r->d[1] = 0xFFFFFFF7u;                                         /* 0x036D76 moveq #$f7, d1 */
        r->d[0] = 0u;                                                  /* 0x036D78 moveq #$0, d0 */
        return rts(m, r);                                              /* 0x036D7A rts */
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 8u) {                              /* 0x036D7C cmpi.w #$8, $5c(a3); 0x036D82 bne.b $36d8a */
        r->d[1] = 0xFFFFFFF7u;                                         /* 0x036D84 moveq #$f7, d1 */
        r->d[0] = 0u;                                                  /* 0x036D86 moveq #$0, d0 */
        return rts(m, r);                                              /* 0x036D88 rts */
    }
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x036D8A cmpi.w #$a0, d2; 0x036D8E bhi.b $36d9e */
        if (rd16(m, r->a[3] + 0x5Cu) == 3u) {                          /* 0x036D90 cmpi.w #$3, $5c(a3); 0x036D96 bne.b $36d9e */
            r->d[1] = 0xFFFFFFFCu;                                     /* 0x036D98 moveq #$fc, d1 */
            r->d[0] = 0u;                                              /* 0x036D9A moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036D9C rts */
        }
    }
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x036D9E cmpi.w #$a0, d2; 0x036DA2 bhi.b $36dc0 */
        if ((r->d[6] & 0x20000000u) != 0u) {                           /* 0x036DA4 btst.b #$1d, d6; 0x036DA8 beq.b $36dc0 */
            if ((int16_t)rd16(m, r->a[3] + 0x58u) >= 0x1C) {           /* 0x036DAA cmpi.w #$1c, $58(a3); 0x036DB0 blt.b $36dc0 */
                if ((int16_t)rd16(m, r->a[3] + 0x58u) <= 0x1F) {       /* 0x036DB2 cmpi.w #$1f, $58(a3); 0x036DB8 bgt.b $36dc0 */
                    r->d[1] = 0xFFFFFFFBu;                             /* 0x036DBA moveq #$fb, d1 */
                    r->d[0] = 0u;                                      /* 0x036DBC moveq #$0, d0 */
                    return rts(m, r);                                  /* 0x036DBE rts */
                }
            }
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 4u) {                              /* 0x036DC0 cmpi.w #$4, $5c(a3); 0x036DC6 bne.b $36dce */
        r->d[1] = 0xFFFFFFFAu;                                         /* 0x036DC8 moveq #$fa, d1 */
        r->d[0] = 0u;                                                  /* 0x036DCA moveq #$0, d0 */
        return rts(m, r);                                              /* 0x036DCC rts */
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 9u) {                              /* 0x036DCE cmpi.w #$9, $5c(a3); 0x036DD4 bne.b $36de8 */
        if ((uint16_t)r->d[2] <= 0xD8u) {                              /* 0x036DD6 cmpi.w #$d8, d2; 0x036DDA bhi.b $36de8 */
            if ((uint16_t)r->d[2] >= 0x50u) {                          /* 0x036DDC cmpi.w #$50, d2; 0x036DE0 bcs.b $36de8 */
                r->d[1] = 0xFFFFFFF6u;                                 /* 0x036DE2 moveq #$f6, d1 */
                r->d[0] = 0u;                                          /* 0x036DE4 moveq #$0, d0 */
                return rts(m, r);                                      /* 0x036DE6 rts */
            }
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0xAu) {                            /* 0x036DE8 cmpi.w #$a, $5c(a3); 0x036DEE bne.b $36e02 */
        if ((uint16_t)r->d[2] <= 0xB0u) {                              /* 0x036DF0 cmpi.w #$b0, d2; 0x036DF4 bhi.b $36e02 */
            if ((uint16_t)r->d[2] >= 0x46u) {                          /* 0x036DF6 cmpi.w #$46, d2; 0x036DFA bcs.b $36e02 */
                r->d[1] = 0xFFFFFFF5u;                                 /* 0x036DFC moveq #$f5, d1 */
                r->d[0] = 0u;                                          /* 0x036DFE moveq #$0, d0 */
                return rts(m, r);                                      /* 0x036E00 rts */
            }
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0xCu) {                            /* 0x036E02 cmpi.w #$c, $5c(a3); 0x036E08 bne.b $36e1c */
        if ((uint16_t)r->d[2] <= 0xE8u) {                              /* 0x036E0A cmpi.w #$e8, d2; 0x036E0E bhi.b $36e1c */
            if ((uint16_t)r->d[2] >= 0x50u) {                          /* 0x036E10 cmpi.w #$50, d2; 0x036E14 bcs.b $36e1c */
                r->d[1] = 0xFFFFFFF6u;                                 /* 0x036E16 moveq #$f6, d1 */
                r->d[0] = 0u;                                          /* 0x036E18 moveq #$0, d0 */
                return rts(m, r);                                      /* 0x036E1A rts */
            }
        }
    }
    if ((uint16_t)r->d[2] <= 0x80u) {                                  /* 0x036E1C cmpi.w #$80, d2; 0x036E20 bhi.b $36e32 */
        if (rd16(m, r->a[3] + 0x5Cu) == 0xDu) {                        /* 0x036E22 cmpi.w #$d, $5c(a3); 0x036E28 bne.b $36e32 */
            r->d[1] = set_word(r->d[1], 0xFFF2u);                      /* 0x036E2A move.w #$fff2, d1 */
            r->d[0] = 0u;                                              /* 0x036E2E moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036E30 rts */
        }
    }
    if ((int16_t)r->d[2] >= 0) {                                       /* 0x036E32 tst.w d2; 0x036E34 bmi.b $36e44 */
        if ((uint16_t)r->d[2] <= 0x3Eu) {                              /* 0x036E36 cmpi.w #$3e, d2; 0x036E3A bhi.b $36e44 */
            r->d[1] = set_word(r->d[1], 0xFFF4u);                      /* 0x036E3C move.w #$fff4, d1 */
            r->d[0] = 0u;                                              /* 0x036E40 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036E42 rts */
        }
    }
    if ((int32_t)r->d[6] >= 0) {                                       /* 0x036E44 tst.l d6; 0x036E46 bmi.b $36e62 */
        if ((uint16_t)r->d[2] >= 0x50u) {                              /* 0x036E48 cmpi.w #$50, d2; 0x036E4C bcs.b $36e62 */
            if ((uint16_t)r->d[2] <= 0xA0u) {                          /* 0x036E4E cmpi.w #$a0, d2; 0x036E52 bhi.b $36e62 */
                if ((r->d[6] & 0x20000000u) != 0u) {                   /* 0x036E54 btst.b #$1d, d6; 0x036E58 beq.b $36e62 */
                    r->d[1] = set_word(r->d[1], 0xFFF3u);              /* 0x036E5A move.w #$fff3, d1 */
                    r->d[0] = 0u;                                      /* 0x036E5E moveq #$0, d0 */
                    return rts(m, r);                                  /* 0x036E60 rts */
                }
            }
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0xFu) {                            /* 0x036E62 cmpi.w #$f, $5c(a3); 0x036E68 bne.b $36e78 */
        if ((uint16_t)r->d[2] <= 0xA0u) {                              /* 0x036E6A cmpi.w #$a0, d2; 0x036E6E bhi.b $36e78 */
            r->d[1] = set_word(r->d[1], 0xFFF1u);                      /* 0x036E70 move.w #$fff1, d1 */
            r->d[0] = 0u;                                              /* 0x036E74 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036E76 rts */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0xEu) {                            /* 0x036E78 cmpi.w #$e, $5c(a3); 0x036E7E bne.b $36e88 */
        r->d[1] = set_word(r->d[1], 0xFFF0u);                          /* 0x036E80 move.w #$fff0, d1 */
        r->d[0] = 0u;                                                  /* 0x036E84 moveq #$0, d0 */
        return rts(m, r);                                              /* 0x036E86 rts */
    }
    if (rd16(m, r->a[3] + 0x5Au) == 1u) {                              /* 0x036E88 cmpi.w #$1, $5a(a3); 0x036E8E bne.b $36e9c */
        if ((uint16_t)r->d[2] <= 0x72u) {                              /* 0x036E90 cmpi.w #$72, d2; 0x036E94 bhi.b $36e9c */
            r->d[1] = 0xFFFFFFF8u;                                     /* 0x036E96 moveq #$f8, d1 */
            r->d[0] = 0u;                                              /* 0x036E98 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036E9A rts */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 2u) {                              /* 0x036E9C cmpi.w #$2, $5c(a3); 0x036EA2 bne.b $36eb0 */
        if ((uint16_t)r->d[2] <= 0xA0u) {                              /* 0x036EA4 cmpi.w #$a0, d2; 0x036EA8 bhi.b $36eb0 */
            r->d[1] = 0xFFFFFFFEu;                                     /* 0x036EAA moveq #$fe, d1 */
            r->d[0] = 0u;                                              /* 0x036EAC moveq #$0, d0 */
            return rts(m, r);                                          /* 0x036EAE rts */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return Kk_036EBE(m, r);        /* 0x036EB0 cmpi.w #$5, $5c(a3); 0x036EB6 bne.b $36ebe */
    r->d[1] = 0xFFFFFFF9u;                                             /* 0x036EB8 moveq #$f9, d1 */
    r->d[0] = 0u;                                                      /* 0x036EBA moveq #$0, d0 */
    return rts(m, r);                                                  /* 0x036EBC rts */
}
