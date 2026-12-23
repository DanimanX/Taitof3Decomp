/* ROM 0x01544A: tail-jump thunk to ROM 0x005768 (fighter crouch / crouch-guard state 0x03). */
#include "kk_auto.h"

/* ROM 0x005768: handle crouch turn (0x005A1A), crouch-guard checks (0x005FA4/0x006016), or crouch idle (anim 0x03), exiting via jmp ($78(A2)). */
static int sKk_005768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    int check_guard = 0;

    if ((rd8(m, a2) & 0x08u) != 0u) {                              /* 0x005768..0x00576E btst.b #$3, $0(a2) ; bne.w $5a1a */
        return Kk_005A1A(m, r);
    }

    if ((rd8(m, a5 + 0x3161u) & 0x20u) == 0u) {                    /* 0x005772..0x005778 btst.b #$5, $3161(a5) ; bne.w $57f0 */
        uint8_t d0b = (uint8_t)((uint8_t)(~rd8(m, a2 + 0x67u)) & 0x0Fu); /* 0x00577C..0x005782 move.b $67(a2), d0 ; not.b d0 ; andi.b #$f, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0x02u) {                                        /* 0x005786..0x00578A cmpi.b #$2, d0 ; beq.b $57f0 */
            if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {              /* 0x00578C..0x005792 btst.b #$0, $c(a2) ; beq.b $579c */
                if ((d0b & 0x04u) != 0u) {                         /* 0x005794..0x005798 btst.b #$2, d0 ; beq.b $57f0 */
                    check_guard = 1;                               /* 0x00579A bra.b $57a2 */
                }
            } else {
                if ((d0b & 0x08u) != 0u) {                         /* 0x00579C..0x0057A0 btst.b #$3, d0 ; beq.b $57f0 */
                    check_guard = 1;
                }
            }
        }
    }

    if (check_guard) {                                             /* 0x0057A2 */
        if ((rd8(m, a2) & 0x10u) != 0u) {                          /* 0x0057A2..0x0057A8 btst.b #$4, $0(a2) ; beq.b $57c8 */
            if ((rd8(m, rd32(m, a2 + 0x6Cu)) & 0x20u) != 0u) {     /* 0x0057AA..0x0057B4 btst.b #$5, ([$6c, a2]) ; bne.w $5fa4 */
                return Kk_005FA4(m, r);
            }
            /* 0x0057B8 (no capture reaches it yet, not counted) */
            push_long(m, r, 0x000057BCu);                          /* 0x0057B8 jsr $774e(pc) */
            if (Kk_00774E(m, r) < 0) {
                return -1;
            }
            if ((int16_t)(uint16_t)r->d[0] <= 0x00C0) {            /* 0x0057BC..0x0057C0 cmpi.w #$c0, d0 ; ble.w $5fa4 */
                return Kk_005FA4(m, r);
            }
            return Kk_006016(m, r);                                /* 0x0057C4 bra.w $6016 */
        }

        push_long(m, r, 0x000057CCu);                              /* 0x0057C8 jsr $774e(pc) */
        if (Kk_00774E(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] <= 0x00C0) {                /* 0x0057CC..0x0057D2 cmpi.w #$c0, d0 ; bgt.b $57d6 ; bra.w $5fa4 */
            /* 0x0057D2 (no capture reaches it yet, not counted) */
            return Kk_005FA4(m, r);
        }
        push_long(m, r, 0x000057DAu);                              /* 0x0057D6 jsr $7722(pc) */
        if (Kk_007722(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] <= 0x00C0) {                /* 0x0057DA..0x0057DE cmpi.w #$c0, d0 ; bgt.b $57fc */
            if ((rd8(m, rd32(m, a2 + 0x6Cu)) & 0x20u) != 0u) {     /* 0x0057E0..0x0057EA btst.b #$5, ([$6c, a2]) ; bne.w $5fa4 */
                return Kk_005FA4(m, r);
            }
            /* 0x0057EE bra.b $57fc */
        }
    } else {                                                       /* 0x0057F0 */
        if ((rd8(m, a2) & 0x10u) != 0u) {                          /* 0x0057F0..0x0057F6 btst.b #$4, $0(a2) ; beq.b $57fc */
            return Kk_006016(m, r);                                /* 0x0057F8 bra.w $6016 */
        }
    }

    wr16(m, a2 + 0x5Au, 0x0003u);                                  /* 0x0057FC move.w #$3, $5a(a2) */
    push_long(m, r, 0x00005806u);                                  /* 0x005802 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005806 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00580A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00580E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005812 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x005816 clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x00581A clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x00581E clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x005822 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005826 clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                       /* 0x00582A clr.w $a4(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x00582E move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                      /* 0x005834 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Au));                      /* 0x00583A move.w $9a(a2), $62(a2) */
    push_long(m, r, 0x00005844u);                                  /* 0x005840 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005844 */
    wr16(m, a2 + 0x9Au, rd16(m, a2 + 0x62u));                      /* 0x005844 move.w $62(a2), $9a(a2) */
    push_long(m, r, 0x0000584Eu);                                  /* 0x00584A jsr $765c(pc) */
    if (Kk_00765C(m, r) < 0) {
        return -1;
    }
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x00584E movea.l $78(a2), a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x005852 jmp (a0) */
}

int Kk_01544A(const f3mem_t *m, f3regs_t *r)
{
    return sKk_005768(m, r);                                       /* 0x01544A jmp $5768.w */
}
