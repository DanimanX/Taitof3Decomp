/* ROM 0x038128: CPU fighter reaction selector: pick action code D1 (D0=0) from opponent A3 state and distance D2.w, else continue at 0x0382A8. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_038128(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[2] + 0x11Eu) != 0u) return Kk_0382A8(m, r);       /* 0x038128 tst.w $11e(a2); 0x03812C bne.w $382a8 */
    if ((r->d[7] & 0x20000000u) == 0u) {                               /* 0x038130 btst.b #$1d, d7; 0x038134 bne.b $38146 */
        if (rd16(m, r->a[3] + 0x5Cu) == 1u) {                          /* 0x038136 cmpi.w #$1, $5c(a3); 0x03813C bne.w $38146 */
            r->d[1] = 0u;                                              /* 0x038140 moveq #$0, d1 */
            r->d[0] = 0u;                                              /* 0x038142 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x038144 rts */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 6u) {                              /* 0x038146 cmpi.w #$6, $5c(a3); 0x03814C bne.b $38154 */
        r->d[1] = 0xFFFFFFF7u;                                         /* 0x03814E moveq #$f7, d1 */
        r->d[0] = 0u;                                                  /* 0x038150 moveq #$0, d0 */
        return rts(m, r);                                              /* 0x038152 rts */
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 7u) {                              /* 0x038154 cmpi.w #$7, $5c(a3); 0x03815A bne.b $38162 */
        r->d[1] = 0xFFFFFFF7u;                                         /* 0x03815C moveq #$f7, d1 */
        r->d[0] = 0u;                                                  /* 0x03815E moveq #$0, d0 */
        return rts(m, r);                                              /* 0x038160 rts */
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 8u) {                              /* 0x038162 cmpi.w #$8, $5c(a3); 0x038168 bne.b $38170 */
        r->d[1] = 0xFFFFFFF7u;                                         /* 0x03816A moveq #$f7, d1 */
        r->d[0] = 0u;                                                  /* 0x03816C moveq #$0, d0 */
        return rts(m, r);                                              /* 0x03816E rts */
    }
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x038170 cmpi.w #$a0, d2; 0x038174 bhi.b $38184 */
        if (rd16(m, r->a[3] + 0x5Cu) == 3u) {                          /* 0x038176 cmpi.w #$3, $5c(a3); 0x03817C bne.b $38184 */
            r->d[1] = 0xFFFFFFFCu;                                     /* 0x03817E moveq #$fc, d1 */
            r->d[0] = 0u;                                              /* 0x038180 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x038182 rts */
        }
    }
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x038184 cmpi.w #$a0, d2; 0x038188 bhi.b $381a6 */
        if ((r->d[6] & 0x20000000u) != 0u) {                           /* 0x03818A btst.b #$1d, d6; 0x03818E beq.b $381a6 */
            if ((int16_t)rd16(m, r->a[3] + 0x58u) >= 0x1C) {           /* 0x038190 cmpi.w #$1c, $58(a3); 0x038196 blt.b $381a6 */
                if ((int16_t)rd16(m, r->a[3] + 0x58u) <= 0x1F) {       /* 0x038198 cmpi.w #$1f, $58(a3); 0x03819E bgt.b $381a6 */
                    r->d[1] = 0xFFFFFFFBu;                             /* 0x0381A0 moveq #$fb, d1 */
                    r->d[0] = 0u;                                      /* 0x0381A2 moveq #$0, d0 */
                    return rts(m, r);                                  /* 0x0381A4 rts */
                }
            }
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 4u) {                              /* 0x0381A6 cmpi.w #$4, $5c(a3); 0x0381AC bne.b $381b4 */
        r->d[1] = 0xFFFFFFFAu;                                         /* 0x0381AE moveq #$fa, d1 */
        r->d[0] = 0u;                                                  /* 0x0381B0 moveq #$0, d0 */
        return rts(m, r);                                              /* 0x0381B2 rts */
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 9u) {                              /* 0x0381B4 cmpi.w #$9, $5c(a3); 0x0381BA bne.b $381ce */
        if ((uint16_t)r->d[2] <= 0xC8u) {                              /* 0x0381BC cmpi.w #$c8, d2; 0x0381C0 bhi.b $381ce */
            if ((uint16_t)r->d[2] >= 0x50u) {                          /* 0x0381C2 cmpi.w #$50, d2; 0x0381C6 bcs.b $381ce */
                r->d[1] = 0xFFFFFFF6u;                                 /* 0x0381C8 moveq #$f6, d1 */
                r->d[0] = 0u;                                          /* 0x0381CA moveq #$0, d0 */
                return rts(m, r);                                      /* 0x0381CC rts */
            }
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0xAu) {                            /* 0x0381CE cmpi.w #$a, $5c(a3); 0x0381D4 bne.b $381e8 */
        if ((uint16_t)r->d[2] <= 0x9Cu) {                              /* 0x0381D6 cmpi.w #$9c, d2; 0x0381DA bhi.b $381e8 */
            if ((uint16_t)r->d[2] >= 0x46u) {                          /* 0x0381DC cmpi.w #$46, d2; 0x0381E0 bcs.b $381e8 */
                r->d[1] = 0xFFFFFFF5u;                                 /* 0x0381E2 moveq #$f5, d1 */
                r->d[0] = 0u;                                          /* 0x0381E4 moveq #$0, d0 */
                return rts(m, r);                                      /* 0x0381E6 rts */
            }
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0xCu) {                            /* 0x0381E8 cmpi.w #$c, $5c(a3); 0x0381EE bne.b $38202 */
        if ((uint16_t)r->d[2] <= 0xC8u) {                              /* 0x0381F0 cmpi.w #$c8, d2; 0x0381F4 bhi.b $38202 */
            if ((uint16_t)r->d[2] >= 0x50u) {                          /* 0x0381F6 cmpi.w #$50, d2; 0x0381FA bcs.b $38202 */
                r->d[1] = 0xFFFFFFF6u;                                 /* 0x0381FC moveq #$f6, d1 */
                r->d[0] = 0u;                                          /* 0x0381FE moveq #$0, d0 */
                return rts(m, r);                                      /* 0x038200 rts */
            }
        }
    }
    if ((uint16_t)r->d[2] <= 0x80u) {                                  /* 0x038202 cmpi.w #$80, d2; 0x038206 bhi.b $38218 */
        if (rd16(m, r->a[3] + 0x5Cu) == 0xDu) {                        /* 0x038208 cmpi.w #$d, $5c(a3); 0x03820E bne.b $38218 */
            r->d[1] = set_word(r->d[1], 0xFFF2u);                      /* 0x038210 move.w #$fff2, d1 */
            r->d[0] = 0u;                                              /* 0x038214 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x038216 rts */
        }
    }
    if ((int16_t)r->d[2] >= 0) {                                       /* 0x038218 tst.w d2; 0x03821A bmi.b $3822a */
        if ((uint16_t)r->d[2] <= 0x3Eu) {                              /* 0x03821C cmpi.w #$3e, d2; 0x038220 bhi.b $3822a */
            r->d[1] = set_word(r->d[1], 0xFFF4u);                      /* 0x038222 move.w #$fff4, d1 */
            r->d[0] = 0u;                                              /* 0x038226 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x038228 rts */
        }
    }
    if ((uint16_t)r->d[2] >= 0x50u) {                                  /* 0x03822A cmpi.w #$50, d2; 0x03822E bcs.b $3824c */
        if ((uint16_t)r->d[2] <= 0xB0u) {                              /* 0x038230 cmpi.w #$b0, d2; 0x038234 bhi.b $3824c */
            if ((r->d[7] & 0x20000000u) != 0u) {                       /* 0x038236 btst.b #$1d, d7; 0x03823A beq.b $3824c */
                if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 4) {          /* 0x03823C cmpi.w #$4, $62(a3); 0x038242 bgt.b $3824c */
                    r->d[1] = set_word(r->d[1], 0xFFF3u);              /* 0x038244 move.w #$fff3, d1 */
                    r->d[0] = 0u;                                      /* 0x038248 moveq #$0, d0 */
                    return rts(m, r);                                  /* 0x03824A rts */
                }
            }
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0xFu) {                            /* 0x03824C cmpi.w #$f, $5c(a3); 0x038252 bne.b $38262 */
        if ((uint16_t)r->d[2] <= 0xA0u) {                              /* 0x038254 cmpi.w #$a0, d2; 0x038258 bhi.b $38262 */
            r->d[1] = set_word(r->d[1], 0xFFF1u);                      /* 0x03825A move.w #$fff1, d1 */
            r->d[0] = 0u;                                              /* 0x03825E moveq #$0, d0 */
            return rts(m, r);                                          /* 0x038260 rts */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0xEu) {                            /* 0x038262 cmpi.w #$e, $5c(a3); 0x038268 bne.b $38272 */
        r->d[1] = set_word(r->d[1], 0xFFF0u);                          /* 0x03826A move.w #$fff0, d1 */
        r->d[0] = 0u;                                                  /* 0x03826E moveq #$0, d0 */
        return rts(m, r);                                              /* 0x038270 rts */
    }
    if (rd16(m, r->a[3] + 0x5Au) == 1u) {                              /* 0x038272 cmpi.w #$1, $5a(a3); 0x038278 bne.b $38286 */
        if ((uint16_t)r->d[2] <= 0x72u) {                              /* 0x03827A cmpi.w #$72, d2; 0x03827E bhi.b $38286 */
            r->d[1] = 0xFFFFFFF8u;                                     /* 0x038280 moveq #$f8, d1 */
            r->d[0] = 0u;                                              /* 0x038282 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x038284 rts */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 2u) {                              /* 0x038286 cmpi.w #$2, $5c(a3); 0x03828C bne.b $3829a */
        if ((uint16_t)r->d[2] <= 0xA0u) {                              /* 0x03828E cmpi.w #$a0, d2; 0x038292 bhi.b $3829a */
            r->d[1] = 0xFFFFFFFEu;                                     /* 0x038294 moveq #$fe, d1 */
            r->d[0] = 0u;                                              /* 0x038296 moveq #$0, d0 */
            return rts(m, r);                                          /* 0x038298 rts */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return Kk_0382A8(m, r);        /* 0x03829A cmpi.w #$5, $5c(a3); 0x0382A0 bne.b $382a8 */
    r->d[1] = 0xFFFFFFF9u;                                             /* 0x0382A2 moveq #$f9, d1 */
    r->d[0] = 0u;                                                      /* 0x0382A4 moveq #$0, d0 */
    return rts(m, r);                                                  /* 0x0382A6 rts */
}
